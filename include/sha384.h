#ifndef SHA384_H
#define SHA384_H

#include "sha2_common.h"

#define SHA384_DIGEST_SIZE 48
#define SHA384_BLOCK_SIZE 128

typedef struct {
    uint32_t state[8];
    uint64_t bitlen_hi;
    uint64_t bitlen_lo;
    uint8_t buffer[SHA384_BLOCK_SIZE];
    size_t buflen;
} sha384_ctx;

void sha384_init(sha384_ctx *ctx);
void sha384_update(sha384_ctx *ctx, const uint8_t *data, size_t len);
void sha384_final(sha384_ctx *ctx, uint8_t out[SHA384_DIGEST_SIZE]);
void sha384(const uint8_t *data, size_t len, uint8_t out[SHA384_DIGEST_SIZE]);

#endif
