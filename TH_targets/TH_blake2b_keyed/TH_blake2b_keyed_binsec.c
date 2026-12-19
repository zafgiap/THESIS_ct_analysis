/* 1. Here include the cryptographic library */
#include "monocypher.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define KEY_LEN  64
#define MSG_LEN  64
#define HASH_LEN 64

/* 2. Inputs for BINSEC symbolic execution */
uint8_t msg[MSG_LEN];     /* Public input */
uint8_t hash[HASH_LEN];   /* Public output */
uint8_t key[KEY_LEN];     /* Secret input */

volatile uint8_t observable_out[HASH_LEN];

int main(void)
{
    /* 3. Call the function under test */
    crypto_blake2b_keyed(hash, sizeof(hash), key, sizeof(key), msg, sizeof(msg));

    /* 4. Preserve every output byte as an observable side effect - Eliminate compiler
        optimizations on the tested function. */
    for (size_t i = 0; i < sizeof(hash); i++) {
        observable_out[i] = hash[i];
    }

    exit(observable_out[0]);
}
