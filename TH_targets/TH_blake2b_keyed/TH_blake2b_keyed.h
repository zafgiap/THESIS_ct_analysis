#include <stdint.h>

#define KEY_LEN  64  /* secret key length in bytes (BLAKE2b maximum) */
#define MSG_LEN  64  /* public message length in bytes */
#define HASH_LEN 64  /* output hash length in bytes (BLAKE2b maximum) */

uint8_t TH_blake2b_keyed_wrapper(const uint8_t *data);
void TH_blake2b_keyed_wrapper_tb(const uint8_t *data, uint8_t hash[HASH_LEN]);
