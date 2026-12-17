#include "monocypher.h"
#include <string.h>
#include <stdint.h>

#define MSG_LEN 64

uint8_t TH_chacha20_wrapper(const uint8_t *data){

    uint8_t in[MSG_LEN]  = {0};
    uint8_t out[MSG_LEN] = {0};
    uint8_t key[32]      = {0};
    uint8_t nonce[12]    = {0};
    uint32_t ctr         = 1;
    uint8_t ret          = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current private key
    memcpy(key, data, sizeof(key));

    crypto_chacha20_ietf(out, in, sizeof(in),
                            key, nonce, ctr);
    // Return one byte of the ciphertext as the wrapper result.
    ret ^= out[0];
    return ret;

}

void TH_chacha20_wrapper_tb(const uint8_t *data, uint8_t out[MSG_LEN]){
    uint8_t in[MSG_LEN]  = {0};
    uint8_t key[32]      = {0};
    uint8_t nonce[12]    = {0};
    uint32_t ctr         = 1;

    memcpy(key, data, sizeof(key));

    crypto_chacha20_ietf(out, in, MSG_LEN, key, nonce, ctr);
}