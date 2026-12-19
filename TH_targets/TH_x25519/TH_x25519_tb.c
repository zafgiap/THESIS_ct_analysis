#include "TH_x25519.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ---- edit these ---- */
/* RFC 7748 Section 6.1 test vector: shared secret K computed from Alice's private key and Bob's public key */
static uint8_t expected[KEY_LEN] = {
    0x4a, 0x5d, 0x9d, 0x5b, 0xa4, 0xce, 0x2d, 0xe1,
    0x72, 0x8e, 0x3b, 0xf4, 0x80, 0x35, 0x0f, 0x25,
    0xe0, 0x7e, 0x21, 0xc9, 0x47, 0xd1, 0x9e, 0x33,
    0x76, 0xf0, 0x9b, 0x3c, 0x1e, 0x16, 0x17, 0x42
};
/* Alice's private key */
uint8_t key[KEY_LEN] = {
    0x77, 0x07, 0x6d, 0x0a, 0x73, 0x18, 0xa5, 0x7d,
    0x3c, 0x16, 0xc1, 0x72, 0x51, 0xb2, 0x66, 0x45,
    0xdf, 0x4c, 0x2f, 0x87, 0xeb, 0xc0, 0x99, 0x2a,
    0xb1, 0x77, 0xfb, 0xa5, 0x1d, 0xb9, 0x2c, 0x2a
};

/* ========== Also if needed edit the other public inputs of the cryptographic function in TH_targets/TH_x25519/TH_x25519.c ==========*/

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
    TH_x25519_wrapper_tb(key, calculated);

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
