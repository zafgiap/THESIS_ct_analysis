# THESIS_ct_analysis

A small framework to quickly and easily detect whether a C implementation is **not constant time**. It is built on the
[dudect](https://github.com/oreparaz/dudect) library. You drop your code into one folder, write a short
test harness, run `make`, and get a leakage verdict plus `.csv` files that can be plotted into meaningful diagrams.

---

## Table of contents

1. [What this project is about](#what-this-project-is-about)
2. [Dependencies](#dependencies)
3. [Project layout](#project-layout)
4. [Quick start](#quick-start)
5. [How to test your own code](#how-to-test-your-own-code)
6. [Makefile reference](#makefile-reference)
7. [Reading the output](#reading-the-output)
8. [Plotting the results](#plotting-the-results)
9. [Configuring the library](#configuring-the-library)
10. [Supported platforms & cross-compiling](#supported-platforms--cross-compiling)
11. [Further reading](#further-reading)

---

## What this project is about

dudect measures the execution time of the code under test for two classes of input:

- **fixed class**: the same input every time (e.g. all `0x00`)
- **random class**: a fresh random input every time

It then runs **Welch's t-test** on the two timing distributions and tries to **reject the null
hypothesis** that both classes have the same timing. If the null hypothesis is rejected, the code is
**not constant time**.

> ⚠️ dudect can only prove that code **leaks**. It can never prove that code is constant time. A
> "maybe constant time" result just means no leakage was found *yet* with the measurements taken so far.

Several t-tests run in parallel on the same measurements:

| Test | Output file (*in /TH_results*) | Purpose |
|---|---|---|
| Full (uncropped) first-order test | `ttest_full[_<crypto>].csv` | t-test on all raw measurements |
| Percentile-cropped tests (10 by default) | `ttest_<pct>_crop[_<crypto>].csv` | Same test, but measurements above a percentile are dropped. This removes noise such as interrupts and cache misses |
| Second-order test | `ttest_second_order[_<crypto>].csv` | Detects leakage in the *variance* rather than the mean |

Pass `CRYPTO_NAME` to the Make command to suffix the generated CSV files, for example:

```bash
make -B x86-TH_simple_test CRYPTO_NAME=chacha20
```

`-B` forces Make to rebuild the binary so the supplied `CRYPTO_NAME` is compiled in, even if the
target already exists. If `CRYPTO_NAME` is omitted, the t-test files have no crypto suffix (for
example, `ttest_full.csv`). The RTLF input file is named `RTLF_input_<crypto_code_name>.csv` when
`CRYPTO_NAME` is set, and `RTLF_input.csv` when it is unset. See the [Makefile reference](#makefile-reference)
for details.

### Modifications to dudect

The vendored library in `lib_dudect/` has been modified (see [lib_dudect/README.md](lib_dudect/README.md)):

- **t-value logging**: every t-test writes its `t` values to its own `.csv` file in `TH_results/`.
  Points are written with a dynamic step: dense at the start of the run, then log-spaced. This gives
  high plot resolution at the start while keeping the files small, at the cost of a little extra work.
- **Portable cycle counter**: works on x86, ARM64 (Apple Silicon) and RISC-V (see
  [Supported platforms](#supported-platforms--cross-compiling)).
- Explanatory comments prefixed with `Z:`.

---

## Dependencies

| What | Needed for |
|---|---|
| A C compiler (`cc` / `gcc` / `clang`) and `make` | building the tests |
| Python 3 + `matplotlib` | plotting only (`requirements.txt`) |

You don't need to install the Python packages yourself. `./plot.sh` creates a virtual environment
called `.TH_venv` the first time it runs and installs `requirements.txt` into it.

---

## Project layout

```
THESIS_dudect_test/
├── Makefile               # builds everything (see "Makefile reference")
├── plot.sh                # one-command plotting (creates .TH_venv if needed)
├── plot_ttests.py         # the plotting script used by plot.sh
├── requirements.txt       # Python dependencies (matplotlib)
│
├── lib_dudect/            # vendored + modified dudect library
│   ├── dudect.h           #   the library (single header)
│   └── examples/          #   upstream examples (known leaky / known good)
│
├── TH_targets/            # the CODE UNDER TEST, one folder per implementation
│   └── TH_<name>/
│       ├── *.c, *.h               #   your implementation
│       ├── TH_<name>_tb.c         #   (optional) functional testbench
│       └── TH_<name>_binsec.c     #   (optional) Binsec harness, built for RISC-V
│
├── TH_leakage_tests/      # the dudect HARNESSES, one folder per target
│   └── TH_<name>_test/
│       └── *.c            #   dudect test program (exactly one main())
│
├── TH_results/            # .csv t-values written by the last run (generated)
├── TH_plot/               # .png plots written by plot.sh (generated)
└── build/                 # all compiled binaries (generated, removed by make clean)
```

> **Naming convention matters.** The Makefile pairs folders **by name**:
> `TH_leakage_tests/TH_<name>_test/` is linked with every `.c` file in `TH_targets/TH_<name>/`.
> If the names don't match, the test won't link.

---

## Quick start

The repo ships with a deliberately leaky example (`TH_simple`). It returns instantly for input `0x00`
and sleeps for random inputs.

```bash
make -B x86-tests CRYPTO_NAME=<NAME>    
# build every TH_leakage_tests/TH_<name>_test/ for x86-64 architecture
```

The produced **TH_simple_test** executable is stored in `build/x86/TH_simple_test`.

Execute it from the root project folder with `./build/x86/TH_simple_test`.

---

## How to test your own code

Below, replace `<name>` with a short name for your implementation, e.g. `chacha20`. The resulting folders
are `TH_targets/TH_chacha20/` and `TH_leakage_tests/TH_chacha20_test/`.

### Step 1: Add the code under test

Create `TH_targets/TH_<name>/` and put your implementation in it, with all the `.c` / `.h` files it
needs. Every `.c` file in this folder will be compiled and linked into the leakage test, and the folder
is added to the include path.

For a simple target, a useful convention is to put the cryptographic call and its input setup in the corresponding `TH_targets/TH_<name>/TH_<name>.c` file (see [TH_targets/TH_chacha20/TH_chacha20.c](TH_targets/TH_chacha20/TH_chacha20.c)). Then the dudect harness calls this **wrapper** function (see step 3 below).

### Step 2 *(optional)*: Add a functional testbench

If you plan to change your code step by step (e.g. to make it constant time), you need a quick way to
check that it still **works correctly**. Add `TH_targets/TH_<name>/TH_<name>_tb.c` with its own
`main()`. See [TH_targets/TH_simple/TH_simple_tb.c](TH_targets/TH_simple/TH_simple_tb.c) for a
minimal PASS/FAIL template.

(*You may need to adapt your tb according to your implementation - See [TH_targets/TH_chacha20/TH_chacha20_tb.c](TH_targets/TH_chacha20/TH_chacha20_tb.c)*)

- Build it with `make tb` (all testbenches) or `make TH_<name>_tb` (only this one).
- It is **not** built by plain `make`.
- The `_tb.c` file is automatically excluded from the leakage test, so the two `main()` functions
  never clash.

### Step 3: Write the dudect harness

Create `TH_leakage_tests/TH_<name>_test/` and copy
[TH_leakage_tests/TH_simple_test/TH_simple_test.c](TH_leakage_tests/TH_simple_test/TH_simple_test.c)
into it (e.g. as `TH_<name>_test.c`). Then adapt it:

| What to edit | What it does |
|---|---|
| `#include "TH_<name>.h"` | include your implementation's header |
| `do_one_computation()` | call **your** wrapper function here. This is the code being timed |
| `prepare_inputs()` | usually **leave it as is**. It already builds the two classes (fixed = all `0x00`, random = random bytes). Change it only if your fixed class must be some specific corner case |
| `SECRET_LEN_BYTES` | size of the **secret** input your function takes, in bytes (the `chunk_size` of each measurement) |
| `MEASUREMENTS_PER_CHUNK` | how many measurements are taken on each call of `dudect_main()`, i.e. between two printed status lines |

Keep `#define DUDECT_IMPLEMENTATION` before `#include "dudect.h"`, in this file only.

### Step 4 *(optional)*: Add a Binsec harness

Add `TH_targets/TH_<name>/TH_<name>_binsec.c` with its own `main()` and Binsec inputs. It is
compiled and linked with the other implementation files in `TH_targets/TH_<name>/` using the
configured RISC-V toolchain and CVA6 startup/linker files. Build all Binsec harnesses with
`make binsec`, or only yours with `make TH_<name>_binsec`; the ELF is written to
`build/binsec/TH_<name>_binsec.elf`.

### Step 5: Compile

```bash
make x86-tests                  # build every leakage test for x86-64
make x86-TH_<name>_test         # build only yours for x86-64
make tests                      # build every leakage test for RISC-V
make TH_<name>_test             # build only yours for RISC-V
make binsec                     # build every Binsec harness for RISC-V
make TH_<name>_binsec           # build only your Binsec harness for RISC-V
make tb				   	        # build every TH_targets/TH_<name>_tb/ for x86-64
make TH_<name>_tb      	        # build a single tb code for x86-64
```

New folders are picked up automatically. You never need to edit the Makefile.

### Step 6: Run

```bash
build/x86/TH_<name>_test
```

The x86-64 executable runs natively. RISC-V builds are bare-metal ELFs and need a RISC-V (CVA6) platform to execute.

### Step 7: Plot

```bash
./plot.sh <plot_name>
```

See [Plotting the results](#plotting-the-results).

---

## Makefile reference

Run every command from the project root.

| Command | What it builds | Output location |
|---|---|---|
| `make` or `make all` | x86-64 upstream examples **+** all RISC-V leakage-test ELFs | `build/examples/`, `build/riscv/` |
| `make examples` | the 6 upstream dudect examples (sanity checks) | `build/examples/dudect_simple_O0`, `dudect_simple_O2`, `dudect_aes32`, `dudect_aesbitsliced`, `dudect_donna`, `dudect_donnabad` |
| `make tests` | one RISC-V ELF for every `TH_leakage_tests/TH_<name>_test/` | `build/riscv/TH_<name>_test.elf` |
| `make TH_<name>_test` | only that RISC-V leakage test | `build/riscv/TH_<name>_test.elf` |
| `make binsec` | one RISC-V ELF for every `TH_targets/TH_<name>/TH_<name>_binsec.c` | `build/binsec/TH_<name>_binsec.elf` |
| `make TH_<name>_binsec` | only that RISC-V Binsec harness | `build/binsec/TH_<name>_binsec.elf` |
| `make x86-tests` | one x86-64 executable for every leakage test | `build/x86/TH_<name>_test` |
| `make x86-TH_<name>_test` | only that x86-64 leakage test | `build/x86/TH_<name>_test` |
| `make tb` | every `TH_targets/TH_<name>/TH_<name>_tb.c` | `build/TH_testbenches/TH_<name>_tb` |
| `make TH_<name>_tb` | only that testbench | `build/TH_testbenches/TH_<name>_tb` |
| `make clean` | deletes the whole `build/` folder | none |

> ⚠️ **Important!**
> If you want the generated log files (*in /TH_results*) to have a suffix dedicated to
> the cryptographic code they are about (for clarity), use `CRYPTO_NAME` with the **make** command:

```bash
<make command> CRYPTO_NAME=<CRYPTO_NAME>
```

Use `-B` when changing the name if the target binary already exists, so Make recompiles it with
the new suffix.

**Options** (can be combined with any target):

| Option | Effect | Example |
|---|---|---|
| `OPT=...` | optimisation level (default `-O2`). **This can change whether code leaks!** | `make tests OPT=-O0` |
| `CC=...` | x86-64 compiler for upstream examples, testbenches, and x86 leakage tests (default: `gcc`) | `make examples tb CC=gcc` |
| `RISCV_CC=...` | RISC-V compiler for leakage tests (default: `$(HOME)/RV64/toolchain/bin/riscv-none-elf-gcc`) | `make tests RISCV_CC=/path/to/riscv-none-elf-gcc` |
| `RISCV=...` | RISC-V toolchain directory | `make tests RISCV=/path/to/toolchain` |
| `CVA6=...` | CVA6 source directory containing `verif/` and `config/` (default: `$(HOME)/RV64/CVA6_project/cva6`) | `make tests CVA6=/path/to/cva6` |
| `ARCH=...`, `ABI=...` | RISC-V ISA and ABI (defaults: `rv64gc`, `lp64d`) | `make tests ARCH=rv64imac ABI=lp64` |

> 💡 `make` only rebuilds when a source file changes, **not** when you change `OPT` or `CC`. Run
> `make clean` first when you switch options.

**Known-good / known-leaky examples.** `make examples` is useful for checking that the measurement
setup works on a new machine. `dudect_donnabad` and `dudect_simple_O0` should be reported as leaky,
and `dudect_donna` should not.

---

## Reading the output

While it runs, the test prints one status line per batch of `MEASUREMENTS_PER_CHUNK` measurements,
for example:

```
meas:    0.01 M, not enough measurements (4210 still to go per class), or
87.500% crop ttest (< 1532 cycles) had max t, meas:    1.23 M, max t: +12.34, max tau: 1.11e-02, (5/tau)^2: 2.03e+05. Probably not constant time.
```

- **which test had max t**: the full test, one of the crop tests (with its percentile and cycle
  cut-off), or the second-order test, followed by the number of measurements *that* test has used.
  This number can go down between lines when a different test takes the lead.
- **max t**: the largest |t| over all the t-tests. This is the number that decides the verdict.
- **(5/tau)²**: a rough estimate of how many measurements are needed to detect the leakage.

| max \|t\| | Verdict | Program |
|---|---|---|
| > 500 | `Definitely not constant time.` | stops |
| > 10 | `Probably not constant time.` | stops |
| < 10 | `For the moment, maybe constant time.` | keeps measuring |
| (fewer than 10 000 measurements per class) | `not enough measurements` | keeps measuring |

> ⚠️ **A constant-time implementation never stops by itself.** The program keeps measuring until it
> finds leakage. Choose a time budget and stop it with `Ctrl+C`, or wrap it with `timeout`:
>
> ```bash
> timeout 1200 ./build/x86/TH_<name>_test     # Linux: stop after 20 min
> ```
>
> The `.csv` files are written while the test runs, so you can still plot a run you stopped by hand.

---

## Plotting the results

```bash
./plot.sh                  # asks for a plot name
./plot.sh my_plot          # -> TH_plot/my_plot.png, with title "my_plot"
./plot.sh my_plot --logy   # logarithmic y-axis (useful when one test explodes)
./plot.sh my_plot --logx   # logarithmic x-axis (spreads out the dense early points)
```

The plot shows |t| against the number of measurements for every `.csv` in `TH_results/`, with
reference lines at |t| = 4.5 and |t| = 10.

> ⚠️ **Each run deletes the `.csv` files of the previous run.** Plot a run **before** you start the
> next test, or copy `TH_results/` somewhere else.
>
> A plot with the same name as an existing one is **overwritten** (you'll see a note when this happens).

`TH_results/*.csv` and `*.png` are ignored by git. Commit them only if you really want to.

---

## Configuring the library

The tunable parameters are in the **`Measurement related #defines`** section near the top of
[lib_dudect/dudect.h](lib_dudect/dudect.h). After changing them, run `make clean && make`.

| Define | Default | Meaning |
|---|---|---|
| `DUDECT_ENOUGH_MEASUREMENTS` | `10000` | measurements per class required before any verdict is given |
| `DUDECT_NUMBER_PERCENTILES` | `10` | number of percentile-cropped t-tests |
| `DUDECT_LOG` | `1` | `1` = write the `.csv` files, `0` = disabled (faster runs, nothing to plot) |
| `DUDECT_MIN_NUMBER_FILE_WRITES` | `1000` | samples per class a test needs before its first `.csv` point |
| `DUDECT_FILE_WRITE_STEP` | `1000` | minimum gap (in samples) between two `.csv` points. Lower = more resolution at the start of the run (e.g. `100` for code that leaks very fast) |
| `DUDECT_FILE_WRITE_DENSITY` | `100` | after `STEP × DENSITY` samples the points become log-spaced, about `2.3 × DENSITY` points per 10× of samples. Higher = more points |
| `DUDECT_RESULTS_DIR` | `TH_results` | output folder. The Makefile overrides it with the absolute path of `TH_results/` |

The verdict thresholds (`t_threshold_bananas = 500`, `t_threshold_moderate = 10`) are defined further
down in the same file.

---

## Supported platforms & cross-compiling

Execution time is measured with the CPU's own counter, chosen automatically at compile time:

| Architecture | Counter | Note |
|---|---|---|
| x86 / x86-64 | `rdtsc` (with `mfence`) | true cycle counter (upstream behaviour) |
| ARM64 (e.g. Apple Silicon) | `cntvct_el0` (with `isb`) | 24 MHz timer on M-series, **not** a true cycle counter, so it has coarser resolution |
| RISC-V (e.g. CVA6) | `rdcycle` (`rdcycleh` on RV32) | true cycle counter |

`make tests`, `make TH_<name>_test`, `make binsec`, and `make TH_<name>_binsec` use the configured
RISC-V toolchain and CVA6 bare-metal startup/linker files. `make x86-tests` and
`make x86-TH_<name>_test` build native x86-64 executables. Upstream examples and testbenches also
use the x86-64 `CC`.

> For the best results run on an idle machine, close other heavy programs, and keep the laptop
> plugged in. Background noise makes leakage harder to detect or encourages a false positive result.

---

## Further reading

- dudect upstream repository: <https://github.com/oreparaz/dudect>
- Paper: O. Reparaz, J. Balasch, I. Verbauwhede, *"Dude, is my code constant time?"*, DATE 2017.
  <https://eprint.iacr.org/2016/1123.pdf>
- Local changes to the library: [lib_dudect/README.md](lib_dudect/README.md)
