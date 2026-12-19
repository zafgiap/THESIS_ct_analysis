# Implementation information

- `Algorithm:` X25519 / Curve25519 scalar multiplication (Montgomery ladder, 32x32->64-bit multiplies, int64 limbs)
- `Library:` curve25519-donna (portable 32-bit version), Adam Langley, Google, 2008, as shipped with the dudect examples
- `Repository:` https://github.com/oreparaz/dudect (`examples/donna/`), local copy in `lib_dudect/examples/donna/`; original project https://github.com/agl/curve25519-donna
- `Source files:` curve25519-donna.c, donna.h (unmodified; the upstream harness `dut_donna.c` is not copied)
- `Function:` curve25519_donna
- `Key size:` 256 bits (secret scalar, clamped internally as in RFC 7748)
- `Output size:` 256 bits (shared secret)
- `Public input:` peer's 32-byte public key (Bob's public key from RFC 7748 Section 6.1), the same public input as `TH_x25519`
- `Local modifications:` None
- `Difference from the upstream dudect example:` upstream multiplies the secret scalar by the base point 9 (public-key generation). Here the public point is Bob's public key, so this target gets exactly the same inputs as `TH_x25519` (Monocypher's crypto_x25519). The donna ladder is generic, so the code path is the same for both points. The variable initialisation and the call are in the wrapper `TH_donna.c`, not in `do_one_computation()`.
- `Verification:` https://www.rfc-editor.org/rfc/rfc7748.html#section-6.1 (Alice's private key + Bob's public key -> shared secret 4a5d9d5b...1e161742)
