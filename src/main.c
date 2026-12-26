#include "sha1.h"
#include <stdio.h>

int main(void) {
    uint8_t d[SHA1_DIGEST_SIZE];
    sha1((const uint8_t *)"abc", 3, d);
    for (int i = 0; i < 20; i++) printf("%02x", d[i]);
    printf("\n");
    return 0;
}
