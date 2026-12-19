# Implementation information

- `Algorithm:` SHA-512 (unkeyed hash; the secret is the message)
- `Library:` TweetNaCl
- `Version:` 20140427
- `Repository:` https://tweetnacl.cr.yp.to/ (files: https://tweetnacl.cr.yp.to/20140427/tweetnacl.c, https://tweetnacl.cr.yp.to/20140427/tweetnacl.h)
- `SHA-256:` tweetnacl.c 02e65bc3013ff2168983365e55906bc783c4c7e0a60d8100f17bb303a17175c4, tweetnacl.h 43f29ad721d9927b747b0100ab4160c119e7bb180c7c98a66e4bf79d31244287
- `Source files:` tweetnacl.c, tweetnacl.h (the whole library is one file; only the SHA-512 code is reached from the wrapper)
- `Function:` crypto_hash (= crypto_hash_sha512_tweet)
- `Secret input:` 32-byte message (the size of an Ed25519 secret seed, which Ed25519 hashes with SHA-512). Its length is public: the code branches on the length (one or two padding blocks), not on the message bytes.
- `Output size:` 512 bits
- `Public input:` none besides the message length
- `License:` public domain
- `Local modifications:` None. `TH_tweetnacl_sha512_stubs.c` adds a weak `randombytes()` that is never called: tweetnacl.c declares it as an external function (used only by the key-pair generation functions), so the testbench and Binsec builds would otherwise fail to link. In the leakage test, dudect's own `randombytes()` overrides it.
- `Note:` tweetnacl.h declares an HMAC (`crypto_auth_hmacsha512256`), but tweetnacl.c does not implement it, so only plain SHA-512 is available.
- `Verification:` SHA-512 of the message 00 01 .. 1f = 3d94eea4...8473b649, computed with Python hashlib and with `openssl dgst -sha512` (two independent implementations)
