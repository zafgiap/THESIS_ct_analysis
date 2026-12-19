# Implementation information

- `Algorithm:` XChaCha20 (HChaCha20 subkey derivation + ChaCha20 with a 64-bit nonce and 64-bit counter)
- `Library:` Monocypher
- `Version:` 4.0.3
- `Repository:` https://github.com/LoupVaillant/Monocypher
- `Git commit:` cb85237
- `Source files:` monocypher.c, monocypher.h
- `Function:` crypto_chacha20_x
- `Key size:` 256 bits
- `Nonce size:` 192 bits
- `Public input:` 64-byte plaintext (first 64 bytes of the draft's "dhole" text), 24-byte nonce 404142...5658, block counter 1
- `Local modifications:` None
- `Monocypher documentation (chacha20):` https://monocypher.org/manual/chacha20
- `Verification:` https://datatracker.ietf.org/doc/html/draft-irtf-cfrg-xchacha-03 (Appendix A.3.2.2, XChaCha20 with block counter = 1, first 64 bytes of the ciphertext)
