#include "tweetnacl.h"
#include "TH_tweetnacl_salsa20.h"
#include <string.h>
#include <stdint.h>

/* Public input: the 8-byte nonce (IV), all zero, as in the eSTREAM Salsa20/20 test vectors
   (256-bit key, Set 1). The block counter starts at 0 (fixed by the TweetNaCl API). */
#define PUBLIC_NONCE { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }

uint8_t TH_tweetnacl_salsa20_wrapper(const uint8_t *data){

    const uint8_t nonce[NONCE_LEN] = PUBLIC_NONCE;
    uint8_t out[OUT_LEN] = {0};
    uint8_t key[KEY_LEN] = {0};
    uint8_t ret          = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current secret key
    memcpy(key, data, sizeof(key));

    // Salsa20/20 keystream generation (one 64-byte block)
    crypto_stream_salsa20(out, sizeof(out), nonce, key);
    // Return one byte of the keystream as the wrapper result.
    ret ^= out[0];
    return ret;

}

void TH_tweetnacl_salsa20_wrapper_tb(const uint8_t *data, uint8_t out[OUT_LEN]){
    const uint8_t nonce[NONCE_LEN] = PUBLIC_NONCE;
    uint8_t key[KEY_LEN] = {0};

    memcpy(key, data, sizeof(key));

    crypto_stream_salsa20(out, OUT_LEN, nonce, key);
}
