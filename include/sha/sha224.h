#ifndef SHA224_H
#define SHA224_H

#include "sha2_common.h"

#define SHA224_DIGEST_SIZE 28
#define SHA224_BLOCK_SIZE 64

typedef struct {
    uint32_t state[8];
    uint64_t bitlen;
    uint8_t buffer[SHA224_BLOCK_SIZE];
    size_t buflen;
} sha224_ctx;

void sha224_init(sha224_ctx *ctx);
void sha224_update(sha224_ctx *ctx, const uint8_t *data, size_t len);
void sha224_final(sha224_ctx *ctx, uint8_t out[SHA224_DIGEST_SIZE]);
void sha224(const uint8_t *data, size_t len, uint8_t out[SHA224_DIGEST_SIZE]);

#endif
