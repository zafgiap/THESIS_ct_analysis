/* 1. Here include the cryptographic library */
#include "monocypher.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define MSG_LEN 34
#define MAC_LEN 16

/* 2. Inputs for BINSEC symbolic execution */
uint8_t msg[MSG_LEN];   /* Public input */
uint8_t mac[MAC_LEN];   /* Public output */
uint8_t key[32];        /* Secret input */

volatile uint8_t observable_out[MAC_LEN];

int main(void)
{
    /* 3. Call the function under test */
    crypto_poly1305(mac, msg, sizeof(msg), key);

    /* 4. Preserve every output byte as an observable side effect - Eliminate compiler
        optimizations on the tested function. */
    for (size_t i = 0; i < sizeof(mac); i++) {
        observable_out[i] = mac[i];
    }

    exit(observable_out[0]);
}
