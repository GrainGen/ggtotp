#ifndef SHA3_224_H
#define SHA3_224_H

#include "sha3_common.h"

#define SHA3_224_DIGEST_SIZE 28
#define SHA3_224_RATE 144

typedef struct {
    uint64_t state[25];
    uint8_t buffer[SHA3_224_RATE];
    size_t buflen;
    int squeezing;
} sha3_224_ctx;

void sha3_224_init(sha3_224_ctx *ctx);
void sha3_224_update(sha3_224_ctx *ctx, const uint8_t *data, size_t len);
void sha3_224_final(sha3_224_ctx *ctx, uint8_t out[SHA3_224_DIGEST_SIZE]);
void sha3_224(const uint8_t *data, size_t len, uint8_t out[SHA3_224_DIGEST_SIZE]);

#endif
