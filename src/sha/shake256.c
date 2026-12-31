#include "shake256.h"
#include <string.h>

static uint8_t state_byte(const uint64_t state[25], size_t idx);

static void shake256_absorb_block(shake256_ctx *ctx);

void shake256_init(shake256_ctx *ctx);

void shake256_update(shake256_ctx *ctx, const uint8_t *data, size_t len);

void shake256_final(shake256_ctx *ctx);

void shake256_squeeze(shake256_ctx *ctx, uint8_t *out, size_t outlen);

void shake256(const uint8_t *data, size_t len, uint8_t *out, size_t outlen);
