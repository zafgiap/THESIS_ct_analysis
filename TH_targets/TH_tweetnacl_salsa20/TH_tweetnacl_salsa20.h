#include <stdint.h>

#define KEY_LEN   32  /* secret key length in bytes */
#define NONCE_LEN 8   /* public nonce length in bytes */
#define OUT_LEN   64  /* keystream length in bytes (one Salsa20 block) */

uint8_t TH_tweetnacl_salsa20_wrapper(const uint8_t *data);
void TH_tweetnacl_salsa20_wrapper_tb(const uint8_t *data, uint8_t out[OUT_LEN]);
