#include "shake128.h"
#include <string.h>

void shake128_init(shake128_ctx *ctx) { memset(ctx, 0, sizeof(*ctx)); }

static void shake128_absorb_block(shake128_ctx *ctx) {
    for (size_t i = 0; i < SHAKE128_RATE / 8; ++i)
        ctx->state[i] ^= load_le64(ctx->buffer + i * 8);
    keccak_f1600(ctx->state);
}

static uint8_t state_byte(const uint64_t state[25], size_t idx) {
    return (uint8_t)(state[idx / 8] >> (8 * (idx % 8)));
}

void shake128_update(shake128_ctx *ctx, const uint8_t *data, size_t len) {
    while (len > 0) {
        size_t take = SHAKE128_RATE - ctx->buflen;
        if (take > len) take = len;
        memcpy(ctx->buffer + ctx->buflen, data, take);
        ctx->buflen += take;
        data += take;
        len -= take;
        if (ctx->buflen == SHAKE128_RATE) {
            shake128_absorb_block(ctx);
            ctx->buflen = 0;
        }
    }
}

void shake128_final(shake128_ctx *ctx) {
    memset(ctx->buffer + ctx->buflen, 0, SHAKE128_RATE - ctx->buflen);
    ctx->buffer[ctx->buflen] ^= 0x1F;
    ctx->buffer[SHAKE128_RATE - 1] ^= 0x80;
    shake128_absorb_block(ctx);
    ctx->finalized = 1;
}

void shake128_squeeze(shake128_ctx *ctx, uint8_t *out, size_t outlen) {
    if (!ctx->finalized) shake128_final(ctx);
    while (outlen > 0) {
        size_t take = SHAKE128_RATE;
        if (take > outlen) take = outlen;
        for (size_t i = 0; i < take; ++i)
            out[i] = state_byte(ctx->state, i);
        out += take;
        outlen -= take;
        if (outlen > 0) keccak_f1600(ctx->state);
    }
}

void shake128(const uint8_t *data, size_t len, uint8_t *out, size_t outlen) {
    shake128_ctx ctx;
    shake128_init(&ctx);
    shake128_update(&ctx, data, len);
    shake128_final(&ctx);
    shake128_squeeze(&ctx, out, outlen);
}
