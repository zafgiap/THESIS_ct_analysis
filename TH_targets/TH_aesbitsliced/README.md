# Implementation information

- `Algorithm:` AES-128 in CTR mode, bitsliced constant-time implementation (Käsper–Schwabe), portable C port (128-bit values emulated with two `uint64_t`)
- `Library:` libsodium `crypto_stream_aes128ctr` ("portable" implementation), as shipped with the dudect examples
- `Repository:` https://github.com/oreparaz/dudect (`examples/aesbitsliced/`), local copy in `lib_dudect/examples/aesbitsliced/`
- `Source files:` all `.c` / `.h` files of `lib_dudect/examples/aesbitsliced/` except the upstream harness `dut_aesbitsliced.c`
- `Function:` crypto_stream_aes128ctr (key schedule `beforenm` + keystream generation `afternm`)
- `Key size:` 128 bits
- `Output size:` 16 bytes of keystream (one AES block, as in the upstream dudect example; internally 8 blocks are computed in parallel)
- `Public input:` nonce (initial counter block) 00112233445566778899aabbccddeeff
- `Local modifications:` None
- `Difference from the upstream dudect example:` upstream varies the **nonce** with a fixed key `{0x01, 0, ..., 0}` (fixed-vs-random input). Here the **key** is the dudect secret and the nonce is a fixed public input, like in every other `TH_` target. The variable initialisation and the call are in the wrapper `TH_aesbitsliced.c`, not in `do_one_computation()`.
- `Verification:` https://csrc.nist.gov/pubs/fips/197/final (FIPS-197, Appendix C.1): the first CTR keystream block is AES_k(nonce), so with the nonce above it equals the FIPS-197 ciphertext 69c4e0d86a7b0430d8cdb78070b4c55a
