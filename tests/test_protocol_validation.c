// SPDX-License-Identifier: MIT
#include "../client/protocol_validation.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void w16(uint8_t* p, unsigned n) { p[0] = n & 255u; p[1] = (n >> 8) & 255u; }
static void w32(uint8_t* p, uint32_t n) { w16(p, n); w16(p + 2, n >> 16); }
static uint32_t rng = 0x4d3c2b1au;
static uint32_t next_rand(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }

int main(void) {
    uint8_t v[16] = {0}, a[8] = {0};
    S2CheckedVideoHeader h = {0};
    uint32_t plen = 0;
    w32(v, S2_MAGIC); w16(v + 4, CODEC_H264); w32(v + 8, 100);
    w32(v + 12, 1920u << 16 | 1080u);
    assert(s2_parse_video_header(v, sizeof(v), &h) && h.w == 1920 && h.h == 1080 && h.plen == 100);
    for (size_t i = 0; i < sizeof(v); ++i) assert(!s2_parse_video_header(v, i, &h));
    w32(v + 8, S2_MAX_VIDEO_PAYLOAD + 1); assert(!s2_parse_video_header(v, sizeof(v), &h));
    w32(v + 8, 1); w32(v + 12, 4097u << 16 | 1u); assert(!s2_parse_video_header(v, sizeof(v), &h));
    w32(v + 12, 1u << 16 | 1u); w16(v + 4, 5); assert(!s2_parse_video_header(v, sizeof(v), &h));
    w32(a, SW2A_MAGIC); w32(a + 4, 3840); assert(s2_parse_audio_header(a, sizeof(a), &plen) && plen == 3840);
    for (size_t i = 0; i < sizeof(a); ++i) assert(!s2_parse_audio_header(a, i, &plen));
    w32(a + 4, 3); assert(!s2_parse_audio_header(a, sizeof(a), &plen));
    w32(a + 4, S2_MAX_AUDIO_PAYLOAD + 4); assert(!s2_parse_audio_header(a, sizeof(a), &plen));
    w32(a + 4, 0); assert(!s2_parse_audio_header(a, sizeof(a), &plen));

    /* Structurally valid strip and tile envelopes, not decoder fixtures. */
    uint8_t strip[15] = {0};
    w16(strip, 1); w16(strip + 4, 10); w16(strip + 6, 6); w32(strip + 8, 3);
    assert(s2_video_payload_valid(CODEC_DELTA_STRIP, 16, 16, strip, sizeof(strip)));
    for (size_t i = 0; i < sizeof(strip); ++i) assert(!s2_video_payload_valid(CODEC_DELTA_STRIP, 16, 16, strip, i));
    w16(strip + 6, 7); assert(!s2_video_payload_valid(CODEC_DELTA_STRIP, 16, 16, strip, sizeof(strip)));
    w16(strip + 6, 6); w32(strip + 8, UINT32_MAX); assert(!s2_video_payload_valid(CODEC_DELTA_STRIP, 16, 16, strip, sizeof(strip)));
    w32(strip + 8, 3);
    uint8_t tile[8+9+12+3] = {0};
    w16(tile, 1); w16(tile + 2, 9); w16(tile + 4, 7);
    tile[8] = 0xff; tile[9] = 0xd8; tile[10] = 0xff; tile[11] = 0xc0;
    w16(tile + 17, 8); w16(tile + 19, 8); w16(tile + 21, 8); w16(tile + 23, 8); w32(tile + 25, 3);
    assert(s2_video_payload_valid(CODEC_DELTA_TILE, 16, 16, tile, sizeof(tile)));
    for (size_t i = 0; i < sizeof(tile); ++i) assert(!s2_video_payload_valid(CODEC_DELTA_TILE, 16, 16, tile, i));
    w16(tile, 49); assert(!s2_video_payload_valid(CODEC_DELTA_TILE, 16, 16, tile, sizeof(tile)));
    w16(tile, 1); w16(tile + 4, 8); assert(!s2_video_payload_valid(CODEC_DELTA_TILE, 16, 16, tile, sizeof(tile)));
    w16(tile + 4, 7); w16(tile + 21, 9); assert(!s2_video_payload_valid(CODEC_DELTA_TILE, 16, 16, tile, sizeof(tile)));
    w16(tile + 21, 8);
    assert(s2_bgra_span_valid(8, 8, 64, 7u * 64u + 32u));
    assert(!s2_bgra_span_valid(8, 8, 64, 7u * 64u + 31u));
    assert(!s2_bgra_span_valid(8, 8, 31, 4096));
    assert(!s2_bgra_span_valid(4097, 1, 16384, 999999));
    assert(!s2_bgra_span_valid(8, 0, 32, 256));

    // Deterministically mutate headers and real envelope shapes. Exact malloc
    // size lets ASan detect reads past a short packet, unlike a fixed slab.
    for (unsigned i = 0; i < 100000; ++i) {
        size_t n = next_rand() % 97u;
        uint8_t* b = malloc(n ? n : 1);
        assert(b);
        for (size_t j = 0; j < n; ++j) b[j] = (uint8_t)next_rand();
        (void)s2_parse_video_header(b, n, &h);
        (void)s2_parse_audio_header(b, n, &plen);
        (void)s2_video_payload_valid(CODEC_DELTA_TILE, 1920, 1080, b, n);
        (void)s2_video_payload_valid(CODEC_DELTA_STRIP, 1920, 1080, b, n);
        free(b);
        uint8_t mutated[sizeof(tile)];
        memcpy(mutated, tile, sizeof(mutated));
        mutated[next_rand() % sizeof(mutated)] ^= (uint8_t)next_rand();
        (void)s2_video_payload_valid(CODEC_DELTA_TILE, 16, 16, mutated, next_rand() % (sizeof(mutated)+1u));
    }
    puts("PASS: protocol boundary regressions and 100,000 deterministic malformed-packet iterations");
}
