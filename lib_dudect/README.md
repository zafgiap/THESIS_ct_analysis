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
3. **t-value logging to `.csv` (for plotting)**: upstream only prints the current max t. Now every
   t-test also writes how its t value evolves to its own file in `DUDECT_RESULTS_DIR`:
   - `ttest_full.csv` (uncropped test), `ttest_<pct>_crop.csv` (one per percentile-cropped test, e.g.
     `ttest_93.750_crop.csv`), and `ttest_second_order.csv`
   - every file has the header `t,measurements`, and each row holds `|t|` and the number of samples
     that test has used so far
   - **dynamic write step**: a point is written every `DUDECT_FILE_WRITE_STEP` samples at first. After
     `DUDECT_FILE_WRITE_STEP × DUDECT_FILE_WRITE_DENSITY` samples the gap grows with the sample count,
     so the points become log-spaced. This gives high plot resolution at the start of the run while
     keeping the files small
   - a test starts writing only once both classes have `DUDECT_MIN_NUMBER_FILE_WRITES` samples
   - `dudect_init()` deletes the `.csv` files of the previous run, so each run starts from empty files
   - implemented in `ttest_csv_name()`, `t_intermediate_compute()`, the `next_write` field of
     `dudect_ctx_t`, and the write check in `update_statistics()`
4. **Configurable `#define` block**: the `Measurement related #defines` section near the top of
   `dudect.h` collects all the tunable values. Upstream hard-codes some of them:

   | Define | Default | Meaning |
   |---|---|---|
   | `DUDECT_ENOUGH_MEASUREMENTS` | `10000` | measurements per class required before any verdict is given |
   | `DUDECT_NUMBER_PERCENTILES` | `10` | number of percentile-cropped t-tests |
   | `DUDECT_LOG` | `1` | `1` = write the `.csv` files, `0` = disabled (faster runs) |
   | `DUDECT_MIN_NUMBER_FILE_WRITES` | `1000` | samples per class a test needs before its first `.csv` point |
   | `DUDECT_FILE_WRITE_STEP` | `1000` | minimum gap (in samples) between two `.csv` points |
   | `DUDECT_FILE_WRITE_DENSITY` | `100` | sets where the points switch to log-spacing and how dense they are after that (about `2.3 × DENSITY` points per 10× of samples) |
   | `DUDECT_RESULTS_DIR` | `"TH_results"` | output folder. Can be overridden with `-DDUDECT_RESULTS_DIR=...`, and the project Makefile passes the absolute path of `TH_results/` |
5. **Stricter test selection in `max_test()`**: a t-test can now give the max t only if **both**
   classes (fixed and random) have more than `DUDECT_ENOUGH_MEASUREMENTS` samples. If no test qualifies
   yet, `max_test()` returns `NULL` and `report()` prints
   `not enough measurements (N still to go per class)` instead of a verdict. Upstream silently fell
   back to test 0 in that case.
   - *Why:* a t value computed from a class with few samples relies on an unsettled mean and variance.
     It can give a false "not constant time" verdict early in the run, or a false sense of safety.
6. **More informative status line** (*terminal print*): each line now starts by naming the test that gave the max t:
   - `Full ttest had max t, ...`
   - `<pct>% crop ttest (< <cycles> cycles) had max t, ...`: the percentile and the cycle cut-off of that crop
   - `Second order ttest had max t, ...`

   It is followed by the number of measurements of **that** test.
   - *Why:* the verdict is based on the max over all tests, so knowing which one leaks shows whether
     the leakage is in the full distribution, only below a cut-off (outliers removed), or in the
     variance. That points to where the leakage is and whether noise is involved.

     > ⚠️ The measurement count can go down between lines when a different test takes the lead, which is expected
