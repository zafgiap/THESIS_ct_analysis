/* 1. Here include the cryptographic library */
#include "monocypher.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define KEY_LEN   32
#define NONCE_LEN 24
#define MSG_LEN   64

/* 2. Inputs for BINSEC symbolic execution */
uint8_t in[MSG_LEN];        /* Public input */
uint8_t out[MSG_LEN];       /* Public output */
uint8_t key[KEY_LEN];       /* Secret input */
uint8_t nonce[NONCE_LEN];   /* Public input */
uint64_t ctr;               /* Public input */

volatile uint8_t observable_out[MSG_LEN];

int main(void)
{
    /* 3. Call the function under test */
    crypto_chacha20_x(out, in, sizeof(in), key, nonce, ctr);

    /* 4. Preserve every output byte as an observable side effect - Eliminate compiler
        optimizations on the tested function. */
    for (size_t i = 0; i < sizeof(out); i++) {
        observable_out[i] = out[i];
    }

    exit(observable_out[0]);
}
