#ifndef SHA1_H
#define SHA1_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t h[5];
    uint64_t total_len; // the total length of the given text
    uint8_t buffer[64];
    size_t buffer_len; // how much buffer is filled curretnly
} sha1_context;

void sha1_init(sha1_context *ctx);
void sha1_update(sha1_context *ctx, const void *data, size_t len);
void sha1_final(sha1_context *ctx, uint8_t digest[20]);
void sha1_digest(const void *data, size_t len, uint8_t digest[20]);
int sha1_test(char *text, char *output);

#endif
