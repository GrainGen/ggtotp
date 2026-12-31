#ifndef SHA512_256_H
#define SHA512_256_H

#include "sha2_common.h"

#define SHA512_256_DIGEST_SIZE 32
#define SHA512_256_BLOCK_SIZE 128

typedef struct {
    uint64_t state[8];
    uint64_t bitlen_hi;
    uint64_t bitlen_lo;
    uint8_t buffer[SHA512_256_BLOCK_SIZE];
    size_t buflen;

} sha512_256_ctx;

void sha512_256_init(sha512_256_ctx *ctx);
void sha512_256_update(sha512_256_ctx *ctx, const uint8_t *data, size_t len);
void sha512_256_final(sha512_256_ctx *ctx, uint8_t out[SHA512_256_DIGEST_SIZE]);
void sha512_256(const uint8_t *data, size_t len, uint8_t out[SHA512_256_DIGEST_SIZE]);

#endif
