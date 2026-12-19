#include <stdint.h>

#define KEY_LEN    32  /* secret key, public key and shared secret length in bytes */

uint8_t TH_x25519_wrapper(const uint8_t *data);
void TH_x25519_wrapper_tb(const uint8_t *data, uint8_t shared[KEY_LEN]);
