#include "monocypher.h"
#include "TH_blake2b_keyed.h"
#include <string.h>
#include <stdint.h>

/* Public input: the message 0x00, 0x01, ..., 0x3f, as used in the official BLAKE2 known-answer tests
   (blake2b-kat.txt, keyed, 64-byte input). */
#define PUBLIC_MSG { \
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, \
    0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, \
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, \
    0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, \
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, \
    0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, \
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, \
    0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f \
}

uint8_t TH_blake2b_keyed_wrapper(const uint8_t *data){

    const uint8_t msg[MSG_LEN] = PUBLIC_MSG;
    uint8_t hash[HASH_LEN] = {0};
    uint8_t key[KEY_LEN]   = {0};
    uint8_t ret            = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current secret key
    memcpy(key, data, sizeof(key));

    crypto_blake2b_keyed(hash, sizeof(hash), key, sizeof(key), msg, sizeof(msg));
    // Return one byte of the hash as the wrapper result.
    ret ^= hash[0];
    return ret;

}

void TH_blake2b_keyed_wrapper_tb(const uint8_t *data, uint8_t hash[HASH_LEN]){
    const uint8_t msg[MSG_LEN] = PUBLIC_MSG;
    uint8_t key[KEY_LEN] = {0};

    memcpy(key, data, sizeof(key));

    crypto_blake2b_keyed(hash, HASH_LEN, key, sizeof(key), msg, sizeof(msg));
}
