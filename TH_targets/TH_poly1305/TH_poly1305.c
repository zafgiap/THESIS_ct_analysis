#include "monocypher.h"
#include "TH_poly1305.h"
#include <string.h>
#include <stdint.h>

/* Public input: the message from RFC 8439 Section 2.5.2 ("Cryptographic Forum Research Group").
   34 bytes = 2 full 16-byte blocks + 1 partial block, so the padding path is exercised too. */
#define PUBLIC_MSG { \
    0x43, 0x72, 0x79, 0x70, 0x74, 0x6f, 0x67, 0x72, \
    0x61, 0x70, 0x68, 0x69, 0x63, 0x20, 0x46, 0x6f, \
    0x72, 0x75, 0x6d, 0x20, 0x52, 0x65, 0x73, 0x65, \
    0x61, 0x72, 0x63, 0x68, 0x20, 0x47, 0x72, 0x6f, \
    0x75, 0x70 \
}

uint8_t TH_poly1305_wrapper(const uint8_t *data){

    const uint8_t msg[MSG_LEN] = PUBLIC_MSG;
    uint8_t mac[MAC_LEN] = {0};
    uint8_t key[32]      = {0};
    uint8_t ret          = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current one-time key (r || s)
    memcpy(key, data, sizeof(key));

    crypto_poly1305(mac, msg, sizeof(msg), key);
    // Return one byte of the tag as the wrapper result.
    ret ^= mac[0];
    return ret;

}

void TH_poly1305_wrapper_tb(const uint8_t *data, uint8_t mac[MAC_LEN]){
    const uint8_t msg[MSG_LEN] = PUBLIC_MSG;
    uint8_t key[32] = {0};

    memcpy(key, data, sizeof(key));

    crypto_poly1305(mac, msg, sizeof(msg), key);
}
