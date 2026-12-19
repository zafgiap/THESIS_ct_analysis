# Implementation information

- `Algorithm:` AES-128, constant-time bitsliced implementation "aes_ct64" (64-bit)
- `Library:` BearSSL
- `Version:` master (after v0.6)
- `Repository:` https://www.bearssl.org/git/BearSSL (official, `git clone https://www.bearssl.org/git/BearSSL`)
- `Git commit:` 7bea48e (2026-04-06)
- `Source files:` aes_ct64.c, aes_ct64_enc.c, aes_ct64_cbcenc.c (from `src/symcipher/`); dec32le.c, enc32le.c (from `src/codec/`); inner.h, config.h (from `src/`); bearssl.h and bearssl_*.h (from `inc/`)
- `Function:` br_aes_ct64_cbcenc_init + br_aes_ct64_cbcenc_run (key schedule + CBC encryption of one 16-byte block, IV = 0, which equals one raw AES block encryption)
- `Key size:` 128 bits
- `Block size:` 128 bits
- `Public input:` plaintext block 00112233445566778899aabbccddeeff, all-zero IV
- `License:` MIT (header of every BearSSL file)
- `Local modifications:` None
- `BearSSL documentation (constant-time crypto):` https://www.bearssl.org/constanttime.html
- `Verification:` https://csrc.nist.gov/pubs/fips/197/final (FIPS-197, Appendix C.1)
