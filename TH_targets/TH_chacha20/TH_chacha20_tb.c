#include "TH_chacha20.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ---- edit these ---- */
static uint8_t expected[64] = {  
    0x9f, 0x07, 0xe7, 0xbe, 0x55, 0x51, 0x38, 0x7a,
    0x98, 0xba, 0x97, 0x7c, 0x73, 0x2d, 0x08, 0x0d,
    0xcb, 0x0f, 0x29, 0xa0, 0x48, 0xe3, 0x65, 0x69,
    0x12, 0xc6, 0x53, 0x3e, 0x32, 0xee, 0x7a, 0xed,
    0x29, 0xb7, 0x21, 0x76, 0x9c, 0xe6, 0x4e, 0x43,
    0xd5, 0x71, 0x33, 0xb0, 0x74, 0xd8, 0x39, 0xd5,
    0x31, 0xed, 0x1f, 0x28, 0x51, 0x0a, 0xfb, 0x45,
    0xac, 0xe1, 0x0a, 0x1f, 0x4b, 0x79, 0x4d, 0x6f
};
uint8_t key[32]      = {0};

/* ========== Also if needed edit the other public inputs of the cryptographic function in TH_targets/TH_chacha20/TH_chacha20.c ==========*/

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
    TH_chacha20_wrapper_tb(key, calculated);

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
