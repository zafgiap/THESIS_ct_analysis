#include <stdint.h>

#define KEY_LEN   16  /* AES-128 secret key length in bytes */
#define NONCE_LEN 16  /* public nonce = initial 16-byte counter block */
#define OUT_LEN   16  /* keystream length in bytes (one AES block, as in the upstream dudect example) */

uint8_t TH_aesbitsliced_wrapper(const uint8_t *data);
void TH_aesbitsliced_wrapper_tb(const uint8_t *data, uint8_t out[OUT_LEN]);
