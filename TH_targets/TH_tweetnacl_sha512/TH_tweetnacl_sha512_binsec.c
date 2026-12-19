/* 1. Here include the cryptographic library */
#include "tweetnacl.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define MSG_LEN  32
#define HASH_LEN 64

/* 2. Inputs for BINSEC symbolic execution */
uint8_t msg[MSG_LEN];     /* Secret input (the message itself; its length is public) */
uint8_t out[HASH_LEN];    /* Public output */

volatile uint8_t observable_out[HASH_LEN];

int main(void)
{
    /* 3. Call the function under test */
    crypto_hash(out, msg, sizeof(msg));

    /* 4. Preserve every output byte as an observable side effect - Eliminate compiler
        optimizations on the tested function. */
    for (size_t i = 0; i < sizeof(out); i++) {
        observable_out[i] = out[i];
    }

    exit(observable_out[0]);
}
