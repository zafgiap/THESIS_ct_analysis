# Implementation information

- `Algorithm:` X25519 (shared secret computation, Montgomery ladder)
- `Library:` Monocypher
- `Version:` 4.0.3
- `Repository:` https://github.com/LoupVaillant/Monocypher
- `Git commit:` cb85237
- `Source files:` monocypher.c, monocypher.h
- `Function:` crypto_x25519
- `Key size:` 256 bits (private key / scalar)
- `Output size:` 256 bits (raw shared secret)
- `Public input:` peer's 32-byte public key (Bob's public key from RFC 7748 Section 6.1)
- `Local modifications:` None
- `Monocypher documentation (x25519):` https://monocypher.org/manual/x25519
- `Verification:` https://www.rfc-editor.org/rfc/rfc7748.html#section-6.1
