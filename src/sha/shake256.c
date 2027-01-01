#include "shake256.h"
#include <string.h>

static uint8_t state_byte(const uint64_t state[25], size_t idx) {
    return (uint8_t)(state[idx / 8] >> (8 * (idx % 8)));
}

static void shake256_absorb_block(shake256_ctx *ctx) {
    for (size_t i = 0; i < SHAKE256_RATE / 8; ++i)
        ctx->state[i] ^= load_le64(ctx->buffer + i * 8);
    keccak_f1600(ctx->state);
}

void shake256_init(shake256_ctx *ctx) { memset(ctx, 0, sizeof(*ctx)); }

void shake256_update(shake256_ctx *ctx, const uint8_t *data, size_t len) {
    while (len > 0) {
        size_t take = SHAKE256_RATE - ctx->buflen;
        if (take > len) take = len;
        memcpy(ctx->buffer + ctx->buflen, data, take);
        ctx->buflen += take;
        data += take;
        len -= take;
        if (ctx->buflen == SHAKE256_RATE) {
            shake256_absorb_block(ctx);
            ctx->buflen = 0;
        }
    }
}

void shake256_final(shake256_ctx *ctx) {
    memset(ctx->buffer + ctx->buflen, 0, SHAKE256_RATE - ctx->buflen);
    ctx->buffer[ctx->buflen] ^= 0x1F;
    ctx->buffer[SHAKE256_RATE - 1] ^= 0x80;
    shake256_absorb_block(ctx);
    ctx->finalized = 1;
}

void shake256_squeeze(shake256_ctx *ctx, uint8_t *out, size_t outlen) {
    if (!ctx->finalized) shake256_final(ctx);
    while (outlen > 0) {
        size_t take = SHAKE256_RATE;
        if (take > outlen) take = outlen;
        for (size_t i = 0; i < take; ++i)
            out[i] = state_byte(ctx->state, i);
        out += take;
        outlen -= take;
        if (outlen > 0) keccak_f1600(ctx->state);
    }
}

void shake256(const uint8_t *data, size_t len, uint8_t *out, size_t outlen) {
    shake256_ctx ctx;
    shake256_init(&ctx);
    shake256_update(&ctx, data, len);
    shake256_final(&ctx);
    shake256_squeeze(&ctx, out, outlen);
}
