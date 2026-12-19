#include <stdint.h>

#define MSG_LEN 34  /* public message length in bytes */
#define MAC_LEN 16  /* Poly1305 tag length in bytes */

uint8_t TH_poly1305_wrapper(const uint8_t *data);
void TH_poly1305_wrapper_tb(const uint8_t *data, uint8_t mac[MAC_LEN]);
