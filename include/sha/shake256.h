
#ifndef SHAKE256_H
#define SHAKE256_H

#include "sha3_common.h"

#define SHAKE256_RATE 136

typedef struct {
    uint64_t state[25];
    uint8_t buffer[SHAKE256_RATE];
    size_t buflen;
    int finalized;
} shake256_ctx;

void shake256_init(shake256_ctx *ctx);
void shake256_update(shake256_ctx *ctx, const uint8_t *data, size_t len);
void shake256_final(shake256_ctx *ctx);
void shake256_squeeze(shake256_ctx *ctx, uint8_t *out, size_t outlen);

void shake256(const uint8_t *data, size_t len, uint8_t *out, size_t outlen);

#endif
