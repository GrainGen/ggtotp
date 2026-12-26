#include "sha1.h"
#include <stdio.h>
#include <string.h>

static void print_hex(const uint8_t *d, size_t n) {
    for (size_t i = 0; i < n; ++i) printf("%02x", d[i]);
    printf("\n");
}

static void check(const char *msg, size_t len, const char *expect) {
    uint8_t d[SHA1_DIGEST_SIZE];
    char hex[41];
    sha1((const uint8_t *)msg, len, d);
    for (int i = 0; i < 20; ++i) sprintf(hex + i * 2, "%02x", d[i]);
    printf("%-30s %s %s\n", msg[0] ? msg : "(empty)", hex, strcmp(hex, expect) == 0 ? "OK" : "FAIL");
}

int main(void) {
    check("abc", 3,
          "a9993e364706816aba3e25717850c26c9cd0d89d");
    check("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq", 56,
          "84983e441c3bd26ebaae4aa1f95129e5e54670f1");
    check("", 0,
          "da39a3ee5e6b4b0d3255bfef95601890afd80709");
    return 0;
}
