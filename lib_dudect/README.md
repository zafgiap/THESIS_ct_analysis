# lib_dudect (vendored)

Single-header copy of **dudect** by Oscar Reparaz.

- Upstream: https://github.com/oreparaz/dudect
- Paper: O. Reparaz, J. Balasch, I. Verbauwhede, *"Dude, is my code constant time?"*, DATE 2017 — https://eprint.iacr.org/2016/1123.pdf
- License: MIT (see `LICENSE`)
- Vendored on: 2026-11-17 (from the `master` branch zip; fill in the commit hash if known)

## Contents

- `dudect.h` — the library (single header; define `DUDECT_IMPLEMENTATION` in exactly one `.c` file before including it)
- `examples/` — upstream example harnesses, kept as known-good / known-leaky sanity checks (e.g. `donna` vs `donnabad`)

Removed from upstream: `.github/`, `.travis.yml`, `.gitignore`, `Makefile`, `test.py`, `README.md`.

## Local modifications

1. **Comments** prefixed with `Z:` — explanatory notes only, no behavioural change.
2. **Portable `cpucycles()`** — upstream is x86-only (`mfence` + `rdtsc`). Added:
   - AArch64 (Apple Silicon): `isb` + `mrs cntvct_el0` (24 MHz timer on M-series, not a true cycle counter)
   - RISC-V (CVA6): `rdcycle` (with `rdcycleh` handling on RV32)
   - x86 intrinsic headers are now included only on x86.
