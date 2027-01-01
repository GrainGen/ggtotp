#include "sha3_224.h"
#include "sha3_256.h"
#include "sha3_384.h"
#include "sha3_512.h"
#include "shake128.h"
#include "shake256.h"
#include <stdio.h>
#include <string.h>

static void check(const char *name, const uint8_t *got, size_t n, const char *expect) {
    char hex[129];
    for (size_t i = 0; i < n; ++i) sprintf(hex + i * 2, "%02x", got[i]);
    hex[n * 2] = 0;
    printf("%-10s %s %s\n", name, hex, strcmp(hex, expect) == 0 ? "OK" : "FAIL");
}

int main(void) {
    const char *abc = "abc";
    uint8_t d[64];

    sha3_224((const uint8_t *)abc, 3, d);
    check("sha3-224", d, 28,
          "e642824c3f8cf24ad09234ee7d3c766fc9a3a5168d0c94ad73b46fdf");

    sha3_256((const uint8_t *)abc, 3, d);
    check("sha3-256", d, 32,
          "3a985da74fe225b2045c172d6bd390bd855f086e3e9d525b46bfe24511431532");

    sha3_384((const uint8_t *)abc, 3, d);
    check("sha3-384", d, 48,
          "ec01498288516fc926459f58e2c6ad8df9b473cb0fc08c2596da7cf0e49be4b2"
          "98d88cea927ac7f539f1edf228376d25");

    sha3_512((const uint8_t *)abc, 3, d);
    check("sha3-512", d, 64,
          "b751850b1a57168a5693cd924b6b096e08f621827444f70d884f5d0240d2712e"
          "10e116e9192af3c91a7ec57647e3934057340b4cf408d5a56592f8274eec53f0");

    uint8_t x[32];
    shake128((const uint8_t *)abc, 3, x, 32);
    check("shake128", x, 32,
          "5881092dd818bf5cf8a3ddb793fbcba74097d5c526a6d35f97b83351940f2cc8");

    shake256((const uint8_t *)abc, 3, x, 32);
    check("shake256", x, 32,
          "483366601360a8771c6863080cc4114d8db44530f8f1e1ee4f94ea37e78b5739");

    return 0;
}
