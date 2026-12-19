# Implementation information

- `Algorithm:` Salsa20/20 stream cipher (keystream generation)
- `Library:` TweetNaCl
- `Version:` 20140427
- `Repository:` https://tweetnacl.cr.yp.to/ (files: https://tweetnacl.cr.yp.to/20140427/tweetnacl.c, https://tweetnacl.cr.yp.to/20140427/tweetnacl.h)
- `SHA-256:` tweetnacl.c 02e65bc3013ff2168983365e55906bc783c4c7e0a60d8100f17bb303a17175c4, tweetnacl.h 43f29ad721d9927b747b0100ab4160c119e7bb180c7c98a66e4bf79d31244287
- `Source files:` tweetnacl.c, tweetnacl.h (the whole library is one file; only the Salsa20 code is reached from the wrapper)
- `Function:` crypto_stream_salsa20 (= crypto_stream_salsa20_tweet)
- `Key size:` 256 bits
- `Nonce size:` 64 bits (block counter starts at 0)
- `Output size:` 64 bytes of keystream (one Salsa20 block)
- `Public input:` all-zero 8-byte nonce
- `License:` public domain
- `Local modifications:` None. `TH_tweetnacl_salsa20_stubs.c` adds a weak `randombytes()` that is never called: tweetnacl.c declares it as an external function (used only by the key-pair generation functions), so the testbench and Binsec builds would otherwise fail to link. In the leakage test, dudect's own `randombytes()` overrides it.
- `Verification:` Salsa20/20 test vector in the eSTREAM "verified test vectors" format, 256-bit key, Set 1, vector# 0 (key = 80 00 .. 00, IV = 0, stream[0..63] = E3BE8FDD...7EF1A117). Found in https://github.com/alexwebr/salsa20/blob/master/test_vectors.256 (a third-party copy of the 256-bit-key vectors; the file itself does not name its origin). Also cross-checked with an independent Python Salsa20 implementation.
