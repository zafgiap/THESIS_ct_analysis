#include "tweetnacl.h"
#include "TH_tweetnacl_sha512.h"
#include <string.h>
#include <stdint.h>

/* SHA-512 has no key: the secret is the message itself (e.g. the 32-byte secret seed that
   Ed25519 hashes with SHA-512). Its length MSG_LEN is public; there is no other public input. */

uint8_t TH_tweetnacl_sha512_wrapper(const uint8_t *data){

    uint8_t msg[MSG_LEN]  = {0};
    uint8_t out[HASH_LEN] = {0};
    uint8_t ret           = 0;

    // Copy the next secret input bytes from the random/fixed buffer into our current secret message
    memcpy(msg, data, sizeof(msg));

    // SHA-512 of the secret message
    crypto_hash(out, msg, sizeof(msg));
    // Return one byte of the hash as the wrapper result.
    ret ^= out[0];
    return ret;

}

void TH_tweetnacl_sha512_wrapper_tb(const uint8_t *data, uint8_t out[HASH_LEN]){
    uint8_t msg[MSG_LEN] = {0};

    memcpy(msg, data, sizeof(msg));

    crypto_hash(out, msg, MSG_LEN);
}
