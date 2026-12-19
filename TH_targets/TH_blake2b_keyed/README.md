# Implementation information

- `Algorithm:` BLAKE2b (keyed mode)
- `Library:` Monocypher
- `Version:` 4.0.3
- `Repository:` https://github.com/LoupVaillant/Monocypher
- `Git commit:` cb85237
- `Source files:` monocypher.c, monocypher.h
- `Function:` crypto_blake2b_keyed
- `Key size:` 512 bits (64 bytes, the BLAKE2b maximum)
- `Hash size:` 512 bits (64 bytes, the BLAKE2b maximum)
- `Public input:` 64-byte message 0x00, 0x01, ..., 0x3f
- `Local modifications:` None
- `Monocypher documentation (blake2b):` https://monocypher.org/manual/blake2b
- `Verification:` https://github.com/BLAKE2/BLAKE2/blob/master/testvectors/blake2b-kat.txt (keyed, 64-byte input); also https://www.rfc-editor.org/rfc/rfc7693.html
