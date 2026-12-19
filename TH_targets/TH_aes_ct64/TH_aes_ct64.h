#include <stdint.h>

#define KEY_LEN   16  /* AES-128 secret key length in bytes */
#define BLOCK_LEN 16  /* AES block length in bytes (plaintext, IV, ciphertext) */

uint8_t TH_aes_ct64_wrapper(const uint8_t *data);
void TH_aes_ct64_wrapper_tb(const uint8_t *data, uint8_t out[BLOCK_LEN]);
