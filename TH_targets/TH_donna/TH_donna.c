#include <stdint.h>      /* donna.h (upstream, unmodified) uses uint8_t without including <stdint.h> */
#include "donna.h"
#include "TH_donna.h"
#include <string.h>
#include <stdint.h>

/* Public input: the peer's public key, Bob's public key from RFC 7748 Section 6.1 */
#define PUBLIC_THEIR_PK { \
    0xde, 0x9e, 0xdb, 0x7d, 0x7b, 0x7d, 0xc1, 0xb4, \
    0xd3, 0x5b, 0x61, 0xc2, 0xec, 0xe4, 0x35, 0x37, \
    0x3f, 0x83, 0x43, 0xc8, 0x5b, 0x78, 0x67, 0x4d, \
    0xad, 0xfc, 0x7e, 0x14, 0x6f, 0x88, 0x2b, 0x4f \
}

uint8_t TH_donna_wrapper(const uint8_t *data){

    const uint8_t their_pk[KEY_LEN] = PUBLIC_THEIR_PK;
    uint8_t shared[KEY_LEN] = {0};
    uint8_t sk[KEY_LEN]     = {0};
    uint8_t ret             = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current private key
    memcpy(sk, data, sizeof(sk));

    curve25519_donna(shared, sk, their_pk);
    // Return one byte of the shared secret as the wrapper result.
    ret ^= shared[0];
    return ret;

}

void TH_donna_wrapper_tb(const uint8_t *data, uint8_t shared[KEY_LEN]){
    const uint8_t their_pk[KEY_LEN] = PUBLIC_THEIR_PK;
    uint8_t sk[KEY_LEN] = {0};

    memcpy(sk, data, sizeof(sk));

    curve25519_donna(shared, sk, their_pk);
}
