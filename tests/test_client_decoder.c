// SPDX-License-Identifier: MIT
// Uses the actual viewer translation unit; does not launch its GUI or use USB/network.
#define main ouncedvr_viewer_main
#include "../client/OunceDVR.c"
#undef main
#include <assert.h>

static uint8_t* read_fixture(const char* path, size_t* len) {
    FILE* f = fopen(path, "rb");
    assert(f != NULL && fseek(f, 0, SEEK_END) == 0);
    long sz = ftell(f);
    assert(sz > 0 && sz < 65536 && fseek(f, 0, SEEK_SET) == 0);
    *len = (size_t)sz;
    uint8_t* b = calloc(*len + AV_INPUT_BUFFER_PADDING_SIZE, 1);
    assert(b && fread(b, 1, *len, f) == *len);
    assert(fclose(f) == 0);
    return b;
}
static void w16(uint8_t* p, unsigned n) { p[0] = n & 255u; p[1] = (n >> 8) & 255u; }
static void w32(uint8_t* p, uint32_t n) { w16(p, n); w16(p + 2, n >> 16); }
int main(int argc, char** argv) {
    assert(argc == 3);
    SDL_SetMainReady();
    assert(SDL_Init(SDL_INIT_TIMER | SDL_INIT_EVENTS) == 0);
    av_log_set_level(AV_LOG_QUIET);
    FrameStore store = {0};
    store.mtx = SDL_CreateMutex();
    assert(store.mtx);
    VideoDecState vs = {0};
    vs.store = &store;
    vs.is_usb = true;
    videodec_reset_session(&vs);
    size_t jpeg_len, h264_len;
    uint8_t* jpeg = read_fixture(argv[1], &jpeg_len);
    uint8_t* h264 = read_fixture(argv[2], &h264_len);
    assert(videodec_process_packet(&vs, CODEC_MJPEG, 1, 32, 32, jpeg, (uint32_t)jpeg_len));
    assert(store.seq > 0 && store.width == 32 && store.height == 32);
    uint64_t seq = store.seq;
    assert(videodec_process_packet(&vs, CODEC_H264, 1, 32, 32, h264, (uint32_t)h264_len));
    assert(store.seq > seq && store.width == 32 && store.height == 32);

    // Exercise conversion at the bottom edge of a canvas.
    size_t strip_len = 12u + jpeg_len;
    uint8_t* strip = calloc(strip_len + AV_INPUT_BUFFER_PADDING_SIZE, 1);
    assert(strip);
    w16(strip, 1); w16(strip + 4, 32); w16(strip + 6, 32); w32(strip + 8, (uint32_t)jpeg_len);
    memcpy(strip + 12, jpeg, jpeg_len);
    seq = store.seq;
    assert(videodec_process_packet(&vs, CODEC_DELTA_STRIP, 1, 32, 64, strip, (uint32_t)strip_len));
    assert(store.seq > seq && store.width == 32 && store.height == 64);
    seq = store.seq;
    assert(!videodec_process_packet(&vs, CODEC_DELTA_STRIP, 1, 32, 64, strip, (uint32_t)strip_len - 1u));
    assert(store.seq == seq);

    // Split a generated baseline JPEG at the SOS segment into the same
    // shared-header/body format as the console; decode bottom-right tile.
    size_t sof = 0, hdr = 0;
    for (size_t i = 2; i + 7u < jpeg_len; ++i) {
        if (jpeg[i] == 0xff && jpeg[i + 1] == 0xc0) sof = i + 5u;
        if (jpeg[i] == 0xff && jpeg[i + 1] == 0xda) {
            hdr = i + 2u + ((size_t)jpeg[i+2] << 8 | jpeg[i+3]); break;
        }
    }
    assert(sof && hdr > sof && hdr < jpeg_len && hdr <= S2_MAX_JPEG_HEADER);
    size_t tile_len = 8u + hdr + 12u + jpeg_len - hdr;
    uint8_t* tile = calloc(tile_len + AV_INPUT_BUFFER_PADDING_SIZE, 1);
    assert(tile);
    w16(tile, 1); w16(tile + 2, hdr); w16(tile + 4, sof);
    memcpy(tile + 8, jpeg, hdr);
    uint8_t* meta = tile + 8 + hdr;
    w16(meta, 32); w16(meta + 2, 32); w16(meta + 4, 32); w16(meta + 6, 32);
    w32(meta + 8, jpeg_len - hdr);
    memcpy(meta + 12, jpeg + hdr, jpeg_len - hdr);
    seq = store.seq;
    assert(videodec_process_packet(&vs, CODEC_DELTA_TILE, 1, 64, 64, tile, (uint32_t)tile_len));
    assert(store.seq > seq && store.width == 64 && store.height == 64);
    assert(store.bgra && store.bgra[0] == 0 && store.bgra[1] == 0 && store.bgra[2] == 0 && store.bgra[3] == 0);
    // Invalid second record must reject the whole packet before publication.
    seq = store.seq; w16(tile, 2);
    assert(!videodec_process_packet(&vs, CODEC_DELTA_TILE, 1, 64, 64, tile, (uint32_t)tile_len));
    assert(store.seq == seq);

    // Inputs are random, bounded synthetic data; libraries are shared package
    // binaries (not ASan-instrumented internally).
    uint32_t seed = 0x1234abcd;
    uint8_t junk[256 + AV_INPUT_BUFFER_PADDING_SIZE];
    videodec_reset_session(&vs);
    for (unsigned i = 0; i < 128; ++i) {
        for (unsigned j = 0; j < 256; ++j) {
            seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
            junk[j] = seed & 255u;
        }
        memset(junk + 256, 0, AV_INPUT_BUFFER_PADDING_SIZE);
        junk[0] = 0xff; junk[1] = 0xd8;
        assert(videodec_process_packet(&vs, CODEC_MJPEG, 0, 32, 32, junk, 256));
    }
    free(tile); free(strip); free(jpeg); free(h264);
    ffdec_close(&vs.h264); ffdec_close(&vs.mjpg);
    free(vs.canvas); free(vs.yuv_buf); free(vs.tile_tmp);
    free(store.bgra); free(store.yuv); SDL_DestroyMutex(store.mtx); SDL_Quit();
    puts("PASS: actual decoder path, valid H.264/MJPEG, edge tiles/strips, malformed input");
    return 0;
}
