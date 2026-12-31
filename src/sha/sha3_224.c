#include "sha3_224.h"
#include <string.h>

void sha3_224_init(sha3_224_ctx *ctx) {
    memset(ctx, 0, sizeof(*ctx));
}

static void sha3_224_absorb_block(sha3_224_ctx *ctx) {
    for (size_t i = 0; i < SHA3_224_RATE / 8; ++i)
        ctx->state[i] ^= load_le64(ctx->buffer + i * 8);
    keccak_f1600(ctx->state);
}

void sha3_224_update(sha3_224_ctx *ctx, const uint8_t *data, size_t len) {
    while (len > 0) {
        size_t take = SHA3_224_RATE - ctx->buflen;
        if (take > len) take = len;
        memcpy(ctx->buffer + ctx->buflen, data, take);
        ctx->buflen += take;
        data += take;
        len -= take;
        if (ctx->buflen == SHA3_224_RATE) {
            sha3_224_absorb_block(ctx);
            ctx->buflen = 0;
        }
    }
}

void sha3_224_final(sha3_224_ctx *ctx, uint8_t out[SHA3_224_DIGEST_SIZE]) {
    memset(ctx->buffer + ctx->buflen, 0, SHA3_224_RATE - ctx->buflen);
    ctx->buffer[ctx->buflen] ^= 0x06;
    ctx->buffer[SHA3_224_RATE - 1] ^= 0x80;
    sha3_224_absorb_block(ctx);

    uint8_t tmp[SHA3_224_RATE];
    for (size_t i = 0; i < SHA3_224_RATE / 8; ++i)
        store_le64(tmp + i * 8, ctx->state[i]);
    memcpy(out, tmp, SHA3_224_DIGEST_SIZE);
}

void sha3_224(const uint8_t *data, size_t len, uint8_t out[SHA3_224_DIGEST_SIZE]) {
    sha3_224_ctx ctx;
    sha3_224_init(&ctx);
    sha3_224_update(&ctx, data, len);
    sha3_224_final(&ctx, out);
}
