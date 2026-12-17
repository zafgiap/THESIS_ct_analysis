/* 1. Here include the cryptographic library */
#include "monocypher.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define MSG_LEN 32

/* 2. Inputs for BINSEC symbolic execution */
uint8_t in[MSG_LEN];    /* Public length */
uint8_t out[MSG_LEN];   /* Public length */
uint8_t key[32];        /* Secret input */
uint8_t nonce[12];      /* Public length */
uint32_t ctr;           /* Public length */

volatile uint8_t observable_out[MSG_LEN];

int main(void)
{
    /* 3. Call the function under test */
    crypto_chacha20_ietf(out, in, sizeof(in), key, nonce, ctr);

    /* 4. Preserve every output byte as an observable side effect - Eliminate compiler 
        optimizations on the tested function. */
    for (size_t i = 0; i < sizeof(out); i++) {
        observable_out[i] = out[i];
    }

    exit(observable_out[0]);
}
