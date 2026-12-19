#include "crypto_stream_aes128ctr.h"
#include "TH_aesbitsliced.h"
#include <string.h>
#include <stdint.h>

/* Public input: the nonce (initial counter block). Set to the FIPS-197 Appendix C.1 plaintext
   (00112233445566778899aabbccddeeff): the first CTR keystream block is AES_k(nonce),
   so a 16-byte keystream equals the FIPS-197 ciphertext. */
#define PUBLIC_NONCE { \
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, \
    0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff \
}

uint8_t TH_aesbitsliced_wrapper(const uint8_t *data){

    const uint8_t nonce[NONCE_LEN] = PUBLIC_NONCE;
    uint8_t out[OUT_LEN] = {0};
    uint8_t key[KEY_LEN] = {0};
    uint8_t ret          = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current secret key
    memcpy(key, data, sizeof(key));

    // Key schedule (beforenm) + bitsliced AES-128-CTR keystream generation (afternm)
    crypto_stream_aes128ctr(out, sizeof(out), nonce, key);
    // Return one byte of the keystream as the wrapper result.
    ret ^= out[0];
    return ret;

}

void TH_aesbitsliced_wrapper_tb(const uint8_t *data, uint8_t out[OUT_LEN]){
    const uint8_t nonce[NONCE_LEN] = PUBLIC_NONCE;
    uint8_t key[KEY_LEN] = {0};

    memcpy(key, data, sizeof(key));

    crypto_stream_aes128ctr(out, OUT_LEN, nonce, key);
}
