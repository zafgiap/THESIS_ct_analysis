/* 1. Here include the cryptographic library */
#include <stdint.h>      /* donna.h (upstream, unmodified) uses uint8_t without including <stdint.h> */
#include "donna.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define KEY_LEN 32

/* 2. Inputs for BINSEC symbolic execution */
uint8_t their_pk[KEY_LEN];  /* Public input */
uint8_t shared[KEY_LEN];    /* Public output */
uint8_t sk[KEY_LEN];        /* Secret input */

volatile uint8_t observable_out[KEY_LEN];

int main(void)
{
    /* 3. Call the function under test */
    curve25519_donna(shared, sk, their_pk);

    /* 4. Preserve every output byte as an observable side effect - Eliminate compiler
        optimizations on the tested function. */
    for (size_t i = 0; i < sizeof(shared); i++) {
        observable_out[i] = shared[i];
    }

    exit(observable_out[0]);
}
