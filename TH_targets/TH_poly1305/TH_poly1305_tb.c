#include "TH_poly1305.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ---- edit these ---- */
/* RFC 8439 Section 2.5.2 test vector */
static uint8_t expected[MAC_LEN] = {
    0xa8, 0x06, 0x1d, 0xc1, 0x30, 0x51, 0x36, 0xc6,
    0xc2, 0x2b, 0x8b, 0xaf, 0x0c, 0x01, 0x27, 0xa9
};
uint8_t key[32] = {
    0x85, 0xd6, 0xbe, 0x78, 0x57, 0x55, 0x6d, 0x33,
    0x7f, 0x44, 0x52, 0xfe, 0x42, 0xd5, 0x06, 0xa8,
    0x01, 0x03, 0x80, 0x8a, 0xfb, 0x0d, 0xb2, 0xfd,
    0x4a, 0xbf, 0xf6, 0xaf, 0x41, 0x49, 0xf5, 0x1b
};

/* ========== Also if needed edit the other public inputs of the cryptographic function in TH_targets/TH_poly1305/TH_poly1305.c ==========*/

/* -------------------- */

static void print_hex(const char *label, const uint8_t *data, size_t length)
{
    printf("%s0x", label);
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    putchar('\n');
}

int main(void)
{
    uint8_t calculated[sizeof(expected)];
    TH_poly1305_wrapper_tb(key, calculated);

    print_hex("expected = ", expected, sizeof(expected));
    print_hex("calculated = ", calculated, sizeof(calculated));
    print_hex("private input    = ", key, sizeof(key));

    if (memcmp(expected, calculated, sizeof(expected)) == 0) {
        puts("Result: PASS");
        return 0;
    }

    puts("Result: FAIL");
    return 1;
}
