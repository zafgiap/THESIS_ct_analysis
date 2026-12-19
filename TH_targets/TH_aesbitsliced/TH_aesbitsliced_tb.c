#include "TH_aesbitsliced.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ---- edit these ---- */
/* FIPS-197 Appendix C.1 (AES-128) test vector: first CTR keystream block = AES_k(nonce), nonce = 00112233445566778899aabbccddeeff */
static uint8_t expected[OUT_LEN] = {
    0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
    0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a
};
uint8_t key[KEY_LEN] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
};

/* ========== Also if needed edit the other public inputs of the cryptographic function in TH_targets/TH_aesbitsliced/TH_aesbitsliced.c ==========*/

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
    TH_aesbitsliced_wrapper_tb(key, calculated);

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
