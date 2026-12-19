/* 1. Here include the cryptographic library */
#include "crypto_stream_aes128ctr.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define KEY_LEN   16
#define NONCE_LEN 16
#define OUT_LEN   16

/* 2. Inputs for BINSEC symbolic execution */
uint8_t nonce[NONCE_LEN]; /* Public input */
uint8_t out[OUT_LEN];     /* Public output */
uint8_t key[KEY_LEN];     /* Secret input */

volatile uint8_t observable_out[OUT_LEN];

int main(void)
{
    /* 3. Call the function under test (key schedule + one block of CTR keystream) */
    crypto_stream_aes128ctr(out, sizeof(out), nonce, key);

    /* 4. Preserve every output byte as an observable side effect - Eliminate compiler
        optimizations on the tested function. */
    for (size_t i = 0; i < sizeof(out); i++) {
        observable_out[i] = out[i];
    }

    exit(observable_out[0]);
}
