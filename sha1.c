#include "sha1.h"

#include <string.h>

#define SHA1_BLOCK_SIZE 64
#define SHA1_DIGEST_SIZE 20

static uint32_t sha1_rotl(uint32_t value, unsigned int bits) {
    return (value << bits) | (value >> (32U - bits));
}

static uint32_t sha1_load_be32(const uint8_t *p) { // [ 2, 3, 5, 7]
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void sha1_store_be32(uint8_t *p, uint32_t value) {
    p[0] = (uint8_t)(value >> 24);
    p[1] = (uint8_t)(value >> 16);
    p[2] = (uint8_t)(value >> 8);
    p[3] = (uint8_t)value;
}

static void sha1_store_be64(uint8_t *p, uint64_t value) {
    for (unsigned int i = 0; i < 8; i++) {
        p[7U - i] = (uint8_t)(value >> (i * 8U));
    }
}

static void sha1_transform(sha1_context *ctx, const uint8_t block[64]) {
    uint32_t w[80];

    for (unsigned int i = 0; i < 16; i++) {
        w[i] = sha1_load_be32(&block[i * 4U]);
    }

    for (unsigned int i = 16; i < 80; i++) {
        w[i] = sha1_rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    }

    uint32_t a = ctx->h[0];
    uint32_t b = ctx->h[1];
    uint32_t c = ctx->h[2];
    uint32_t d = ctx->h[3];
    uint32_t e = ctx->h[4];

    for (unsigned int i = 0; i < 80; i++) {
        uint32_t f;
        uint32_t k;

        if (i < 20) {
            f = (b & c) | (~b & d);
            k = UINT32_C(0x5A827999);
        } else if (i < 40) {
            f = b ^ c ^ d;
            k = UINT32_C(0x6ED9EBA1);
        } else if (i < 60) {
            f = (b & c) | (b & d) | (c & d);
            k = UINT32_C(0x8F1BBCDC);
        } else {
            f = b ^ c ^ d;
            k = UINT32_C(0xCA62C1D6);
        }

        uint32_t temp = sha1_rotl(a, 5) + f + e + k + w[i];

        e = d;
        d = c;
        c = sha1_rotl(b, 30);
        b = a;
        a = temp;
    }

    ctx->h[0] += a;
    ctx->h[1] += b;
    ctx->h[2] += c;
    ctx->h[3] += d;
    ctx->h[4] += e;
}

void sha1_init(sha1_context *ctx) {
    ctx->h[0] = UINT32_C(0x67452301);
    ctx->h[1] = UINT32_C(0xEFCDAB89);
    ctx->h[2] = UINT32_C(0x98BADCFE);
    ctx->h[3] = UINT32_C(0x10325476);
    ctx->h[4] = UINT32_C(0xC3D2E1F0);

    ctx->total_len = 0;
    ctx->buffer_len = 0;
    memset(ctx->buffer, 0, sizeof(ctx->buffer));
}

void sha1_update(sha1_context *ctx, const void *data, size_t len) {
    const uint8_t *bytes = data;

    ctx->total_len += (uint64_t)len;

    while (len > 0) {
        size_t available = SHA1_BLOCK_SIZE - ctx->buffer_len;
        size_t copy_len = len < available ? len : available;

        memcpy(&ctx->buffer[ctx->buffer_len], bytes, copy_len);

        ctx->buffer_len += copy_len;
        bytes += copy_len;
        len -= copy_len;

        if (ctx->buffer_len == SHA1_BLOCK_SIZE) {
            sha1_transform(ctx, ctx->buffer);
            ctx->buffer_len = 0;
        }
    }
}

void sha1_final(sha1_context *ctx, uint8_t digest[20]) {
    uint64_t message_bits = ctx->total_len * UINT64_C(8);

    ctx->buffer[ctx->buffer_len++] = UINT8_C(0x80);

    if (ctx->buffer_len > 56) {
        memset(&ctx->buffer[ctx->buffer_len], 0,
               SHA1_BLOCK_SIZE - ctx->buffer_len);

        sha1_transform(ctx, ctx->buffer);
        ctx->buffer_len = 0;
    }

    memset(&ctx->buffer[ctx->buffer_len], 0, 56 - ctx->buffer_len);

    sha1_store_be64(&ctx->buffer[56], message_bits);
    sha1_transform(ctx, ctx->buffer);

    for (unsigned int i = 0; i < 5; i++) {
        sha1_store_be32(&digest[i * 4U], ctx->h[i]);
    }

    memset(ctx, 0, sizeof(*ctx));
}

void sha1_digest(const void *data, size_t len, uint8_t digest[20]) {
    sha1_context ctx;

    sha1_init(&ctx);
    sha1_update(&ctx, data, len);
    sha1_final(&ctx, digest);
}
