/*
 * Link-time stub for TweetNaCl.
 *
 * tweetnacl.c (kept byte-identical to the official release) declares
 *     extern void randombytes(u8 *, u64);
 * and the user of the library must provide it. Only the key-pair generation
 * functions (crypto_box_keypair, crypto_sign_keypair) call it; the Salsa20 code
 * tested here never does. But the Makefile compiles the whole tweetnacl.c, so the
 * linker still needs the symbol:
 *   - leakage test: dudect.h already defines a real (strong) randombytes(), which
 *     overrides this weak one;
 *   - testbench and Binsec builds: there is no dudect, so this weak stub satisfies the
 *     linker.
 * It must never run: if it ever does, it stops the program instead of returning
 * non-random bytes.
 */
#include <stdlib.h>

__attribute__((weak)) void randombytes(unsigned char *x, unsigned long long xlen)
{
    (void)x;
    (void)xlen;
    abort();
}
