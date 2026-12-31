#ifndef SHA3_256_H
#define SHA3_256_H

#include "sha3_common.h"

#define SHA3_256_DIGEST_SIZE 32
#define SHA3_256_RATE 136

typedef struct {
    uint64_t state[25];
    uint8_t buffer[SHA3_256_RATE];
    size_t buflen;
} sha3_256_ctx;

void sha3_256_init(sha3_256_ctx *ctx);
void sha3_256_update(sha3_256_ctx *ctx, const uint8_t *data, size_t len);
void sha3_256_final(sha3_256_ctx *ctx, uint8_t out[SHA3_256_DIGEST_SIZE]);
void sha3_256(const uint8_t *data, size_t len, uint8_t out[SHA3_256_DIGEST_SIZE]);

#endif
