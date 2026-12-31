#include "sha224.h"
#include "sha256.h"
#include "sha384.h"
#include "sha512.h"
#include "sha512_224.h"
#include "sha512_256.h"
#include <stdio.h>
#include <string.h>

static void print_hex(const uint8_t *d, size_t n) {
    for (size_t i = 0; i < n; ++i) printf("%02x", d[i]);
    printf("\n");
}

static void check224(const char *msg, size_t len, const char *expect) {
    uint8_t d[SHA224_DIGEST_SIZE];
    char hex[SHA224_DIGEST_SIZE * 2 + 1];
    sha224((const uint8_t *)msg, len, d);
    for (int i = 0; i < SHA224_DIGEST_SIZE; ++i)
        sprintf(hex + i * 2, "%02x", d[i]);
    printf("sha224  %-50s %s %s\n", msg[0] ? msg : "(empty)", hex, strcmp(hex, expect) == 0 ? "OK" : "FAIL");
}

static void check256(const char *msg, size_t len, const char *expect) {
    uint8_t d[SHA256_DIGEST_SIZE];
    char hex[SHA256_DIGEST_SIZE * 2 + 1];
    sha256((const uint8_t *)msg, len, d);
    for (int i = 0; i < SHA256_DIGEST_SIZE; ++i)
        sprintf(hex + i * 2, "%02x", d[i]);
    printf("sha256  %-50s %s %s\n", msg[0] ? msg : "(empty)", hex, strcmp(hex, expect) == 0 ? "OK" : "FAIL");
}

static void check384(const char *msg, size_t len, const char *expect) {
    uint8_t d[SHA384_DIGEST_SIZE];
    char hex[SHA384_DIGEST_SIZE * 2 + 1];
    sha384((const uint8_t *)msg, len, d);
    for (int i = 0; i < SHA384_DIGEST_SIZE; ++i)
        sprintf(hex + i * 2, "%02x", d[i]);
    printf("sha384  %-50s %s %s\n", msg[0] ? msg : "(empty)", hex, strcmp(hex, expect) == 0 ? "OK" : "FAIL");
}

static void check512(const char *msg, size_t len, const char *expect) {
    uint8_t d[SHA512_DIGEST_SIZE];
    char hex[SHA512_DIGEST_SIZE * 2 + 1];
    sha512((const uint8_t *)msg, len, d);
    for (int i = 0; i < SHA512_DIGEST_SIZE; ++i)
        sprintf(hex + i * 2, "%02x", d[i]);
    printf("sha512  %-50s %s %s\n", msg[0] ? msg : "(empty)", hex, strcmp(hex, expect) == 0 ? "OK": "FAIL");
}

static void check512_224(const char *msg, size_t len, const char *expect) {
    uint8_t d[SHA512_224_DIGEST_SIZE];
    char hex[SHA512_224_DIGEST_SIZE * 2 + 1];
    sha512_224((const uint8_t *)msg, len, d);
    for (int i = 0; i < SHA512_224_DIGEST_SIZE; ++i)
        sprintf(hex + i * 2, "%02x", d[i]);
    printf("sha512/224  %-50s %s %s\n", msg[0] ? msg : "(empty)", hex, strcmp(hex, expect) == 0 ? "OK" : "FAIL");
}

static void check512_256(const char *msg, size_t len, const char *expect) {
    uint8_t d[SHA512_256_DIGEST_SIZE];
    char hex[SHA512_256_DIGEST_SIZE * 2 + 1];
    sha512_256((const uint8_t *)msg, len, d);
    for (int i = 0; i < SHA512_256_DIGEST_SIZE; ++i)
        sprintf(hex + i * 2, "%02x", d[i]);
    printf("sha512/256  %-50s %s %s\n", msg[0] ? msg : "(empty)", hex, strcmp(hex, expect) == 0 ? "OK" : "FAIL");
}

int main(void) {
    const char *m1 = "abc";
    const char *m2 = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";

    check224("abc", 3,
             "23097d223405d8228642a477bda255b32aadbce4bda0b3f7e36c9da7");
    check224(m2, 56,
             "75388b16512776cc5dba5da1fd890150b0c6455cb4f58b1952522525");
    check224("", 0,
             "d14a028c2a3a2bc9476102bb288234c415a2b01f828ea62ac5b3e42f");

    check256("abc", 3,
             "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    check256(m2, 56,
             "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    check256("", 0,
             "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");

    check384("abc", 3,
             "cb00753f45a35e8bb5a03d699ac65007272c32ab0eded1631a8b605a43ff5bed"
             "8086072ba1e7cc2358baeca134c825a7");
    check384(m2, 56,
             "3391fdddfc8dc7393707a65b1b4709397cf8b1d162af05abfe8f450de5f36bc6"
             "b0455a8520bc4e6f5fe95b1fe3c8452b");
    check384("", 0,
             "38b060a751ac96384cd9327eb1b1e36a21fdb71114be07434c0cc7bf63f6e1da"
             "274edebfe76f65fbd51ad2f14898b95b");

    check512("abc", 3,
             "ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a"
             "2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f");
    check512(m2, 56,
             "8e959b75dae313da8cf4f72814fc143f8f7779c6eb9f7fa17299aeadb6889018"
             "501d289e4900f7e4331b99dec4b5433ac7d329eeb6dd26545e96e55b874be909");
    check512("", 0,
             "cf83e1357eefb8bdf1542850d66d8007d620e4050b5715dc83f4a921d36ce9ce"
             "47d0d13c5d85f2b0ff8318d2877eec2f63b931bd47417a81a538327af927da3e");

    check512_224("abc", 3,
                 "4634270f707b6a54daae7530460842e20e37ed265ceee9a43e8924aa");
    check512_224("", 0,
                 "6ed0dd02806fa89e25de060c19d3ac86cabb87d6a0ddd05c333b84f4");

    check512_256("abc", 3,
                 "53048e2681941ef99b2e29b76b4c7dabe4c2d0c634fc6d46e0e2f13107e7af23");
    check512_256("", 0,
                 "c672b8d1ef56ed28ab87c3622c5114069bdd3ad7b8f9737498d0c01ecef0967a");
    return 0;
}











