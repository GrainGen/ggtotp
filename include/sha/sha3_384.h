#ifndef SHA3_384_H
#define SHA3_384_H

#include "sha3_common.h"

#define SHA3_384_DIGEST_SIZE 48
#define SHA3_384_RATE 104

typedef struct {
    uint64_t state[25];
    uint8_t buffer[SHA3_384_RATE];
    size_t buflen;
} sha3_384_ctx;

void sha3_384_init(sha3_384_ctx *ctx);
void sha3_384_update(sha3_384_ctx *ctx, const uint8_t *data, size_t len);
void sha3_384_final(sha3_384_ctx *ctx, uint8_t out[SHA3_384_DIGEST_SIZE]);
void sha3_384(const uint8_t *data, size_t len, uint8_t out[SHA3_384_DIGEST_SIZE]);

#endif
