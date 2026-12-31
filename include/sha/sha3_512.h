#ifndef SHA3_512_H
#define SHA3_512_H

#include "sha3_common.h"

#define SHA3_512_DIGEST_SIZE 64
#define SHA3_512_RATE 72

#include <sha3.h>

typedef struct {
    uint64_t state[25];
    uint8_t buffer[SHA3_512_RATE];
    size_t buflen;
} sha3_512_ctx;

void sha3_512_init(sha3_512_ctx *ctx);
void sha3_512_update(sha3_512_ctx *ctx, const uint8_t *data, size_t len);
void sha3_512_final(sha3_512_ctx *ctx, uint8_t out[SHA3_512_DIGEST_SIZE]);
void sha3_512(const uint8_t *data, size_t len, uint8_t out[SHA3_512_DIGEST_SIZE]);

#endif
