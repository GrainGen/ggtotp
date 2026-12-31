#ifndef SHA512_224_H
#define SHA512_224_H

#include "sha2_common.h"

#define SHA512_224_DIGEST_SIZE 28
#define SHA512_224_BLOCK_SIZE 128

typedef struct {
    uint64_t state[8];
    uint64_t bitlen_hi;
    uint64_t bitlen_lo;
    uint8_t buffer[SHA512_224_BLOCK_SIZE];
    size_t buflen;
} sha512_224_ctx;

void sha512_224_init(sha512_224_ctx *ctx);
void sha512_224_update(sha512_224_ctx *ctx, const uint8_t *data, size_t len);
void sha512_224_final(sha512_224_ctx *ctx, uint8_t out[SHA512_224_DIGEST_SIZE]);
void sha512_224(const uint8_t *data, size_t len, uint8_t out[SHA512_224_DIGEST_SIZE]);

#endif
