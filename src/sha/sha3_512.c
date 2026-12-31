#include "sha3_512.h"
#include <string.h>

void sha3_512_init(sha3_512_ctx *ctx) { memset(ctx, 0, sizeof(*ctx)); }

static void sha3_512_absorb_block(sha3_512_ctx *ctx) {
    for (size_t i = 0; i < SHA3_512_RATE / 8; ++i)
        ctx->state[i] ^= load_le64(ctx->buffer + i * 8);
    keccak_f1600(ctx->state);
}

void sha3_512_update(sha3_512_ctx *ctx, const uint8_t *data, size_t len) {
    while (len > 0) {
        size_t take = SHA3_512_RATE - ctx->buflen;
        if (take > len) take = len;
        memcpy(ctx->buffer + ctx->buflen, data, take);
        ctx->buflen += take;
        data += take;
        len -= take;
        if (ctx->buflen == SHA3_512_RATE) {
            sha3_512_absorb_block(ctx);
            ctx->buflen = 0;
        }
    }
}

void sha3_512_final(sha3_512_ctx *ctx, uint8_t out[SHA3_512_DIGEST_SIZE]) {
    memset(ctx->buffer + ctx->buflen, 0, SHA3_512_RATE - ctx->buflen);
    ctx->buffer[SHA3_512_RATE - 1] ^= 0x80;
    sha3_512_absorb_block(ctx);

    uint8_t tmp[SHA3_512_RATE];
    for (size_t i = 0; i < SHA3_512_RATE / 8; ++i)
        store_le64(tmp + i * 8, ctx->state[i]);
    memcpy(out, tmp, SHA3_512_DIGEST_SIZE);
}

void sha3_512(const uint8_t *data, size_t len, uint8_t out[SHA3_512_DIGEST_SIZE]) {
    sha3_512_ctx ctx;
    sha3_512_init(&ctx);
    sha3_512_update(&ctx, data, len);
    sha3_512_final(&ctx, out);
}
