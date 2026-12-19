#include <stdint.h>

#define KEY_LEN   32  /* secret key length in bytes */
#define NONCE_LEN 24  /* public extended nonce length in bytes */
#define MSG_LEN   64  /* public plaintext / ciphertext length in bytes (one ChaCha20 block) */
#define CTR       1   /* public initial block counter */

uint8_t TH_xchacha20_wrapper(const uint8_t *data);
void TH_xchacha20_wrapper_tb(const uint8_t *data, uint8_t out[MSG_LEN]);
