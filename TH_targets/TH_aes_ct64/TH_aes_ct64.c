#include "bearssl_block.h"
#include "TH_aes_ct64.h"
#include <string.h>
#include <stdint.h>

/* Public input: the plaintext block from FIPS-197 Appendix C.1 (00112233445566778899aabbccddeeff).
   CBC encryption of a single block with an all-zero IV is exactly one AES block encryption,
   so the FIPS-197 test vector applies directly. */
#define PUBLIC_PT { \
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, \
    0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff \
}

uint8_t TH_aes_ct64_wrapper(const uint8_t *data){

    br_aes_ct64_cbcenc_keys ctx;
    uint8_t buf[BLOCK_LEN] = PUBLIC_PT;   /* plaintext in, ciphertext out (BearSSL encrypts in place) */
    uint8_t iv[BLOCK_LEN]  = {0};         /* public IV, overwritten by BearSSL with the last ciphertext block */
    uint8_t key[KEY_LEN]   = {0};
    uint8_t ret            = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current secret key
    memcpy(key, data, sizeof(key));

    // Key schedule (depends on the secret key) + encryption of one block
    br_aes_ct64_cbcenc_init(&ctx, key, sizeof(key));
    br_aes_ct64_cbcenc_run(&ctx, iv, buf, sizeof(buf));
    // Return one byte of the ciphertext as the wrapper result.
    ret ^= buf[0];
    return ret;

}

void TH_aes_ct64_wrapper_tb(const uint8_t *data, uint8_t out[BLOCK_LEN]){
    br_aes_ct64_cbcenc_keys ctx;
    uint8_t buf[BLOCK_LEN] = PUBLIC_PT;
    uint8_t iv[BLOCK_LEN]  = {0};
    uint8_t key[KEY_LEN]   = {0};

    memcpy(key, data, sizeof(key));

    br_aes_ct64_cbcenc_init(&ctx, key, sizeof(key));
    br_aes_ct64_cbcenc_run(&ctx, iv, buf, sizeof(buf));
    memcpy(out, buf, BLOCK_LEN);
}
