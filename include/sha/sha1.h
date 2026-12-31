#ifndef SHA1_H
#define SHA1_H

#include <stdint.h>
#include <stddef.h>

#define SHA1_DIGEST_SIZE 20
#define SHA1_BLOCK_SIZE 64

typedef struct {
    uint32_t h[5];
    uint64_t len;
    uint8_t buf[SHA1_BLOCK_SIZE];
    size_t buflen;
} sha1_ctx;

void sha1_init(sha1_ctx *ctx);
void sha1_update(sha1_ctx *ctx, const uint8_t *data, size_t len);
void sha1_final(sha1_ctx *ctx, uint8_t digest[SHA1_DIGEST_SIZE]);

void sha1(const uint8_t *data, size_t len, uint8_t digest[SHA1_DIGEST_SIZE]);

#endif
