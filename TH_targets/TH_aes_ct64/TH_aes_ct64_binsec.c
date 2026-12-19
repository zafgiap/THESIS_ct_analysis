/* 1. Here include the cryptographic library */
#include "bearssl_block.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define KEY_LEN   16
#define BLOCK_LEN 16

/* 2. Inputs for BINSEC symbolic execution */
uint8_t buf[BLOCK_LEN];   /* Public input (plaintext), overwritten in place with the ciphertext */
uint8_t iv[BLOCK_LEN];    /* Public input */
uint8_t key[KEY_LEN];     /* Secret input */

volatile uint8_t observable_out[BLOCK_LEN];

int main(void)
{
    br_aes_ct64_cbcenc_keys ctx;

    /* 3. Call the function under test (key schedule + one block encryption) */
    br_aes_ct64_cbcenc_init(&ctx, key, sizeof(key));
    br_aes_ct64_cbcenc_run(&ctx, iv, buf, sizeof(buf));

    /* 4. Preserve every output byte as an observable side effect - Eliminate compiler
        optimizations on the tested function. */
    for (size_t i = 0; i < sizeof(buf); i++) {
        observable_out[i] = buf[i];
    }

    exit(observable_out[0]);
}
