#include "monocypher.h"
#include "TH_xchacha20.h"
#include <string.h>
#include <stdint.h>

/* Public inputs: from draft-irtf-cfrg-xchacha-03, Appendix A.3.2.2 (XChaCha20, block counter = 1). */

/* Plaintext: the first 64 bytes of the draft's text:
   'The dhole (pronounced "dole") is also known as the Asiatic wild ' */
#define PUBLIC_PT { \
    0x54, 0x68, 0x65, 0x20, 0x64, 0x68, 0x6f, 0x6c, \
    0x65, 0x20, 0x28, 0x70, 0x72, 0x6f, 0x6e, 0x6f, \
    0x75, 0x6e, 0x63, 0x65, 0x64, 0x20, 0x22, 0x64, \
    0x6f, 0x6c, 0x65, 0x22, 0x29, 0x20, 0x69, 0x73, \
    0x20, 0x61, 0x6c, 0x73, 0x6f, 0x20, 0x6b, 0x6e, \
    0x6f, 0x77, 0x6e, 0x20, 0x61, 0x73, 0x20, 0x74, \
    0x68, 0x65, 0x20, 0x41, 0x73, 0x69, 0x61, 0x74, \
    0x69, 0x63, 0x20, 0x77, 0x69, 0x6c, 0x64, 0x20 \
}

/* 24-byte nonce (IV) 404142434445464748494a4b4c4d4e4f5051525354555658 */
#define PUBLIC_NONCE { \
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, \
    0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, \
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x58 \
}

uint8_t TH_xchacha20_wrapper(const uint8_t *data){

    const uint8_t in[MSG_LEN]       = PUBLIC_PT;
    const uint8_t nonce[NONCE_LEN]  = PUBLIC_NONCE;
    uint8_t out[MSG_LEN] = {0};
    uint8_t key[KEY_LEN] = {0};
    uint8_t ret          = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current secret key
    memcpy(key, data, sizeof(key));

    // HChaCha20 subkey derivation (key + first 16 nonce bytes) + ChaCha20 with the last 8 nonce bytes
    crypto_chacha20_x(out, in, sizeof(in), key, nonce, CTR);
    // Return one byte of the ciphertext as the wrapper result.
    ret ^= out[0];
    return ret;

}

void TH_xchacha20_wrapper_tb(const uint8_t *data, uint8_t out[MSG_LEN]){
    const uint8_t in[MSG_LEN]       = PUBLIC_PT;
    const uint8_t nonce[NONCE_LEN]  = PUBLIC_NONCE;
    uint8_t key[KEY_LEN] = {0};

    memcpy(key, data, sizeof(key));

    crypto_chacha20_x(out, in, MSG_LEN, key, nonce, CTR);
}
