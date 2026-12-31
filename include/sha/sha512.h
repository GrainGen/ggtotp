#ifndef SHA512_H
#define SHA512_H

#include "sha2_common.h"

#define SHA512_DIGEST_SIZE 64
#define SHA512_BLOCK_SIZE 128

typedef struct {
    uint64_t state[8];
    uint64_t bitlen_hi;
    uint64_t bitlen_lo;
    uint8_t buffer[SHA512_BLOCK_SIZE];
    size_t buflen;
} sha512_ctx;

void sha512_init(sha512_ctx *ctx);
void sha512_update(sha512_ctx *ctx, const uint8_t *data, size_t len);
void sha512_final(sha512_ctx *ctx, uint8_t out[SHA512_DIGEST_SIZE]);
void sha512(const uint8_t *data, size_t len, uint8_t out[SHA512_DIGEST_SIZE]);

#endif
