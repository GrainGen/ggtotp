#include "sha3_common.h"
#include <string.h>

static const uint64_t RC[24] = {
    0x0000000000000001ULL, 0x0000000000008082ULL,
    0x800000000000808aULL, 0x8000000080008000ULL,
    0x000000000000808bULL, 0x0000000080000001ULL,
    0x8000000080008081ULL, 0x8000000000008009ULL,
    0x000000000000008aULL, 0x0000000000000088ULL,
    0x0000000080008009ULL, 0x000000008000000aULL,
    0x000000008000808bULL, 0x800000000000008bULL,
    0x8000000000008089ULL, 0x8000000000008003ULL,
    0x8000000000008002ULL, 0x8000000000000080ULL,
    0x000000000000800aULL, 0x800000008000000aULL,
    0x8000000080008081ULL, 0x8000000000008080ULL,
    0x0000000080000001ULL, 0x8000000080008008ULL
};

static const unsigned RHO[25] = {
    0, 1, 62, 28, 27,
    36, 44, 6, 55, 20,
    3, 10, 43, 25, 39,
    41, 45, 15, 21, 8,
    18, 2, 61, 56, 14
};

static const unsigned PI[25] = {
     0, 10, 20,  5, 15,
    16,  1, 11, 21,  6,
     7, 17,  2, 12, 22,
    23,  8, 18,  3, 13,
    14, 24,  9, 19,  4
};

void keccak_f1600(uint64_t state[25]) {
    uint64_t C[5];
    uint64_t D[5];
    uint64_t B[25];

    for (int round = 0; round < 24; ++round) {
        for (int x = 0; x < 5; ++x) 
            C[x] = state[x] ^ state[x + 5] ^ state[x + 10] ^ state[x + 15] ^ state[x + 20];

        for (int x = 0; x < 5; ++x)
            D[x] = C[(x + 4) % 5] ^ rotl64(C[(x + 1) % 5], 1);

        for (int x = 0; x < 5; ++x)
            for (int y = 0; y < 5; ++y) 
                state[x + 5 * y] ^= D[x];

        for (int i = 0; i < 25; ++i)
            B[PI[i]] = rotl64(state[i], RHO[i]);

        for (int y = 0; y < 5; ++y) {
            int base = 5 * y;
            for (int x = 0; x < 5; ++x)
                state[base + x] = B[base + x] ^ ((~B[base + (x + 1) % 5]) & B[base + (x + 2) % 5]);
        }

        state[0] ^= RC[round];
    }

}
