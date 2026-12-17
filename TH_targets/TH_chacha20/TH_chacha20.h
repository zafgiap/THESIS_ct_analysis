#include <stdint.h>

uint8_t TH_chacha20_wrapper(const uint8_t *data);
void TH_chacha20_wrapper_tb(const uint8_t *data, uint8_t out[64]);