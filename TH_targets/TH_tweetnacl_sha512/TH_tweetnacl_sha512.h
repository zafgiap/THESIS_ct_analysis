#include <stdint.h>

#define MSG_LEN  32  /* secret message length in bytes (public), e.g. an Ed25519 secret seed */
#define HASH_LEN 64  /* SHA-512 output length in bytes */

uint8_t TH_tweetnacl_sha512_wrapper(const uint8_t *data);
void TH_tweetnacl_sha512_wrapper_tb(const uint8_t *data, uint8_t out[HASH_LEN]);
