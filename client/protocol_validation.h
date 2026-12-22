// SPDX-License-Identifier: MIT
// Shared validation for untrusted USB (and legacy TCP) capture packets.
#ifndef OUNCEDVR_PROTOCOL_VALIDATION_H
#define OUNCEDVR_PROTOCOL_VALIDATION_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define S2_MAGIC             0x54533253u
#define SW2A_MAGIC           0x53573241u
#define CODEC_MJPEG          1u
#define CODEC_H264           2u
#define CODEC_DELTA_STRIP    3u
#define CODEC_DELTA_TILE     4u
#define MAX_FRAME_DIM        4096
#define S2_MAX_VIDEO_PAYLOAD (4u * 1024u * 1024u)
#define S2_MAX_AUDIO_PAYLOAD (256u * 1024u)
#define S2_MAX_TILES         48u
#define S2_MAX_JPEG_HEADER   1024u

static inline uint16_t rd_u16le(const uint8_t* p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}
static inline uint32_t rd_u32le(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

typedef struct {
    uint16_t codec, flags;
    uint32_t plen;
    int w, h;
} S2CheckedVideoHeader;

static inline bool s2_video_fields_valid(uint16_t codec, size_t plen, int w, int h) {
    return codec >= CODEC_MJPEG && codec <= CODEC_DELTA_TILE &&
           plen > 0 && plen <= S2_MAX_VIDEO_PAYLOAD &&
           w > 0 && h > 0 && w <= MAX_FRAME_DIM && h <= MAX_FRAME_DIM;
}

static inline bool s2_parse_video_header(const uint8_t* p, size_t len, S2CheckedVideoHeader* out) {
    if (!p || len != 16u || !out || rd_u32le(p) != S2_MAGIC) return false;
    uint32_t wh = rd_u32le(p + 12u);
    S2CheckedVideoHeader v = {
        rd_u16le(p + 4u), rd_u16le(p + 6u), rd_u32le(p + 8u),
        (int)(wh >> 16), (int)(wh & 0xffffu)
    };
    if (!s2_video_fields_valid(v.codec, v.plen, v.w, v.h)) return false;
    *out = v;
    return true;
}

static inline bool s2_parse_audio_header(const uint8_t* p, size_t len, uint32_t* plen) {
    if (!p || len != 8u || !plen || rd_u32le(p) != SW2A_MAGIC) return false;
    uint32_t n = rd_u32le(p + 4u);
    if (n == 0u || n > S2_MAX_AUDIO_PAYLOAD || n % 4u != 0u) return false;
    *plen = n;
    return true;
}

// Validate all records, geometry, and exact consumption before any decoder work.
// Full H.264/MJPEG bitstreams still require a hardened media decoder.
static inline bool s2_video_payload_valid(uint16_t codec, int w, int h,
                                             const uint8_t* p, size_t n) {
    if (!p || !s2_video_fields_valid(codec, n, w, h)) return false;
    if (codec == CODEC_MJPEG || codec == CODEC_H264) return true;
    size_t off;
    uint16_t count;
    if (codec == CODEC_DELTA_STRIP) {
        if (n < 4u) return false;
        count = rd_u16le(p);
        if (count == 0u || count > (unsigned)h) return false;
        off = 4u;
        for (unsigned i = 0; i < count; ++i) {
            if (n - off < 8u) return false;
            unsigned y = rd_u16le(p + off), ph = rd_u16le(p + off + 2u);
            uint32_t bytes = rd_u32le(p + off + 4u);
            off += 8u;
            if (y >= (unsigned)h || ph == 0u || ph > (unsigned)h - y ||
                bytes == 0u || bytes > n - off) return false;
            off += bytes;
        }
    } else {
        if (n < 8u) return false;
        count = rd_u16le(p);
        unsigned hdr = rd_u16le(p + 2u), sof = rd_u16le(p + 4u);
        if (count == 0u || count > S2_MAX_TILES ||
            hdr > S2_MAX_JPEG_HEADER || hdr > n - 8u || sof < 5u ||
            sof + 2u > hdr) return false;
        const uint8_t* j = p + 8u;
        if (j[0] != 0xffu || j[1] != 0xd8u ||
            j[sof - 5u] != 0xffu || j[sof - 4u] != 0xc0u) return false;
        off = 8u + hdr;
        for (unsigned i = 0; i < count; ++i) {
            if (n - off < 12u) return false;
            unsigned x = rd_u16le(p + off), y = rd_u16le(p + off + 2u);
            unsigned pw = rd_u16le(p + off + 4u), ph = rd_u16le(p + off + 6u);
            uint32_t bytes = rd_u32le(p + off + 8u);
            off += 12u;
            if (x >= (unsigned)w || y >= (unsigned)h || pw == 0u || ph == 0u ||
                pw > (unsigned)w - x || ph > (unsigned)h - y ||
                bytes == 0u || bytes > n - off) return false;
            off += bytes;
        }
    }
    return off == n;
}

// Capacity remaining from a destination pointer, including intervening rows.
static inline bool s2_bgra_span_valid(int w, int h, int stride, size_t capacity) {
    if (w <= 0 || h <= 0 || w > MAX_FRAME_DIM || h > MAX_FRAME_DIM ||
        stride < w * 4 || stride > MAX_FRAME_DIM * 4) return false;
    size_t required = (size_t)(h - 1) * (size_t)stride + (size_t)w * 4u;
    return required <= capacity;
}
#endif
