#ifndef SHAKE128_H
#define SHAKE128_H

#include "sha3_common.h"

#define SHAKE128_RATE 168

typedef struct {
    uint64_t state[25];
    uint8_t buffer[SHAKE128_RATE];
    size_t buflen;
    int finalized;
} shake128_ctx;

void shake128_init(shake128_ctx *ctx);
void shake128_update(shake128_ctx *ctx, const uint8_t *data, size_t len);
void shake128_final(shake128_ctx *ctx);
void shake128_squeeze(shake128_ctx *ctx, uint8_t *out, size_t outlen);

void shake128(const uint8_t *data, size_t len, uint8_t *out, size_t outlen);

#endif
