#include "TH_tweetnacl_salsa20.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ---- edit these ---- */
/* eSTREAM Salsa20/20 test vector, 256-bit key, Set 1, vector 0:
   key = 80 00 .. 00, IV = 00 .. 00, stream[0..63] */
static uint8_t expected[OUT_LEN] = {
    0xe3, 0xbe, 0x8f, 0xdd, 0x8b, 0xec, 0xa2, 0xe3,
    0xea, 0x8e, 0xf9, 0x47, 0x5b, 0x29, 0xa6, 0xe7,
    0x00, 0x39, 0x51, 0xe1, 0x09, 0x7a, 0x5c, 0x38,
    0xd2, 0x3b, 0x7a, 0x5f, 0xad, 0x9f, 0x68, 0x44,
    0xb2, 0x2c, 0x97, 0x55, 0x9e, 0x27, 0x23, 0xc7,
    0xcb, 0xbd, 0x3f, 0xe4, 0xfc, 0x8d, 0x9a, 0x07,
    0x44, 0x65, 0x2a, 0x83, 0xe7, 0x2a, 0x9c, 0x46,
    0x18, 0x76, 0xaf, 0x4d, 0x7e, 0xf1, 0xa1, 0x17
};
uint8_t key[KEY_LEN] = { 0x80 };   /* 80 00 00 .. 00 */

/* ========== Also if needed edit the other public inputs of the cryptographic function in TH_targets/TH_tweetnacl_salsa20/TH_tweetnacl_salsa20.c ==========*/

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
    TH_tweetnacl_salsa20_wrapper_tb(key, calculated);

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
