/*
 dudect: dude, is my code constant time?
 https://github.com/oreparaz/dudect
 oscar.reparaz@esat.kuleuven.be

 Based on the following paper:

     Oscar Reparaz, Josep Balasch and Ingrid Verbauwhede
     dude, is my code constant time?
     DATE 2017
     https://eprint.iacr.org/2016/1123.pdf

 This file measures the execution time of a given function many times with
 different inputs and performs a Welch's t-test to determine if the function
 runs in constant time or not. This is essentially leakage detection, and
 not a timing attack.

 Notes:

   - the execution time distribution tends to be skewed towards large
     timings, leading to a fat right tail. Most executions take little time,
     some of them take a lot. We try to speed up the test process by
     throwing away those measurements with large cycle count. (For example,
     those measurements could correspond to the execution being interrupted
     by the OS.) Setting a threshold value for this is not obvious; we just
     keep the x% percent fastest timings, and repeat for several values of x.

   - the previous observation is highly heuristic. We also keep the uncropped
     measurement time and do a t-test on that.

   - we also test for unequal variances (second order test), but this is
     probably redundant since we're doing as well a t-test on cropped
     measurements (non-linear transform)

   - as long as any of the different test fails, the code will be deemed
     variable time.

 LICENSE:

    This is free and unencumbered software released into the public domain.
    Anyone is free to copy, modify, publish, use, compile, sell, or
    distribute this software, either in source code form or as a compiled
    binary, for any purpose, commercial or non-commercial, and by any
    means.
    In jurisdictions that recognize copyright laws, the author or authors
    of this software dedicate any and all copyright interest in the
    software to the public domain. We make this dedication for the benefit
    of the public at large and to the detriment of our heirs and
    successors. We intend this dedication to be an overt act of
    relinquishment in perpetuity of all present and future rights to this
    software under copyright law.
    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
    EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
    MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
    IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR
    OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
    ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
    OTHER DEALINGS IN THE SOFTWARE.
    For more information, please refer to <http://unlicense.org>
*/

/* Used for improved C++ compatibility */
#ifdef __cplusplus
extern "C" {
#endif

/*  - #define DUDECT_IMPLEMENTATION: jump to else and using a #undef trick include
    both the "header" and "source" files 
    - #define DUDECT_IMPLEMENTATION NOT used, then only "header" is included
*/
#ifndef DUDECT_IMPLEMENTATION

#ifndef DUDECT_H_INCLUDED
#define DUDECT_H_INCLUDED

#include <stddef.h>
#include <stdint.h>

/* Z: x86 intrinsics are only needed (and only available) on x86 targets.
   See cpucycles() below for the per-architecture cycle counters. */
#if defined(__x86_64__) || defined(__i386__)
#include <emmintrin.h>
#include <x86intrin.h>
#endif

#ifdef DUDECT_VISIBILITY_STATIC
#define DUDECT_VISIBILITY static
#else
#define DUDECT_VISIBILITY extern
#endif

/*
   The interface of dudect begins here, to be compiled only if DUDECT_IMPLEMENTATION is not defined.
   In a multi-file library what follows would be the public-facing dudect.h
*/

// ======================================================================== //
// Z: Measurement related #defines - Change here
// ======================================================================== //

/* Z: Do not draw any conclusion before we reach this many measurements (for the t_test with the max t) */
#define DUDECT_ENOUGH_MEASUREMENTS 10000

/* Z: Number of percentile cropped ttests that will be performed */
#define DUDECT_NUMBER_PERCENTILES  10

/* Z: per-class samples a test needs before its t value is written to its .csv */
#define DUDECT_MIN_NUMBER_FILE_WRITES 1000

/* Z: 1 = write the t-test .csv files, 0 = disabled (faster runs) */
#define DUDECT_LOG 1

/* Z: 1 = create the RTLF .csv file, 0 = neglect it */
#define RTLF_FILE_LOG 1

/*
   Z: minimum gap (in cumulative samples) between two .csv points of every t-test. Reducing it trades
   run time and file size for plot resolution at the start of the run

   - 100 for a target code that leaks very fast
   - 1000 - 10000 is a reasonable intermediate value
*/
#define DUDECT_FILE_WRITE_STEP 1000

/*
   Z: after DUDECT_FILE_WRITE_STEP * DUDECT_FILE_WRITE_DENSITY samples the gap between .csv points
   stops being fixed and becomes (samples so far) / DUDECT_FILE_WRITE_DENSITY, i.e. points become
   log-spaced. Higher value = more points: ~2.3 * DUDECT_FILE_WRITE_DENSITY points per 10x of samples
*/
#define DUDECT_FILE_WRITE_DENSITY 100

/* perform this many tests in total:
   - 1 first order uncropped test,
   - DUDECT_NUMBER_PERCENTILES tests
   - 1 second order test
*/
#define DUDECT_TESTS (1+DUDECT_NUMBER_PERCENTILES+1)

/* Z: Folder where the t-test .csv files are written (relative to the directory the
   binary is launched from, unless an absolute path is passed with -DDUDECT_RESULTS_DIR=...) */
#ifndef DUDECT_RESULTS_DIR
#define DUDECT_RESULTS_DIR "TH_results"
#endif

/* Optional filename suffix, set by the Makefile's CRYPTO_NAME variable. */
#ifndef DUDECT_CRYPTO_NAME
#define DUDECT_CRYPTO_NAME ""
#endif

// ======================================================================== //
// Z: end: Measurement related #defines
// ======================================================================== //

typedef struct {
  size_t chunk_size;
  size_t number_measurements;
} dudect_config_t;

typedef struct {
  double mean[2];
  double m2[2];
  double n[2];
} ttest_ctx_t;

typedef struct {
  int64_t *ticks;
  int64_t *exec_times;
  uint8_t *input_data; // Points always to the beginning of all the input data
  uint8_t *classes;
  dudect_config_t *config;
  ttest_ctx_t *ttest_ctxs[DUDECT_TESTS];
  int64_t *percentiles;
  uint64_t next_write; // Z: cumulative sample count at which the next .csv point is written
} dudect_ctx_t;

typedef enum {
  DUDECT_LEAKAGE_FOUND=0,
  DUDECT_NO_LEAKAGE_EVIDENCE_YET
} dudect_state_t;

/* Public API */

DUDECT_VISIBILITY int dudect_init(dudect_ctx_t *ctx, dudect_config_t *conf);
DUDECT_VISIBILITY dudect_state_t dudect_main(dudect_ctx_t *c);
DUDECT_VISIBILITY int dudect_free(dudect_ctx_t *ctx);
DUDECT_VISIBILITY void randombytes(uint8_t *x, size_t how_much);
DUDECT_VISIBILITY uint8_t randombit(void);

/* Public configuration */

/* Implementation details */
#include <inttypes.h>
#include <stdint.h>
#include <stddef.h>

// kill this
extern void prepare_inputs(dudect_config_t *c, uint8_t *input_data, uint8_t *classes);
extern uint8_t do_one_computation(uint8_t *data);

#endif /* DUDECT_H_INCLUDED */

#else /* DUDECT_IMPLEMENTATION */

#undef DUDECT_IMPLEMENTATION
#include "dudect.h"
#define DUDECT_IMPLEMENTATION

/* The implementation of dudect begins here. In a multi-file library what follows would be dudect.c */

#define DUDECT_TRACE (0)

#include <assert.h>
#include <fcntl.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/*
  Online Welch's t-test

  Tests whether two populations have same mean.
  This is basically Student's t-test for unequal
  variances and unequal sample sizes.

  see https://en.wikipedia.org/wiki/Welch%27s_t-test
 */
static void t_push(ttest_ctx_t *ctx, double x, uint8_t clazz) {
  assert(clazz == 0 || clazz == 1);
  ctx->n[clazz]++;
  /*
   estimate variance on the fly as per the Welford method.
   this gives good numerical stability, see Knuth's TAOCP vol 2
  */
  double delta = x - ctx->mean[clazz];
  ctx->mean[clazz] = ctx->mean[clazz] + delta / ctx->n[clazz];
  ctx->m2[clazz] = ctx->m2[clazz] + delta * (x - ctx->mean[clazz]);
}

/* Z: Actual computation of Welch's t-test t value */
static double t_compute(ttest_ctx_t *ctx) {
  double var[2] = {0.0, 0.0};
  var[0] = ctx->m2[0] / (ctx->n[0] - 1);
  var[1] = ctx->m2[1] / (ctx->n[1] - 1);
  double num = (ctx->mean[0] - ctx->mean[1]);
  double den = sqrt(var[0] / ctx->n[0] + var[1] / ctx->n[1]);
  double t_value = num / den;
  return t_value;
}

static void t_init(ttest_ctx_t *ctx) {
  for (int clazz = 0; clazz < 2; clazz ++) {
    ctx->mean[clazz] = 0.0;
    ctx->m2[clazz] = 0.0;
    ctx->n[clazz] = 0.0;
  }
}

static int cmp(const int64_t *a, const int64_t *b) {
    if (*a == *b)
        return 0;
    return (*a > *b) ? 1 : -1;
}

/* Z: Returns the timing measurement at a specified percentile of an already sorted array - A value in the 
80th percentile means that the value is greater than or equal than 80% of the values in the dataset and
the specific percentile t-test will use only those values for the final calculation. The value is a threshold
below which 80% of measurements fall */
static int64_t percentile(int64_t *a_sorted, double which, size_t size) {
  size_t array_position = (size_t)((double)size * (double)which);
  assert(array_position < size);
  return a_sorted[array_position];
}

/*
 set different thresholds for cropping measurements.
 the exponential tendency is meant to approximately match
 the measurements distribution, but there's not more science
 than that.
 Z: Most of the tests trim only the extreme slow outliers (e.g. OS noise)
*/
static void prepare_percentiles(dudect_ctx_t *ctx) {
  /* Z: Shorting the execution times array and choosing/preparing different (large) percentile numbers 
  to perform the POST processing cropping */
  qsort(ctx->exec_times, ctx->config->number_measurements, sizeof(int64_t), (int (*)(const void *, const void *))cmp);
  for (size_t i = 0; i < DUDECT_NUMBER_PERCENTILES; i++) {
    ctx->percentiles[i] = percentile(
        ctx->exec_times, 1 - (pow(0.5, 10 * (double)(i + 1) / DUDECT_NUMBER_PERCENTILES)),
        ctx->config->number_measurements);
  }
}

/* Z: Random bytes generation function - Generates the random bytes
that will form the random inputs of our tested function 
Different implementation for riscv and ARM, x86 architectures */
#if defined(__riscv)

static inline int64_t cpucycles(void);

/* Produces a 32-bit pseudorandom value */
static uint32_t riscv_prng_next(uint64_t *state) {
  uint64_t old_state = *state;
  *state = old_state * UINT64_C(6364136223846793005) +
           UINT64_C(1442695040888963407);

  uint32_t value = (uint32_t)(((old_state >> 18u) ^ old_state) >> 27u);
  uint32_t rotation = (uint32_t)(old_state >> 59u);
  return (value >> rotation) | (value << ((0u - rotation) & 31u));
}

/* Once seeds the PRNG and then produces the random bytes */
void randombytes(uint8_t *x, size_t how_much) {
  static uint64_t state;
  static bool initialized;

  if (!initialized) {
    state = 0;
    (void)riscv_prng_next(&state);
    state += (uint64_t)cpucycles();
    (void)riscv_prng_next(&state);
    initialized = true;
  }

  while (how_much > 0) {
    uint32_t value = riscv_prng_next(&state);
    for (size_t i = 0; i < sizeof(value) && how_much > 0; i++, how_much--) {
      *x++ = (uint8_t)value;
      value >>= 8;
    }
  }
}

#else

void randombytes(uint8_t *x, size_t how_much) {
  ssize_t i;
  static int fd = -1;

  ssize_t xlen = (ssize_t)how_much;
  assert(xlen >= 0);
  if (fd == -1) {
    for (;;) {
      fd = open("/dev/urandom", O_RDONLY);
      if (fd != -1)
        break;
      sleep(1);
    }
  }

  while (xlen > 0) {
    if (xlen < 1048576)
      i = xlen;
    else
      i = 1048576;

    i = read(fd, x, (size_t)i);
    if (i < 1) {
      sleep(1);
      continue;
    }

    x += i;
    xlen -= i;
  }
}

#endif

uint8_t randombit(void) {
  uint8_t ret = 0;
  randombytes(&ret, 1);
  return (ret & 1);
}

/*
 Returns current CPU tick count from *T*ime *S*tamp *C*ounter.

 To enforce CPU to issue RDTSC instruction where we want it to, we put a `mfence` instruction before
 issuing `rdtsc`, which should make all memory load/ store operations, prior to RDTSC, globally visible.

 See https://github.com/oreparaz/dudect/issues/32
 See RDTSC documentation @ https://www.intel.com/content/www/us/en/docs/intrinsics-guide/index.htm#text=rdtsc&ig_expand=4395,5273
 See MFENCE documentation @ https://www.intel.com/content/www/us/en/docs/intrinsics-guide/index.htm#text=mfence&ig_expand=4395,5273,4395

 Also see https://stackoverflow.com/a/12634857

 Z: Architecture-specific cycle/tick counters.

   - x86 / x86_64 : upstream behaviour (mfence + rdtsc). TSC runs at a
                    constant nominal frequency.
   - AArch64      : (e.g. Apple Silicon macOS) reads the generic timer
                    CNTVCT_EL0, preceded by an ISB so earlier instructions
                    retire before the read. NOTE: on Apple M-series this ticks
                    at 24 MHz, i.e. one tick is ~100+ CPU cycles. This is a
                    timer, not a cycle counter, so fast functions may be
                    unmeasurable unless repeated inside do_one_computation().
   - RISC-V       : (e.g. CVA6) reads the cycle CSR via `rdcycle`. On RV32
                    the 64-bit counter is read as rdcycleh/rdcycle/rdcycleh
                    to handle low-word overflow. User-mode access requires
                    mcounteren/scounteren.CY to be set (bare-metal: by your
                    boot code; Linux: may be disabled by the kernel).
*/
static inline int64_t cpucycles(void) {
#if defined(__x86_64__) || defined(__i386__)    // x86 architectures
  _mm_mfence();
  return (int64_t)__rdtsc();
#elif defined(__aarch64__)                      // 64 bit - ARM architectures
  uint64_t t;
  __asm__ volatile("isb\n\tmrs %0, cntvct_el0" : "=r"(t) : : "memory");
  return (int64_t)t;
#elif defined(__riscv)                          // RISC-V architectures
#if __riscv_xlen == 32
  uint32_t hi, lo, hi2;
  do {
    __asm__ volatile("rdcycleh %0" : "=r"(hi));
    __asm__ volatile("rdcycle  %0" : "=r"(lo));
    __asm__ volatile("rdcycleh %0" : "=r"(hi2));
  } while (hi != hi2);
  return (int64_t)(((uint64_t)hi << 32) | lo);
#else
  uint64_t c;
  __asm__ volatile("rdcycle %0" : "=r"(c) : : "memory");
  return (int64_t)c;
#endif
#else
#error "dudect: no cycle counter implemented for this architecture"
#endif
}

// threshold values for Welch's t-test
/* Z: 1) t < 10 : Passed 2) 10 < t < 500 : Failed with strong probability 3) t > 500 : Failed with overwhelming probability */
#define t_threshold_bananas 500 // test failed, with overwhelming probability
#define t_threshold_moderate 10 // test failed. Pankaj likes 4.5 but let's be more lenient

/* Z: Called exactly once from dudect_main() - Performs number_measurements cycle counter measurements */
static void measure(dudect_ctx_t *ctx) {
  for (size_t i = 0; i < ctx->config->number_measurements; i++) {
    ctx->ticks[i] = cpucycles();
    do_one_computation(ctx->input_data + i * ctx->config->chunk_size);
  }

  for (size_t i = 0; i < ctx->config->number_measurements-1; i++) {
    ctx->exec_times[i] = ctx->ticks[i+1] - ctx->ticks[i];
  }
}

/* Z: Nominal percentage of the fastest measurements kept by cropped test k (1..DUDECT_NUMBER_PERCENTILES).
   Same formula as prepare_percentiles(); percentiles[k - 1] holds the matching cycle-count threshold */
static double crop_percentage(int k) {
  return 100.0 * (1 - pow(0.5, 10 * (double)k / DUDECT_NUMBER_PERCENTILES));
}

#if DUDECT_LOG || RTLF_FILE_LOG
static const char *dudect_crypto_suffix(void) {
  return DUDECT_CRYPTO_NAME[0] == '\0' ? "" : "_" DUDECT_CRYPTO_NAME;
}
#endif

#if RTLF_FILE_LOG
static void rtlf_csv_name(char *buf, size_t len) {
  snprintf(buf, len, DUDECT_RESULTS_DIR "/RTLF_input%s.csv", dudect_crypto_suffix());
}
#endif

#if DUDECT_LOG
/* Z: Builds the .csv filename for t-test number t_test_num.
   Index layout: 0 = full (uncropped) test        -> ttest_full[_<crypto>].csv
                 1..DUDECT_NUMBER_PERCENTILES      -> ttest_<percentage>_crop[_<crypto>].csv
                 DUDECT_TESTS - 1 = second order   -> ttest_second_order[_<crypto>].csv
   The percentage is zero-padded (%06.3f) so alphabetical order = crop order */
static void ttest_csv_name(char *buf, size_t len, int t_test_num) {
  const char *suffix = dudect_crypto_suffix();
  if (t_test_num == 0) {
    snprintf(buf, len, DUDECT_RESULTS_DIR "/ttest_full%s.csv", suffix);
  } else if (t_test_num == DUDECT_TESTS - 1) {
    snprintf(buf, len, DUDECT_RESULTS_DIR "/ttest_second_order%s.csv", suffix);
  } else {
    snprintf(buf, len, DUDECT_RESULTS_DIR "/ttest_%06.3f_crop%s.csv",
             crop_percentage(t_test_num), suffix);
  }
}

/* Z: Intermediate t_compute() implementation. Appends one "t,measurements" row
   to the .csv file of t-test number t_test_num, for the t-tests plots */
static void t_intermediate_compute(dudect_ctx_t *d_ctx, int t_test_num) {
  ttest_ctx_t *ctx = d_ctx->ttest_ctxs[t_test_num];

  /* Z: skip until both classes of this test have enough samples (means have settled).
     This also avoids the division by zero of t_compute() when n < 2 */
  if (fmin(ctx->n[0], ctx->n[1]) < DUDECT_MIN_NUMBER_FILE_WRITES) return;

  double t_value = fabs(t_compute(ctx));
  unsigned long long measurements = (unsigned long long)(ctx->n[0] + ctx->n[1]);

  char title[256];
  ttest_csv_name(title, sizeof(title), t_test_num);

  FILE *f = fopen(title, "a");
  if (f == NULL) {
    perror(title);
    return;
  }

  /* Z: In "a" mode the initial position is implementation-defined (start or end of file),
     so move to the end explicitly: then ftell() = file size, and 0 means a new (empty) file */
  fseek(f, 0, SEEK_END);
  if (ftell(f) == 0) fprintf(f, "t,measurements\n"); // header on a new (empty) file
  fprintf(f, "%f,%llu\n", t_value, measurements);
  fclose(f);
}
#endif /* DUDECT_LOG */

static void update_statistics(dudect_ctx_t *ctx) {

  #if RTLF_FILE_LOG
    char RTLF_title[256];
    rtlf_csv_name(RTLF_title, sizeof(RTLF_title));
    FILE *RTLF_f = fopen(RTLF_title, "a");
    if (RTLF_f == NULL) {
      perror(RTLF_title);
    }
  #endif

  for (size_t i = 10 /* discard the first few measurements */; i < (ctx->config->number_measurements-1); i++) {
    int64_t difference = ctx->exec_times[i];

    if (difference < 0) {
      continue; // the cpu cycle counter overflowed, just throw away the measurement
    }

    /* Z: 3 types of Welch's t-test (essentially here we perform POST processing),
    for the specific tests see variable ttest_ctxs from dudect_ctx_t struct */

    // 1. t-test on the execution time
    t_push(ctx->ttest_ctxs[0], difference, ctx->classes[i]);

    // 2. t-test on cropped execution times, for several cropping thresholds.
    for (size_t crop_index = 0; crop_index < DUDECT_NUMBER_PERCENTILES; crop_index++) {
      if (difference < ctx->percentiles[crop_index]) {
        t_push(ctx->ttest_ctxs[crop_index + 1], difference, ctx->classes[i]);
      }
    }

    // 3. second-order test (only if we have more than 10000 measurements).
    // Centered product pre-processing.
    if (ctx->ttest_ctxs[0]->n[0] > DUDECT_ENOUGH_MEASUREMENTS) {
      double centered = (double)difference - ctx->ttest_ctxs[0]->mean[ctx->classes[i]];
      t_push(ctx->ttest_ctxs[1 + DUDECT_NUMBER_PERCENTILES], centered * centered, ctx->classes[i]);
    }

    #if DUDECT_LOG
    /* Z: When the cumulative sample count reaches next_write, save the current t value of every
       t-test to its .csv file, then schedule the next write:
         gap = max(DUDECT_FILE_WRITE_STEP, total / DUDECT_FILE_WRITE_DENSITY)
       The full test (index 0) receives every sample, so its n[0] + n[1] is the cumulative count
       across all batches (unlike i, which restarts at every dudect_main() call) */
    uint64_t total = (uint64_t)(ctx->ttest_ctxs[0]->n[0] + ctx->ttest_ctxs[0]->n[1]);
    if (total >= ctx->next_write) {
      for (int t = 0; t < DUDECT_TESTS; t++) {
        t_intermediate_compute(ctx, t);
      }
      uint64_t gap = total / DUDECT_FILE_WRITE_DENSITY;
      if (gap < DUDECT_FILE_WRITE_STEP) gap = DUDECT_FILE_WRITE_STEP;
      ctx->next_write = total + gap;
    }
    #endif /* DUDECT_LOG */

    #if RTLF_FILE_LOG
    /* Z: RTLF file population. X: Fixed class, Y: Random class */
    if (RTLF_f != NULL) {
      char rtlf_class = ctx->classes[i] == 0 ? 'X' : 'Y';
      fprintf(RTLF_f, "%c,%" PRId64 "\n", rtlf_class, difference);
    }
    #endif /* RTLF_FILE_LOG */
  }

  #if RTLF_FILE_LOG
    if (RTLF_f != NULL) {
      fclose(RTLF_f);
    }
  #endif
}

#if DUDECT_TRACE
static void report_test(ttest_ctx_t *x) {
  if (x->n[0] > DUDECT_ENOUGH_MEASUREMENTS) {
    double tval = t_compute(x);
    printf(" abs(t): %4.2f, number measurements: %f\n", tval, x->n[0]+x->n[1]);
  } else {
    printf(" (not enough measurements: %f + %f)\n", x->n[0], x->n[1]);
  }
}
#endif /* DUDECT_TRACE */

/* Z: Careful !!! As of now the implementation returns the greatest t value from all the uncropped and 
whatever percentile tests --> we will need to investigate them separately */
/* Z: Returns NULL if no test has enough measurements in both classes yet
   (upstream silently fell back to test 0 in that case) */
static ttest_ctx_t *max_test(dudect_ctx_t *ctx, int *ttest) {
  ttest_ctx_t *ret = NULL;
  double max = -1; // so that any qualifying test wins, even one with t = 0
  for (size_t i = 0; i < DUDECT_TESTS; i++) {
    /* Z: both classes must have enough measurements to consider the result reliable */
    if (fmin(ctx->ttest_ctxs[i]->n[0], ctx->ttest_ctxs[i]->n[1]) > DUDECT_ENOUGH_MEASUREMENTS) {
      double x = fabs(t_compute(ctx->ttest_ctxs[i]));
      if (max < x) {
        max = x;
        *ttest = i;
        ret = ctx->ttest_ctxs[i];
      }
    }
  }
  return ret;
}

static dudect_state_t report(dudect_ctx_t *ctx) {

  #if DUDECT_TRACE
  for (size_t i = 0; i < DUDECT_TESTS; i++) {
    printf(" bucket %zu has %f measurements\n", i, ctx->ttest_ctxs[i]->n[0] +  ctx->ttest_ctxs[i]->n[1]);
  }

  printf("t-test on raw measurements\n");
  report_test(ctx->ttest_ctxs[0]);

  printf("t-test on cropped measurements\n");
  for (size_t i = 0; i < DUDECT_NUMBER_PERCENTILES; i++) {
    report_test(ctx->ttest_ctxs[i + 1]);
  }

  printf("t-test for second order leakage\n");
  report_test(ctx->ttest_ctxs[1 + DUDECT_NUMBER_PERCENTILES]);
  #endif /* DUDECT_TRACE */

  int ttest = -1; // Z: index of the test with the max t (written by max_test)
  ttest_ctx_t *t = max_test(ctx, &ttest);

  /* Z: No test has more than DUDECT_ENOUGH_MEASUREMENTS in BOTH classes yet -> no verdict.
     Progress is shown with the raw test (test 0), the one that fills fastest */
  if (t == NULL) {
    ttest_ctx_t *raw = ctx->ttest_ctxs[0];
    printf("meas: %7.2lf M, ", ((raw->n[0] + raw->n[1]) / 1e6));
    printf("not enough measurements (%.0f still to go per class).\n",
           DUDECT_ENOUGH_MEASUREMENTS + 1 - fmin(raw->n[0], raw->n[1]));
    return DUDECT_NO_LEAKAGE_EVIDENCE_YET;
  }

  double max_t = fabs(t_compute(t));
  double number_traces_max_t = t->n[0] + t->n[1];
  double max_tau = max_t / sqrt(number_traces_max_t);

  // print the number of measurements of the test that yielded max t.
  // sometimes you can see this number go down - this can be confusing
  // but can happen (different test).
  // if max t is from a cropping ttest, print the corresponding percentile
  if (0 < ttest && ttest < DUDECT_TESTS - 1)
    printf("%.3f%% crop ttest (< %lld cycles) had max t, meas: %7.2lf M, ",
           crop_percentage(ttest), (long long)ctx->percentiles[ttest - 1], (number_traces_max_t / 1e6));
  else if (ttest == 0)
    printf("Full ttest had max t, meas: %7.2lf M, ", (number_traces_max_t / 1e6));
  else
    printf("Second order ttest had max t, meas: %7.2lf M, ", (number_traces_max_t / 1e6));

  /*
   * We report the following statistics:
   *
   * max_t: the t value
   * max_tau: a t value normalized by sqrt(number of measurements).
   *          this way we can compare max_tau taken with different
   *          number of measurements. This is sort of "distance
   *          between distributions", independent of number of
   *          measurements.
   * (5/tau)^2: how many measurements we would need to barely
   *            detect the leak, if present. "barely detect the
   *            leak" here means have a t value greater than 5.
   *
   * The first metric is standard; the other two aren't (but
   * pretty sensible imho)
   */
  printf("max t: %+7.2f, max tau: %.2e, (5/tau)^2: %.2e.",
    max_t,
    max_tau,
    (double)(5*5)/(double)(max_tau*max_tau));

  if (max_t > t_threshold_bananas) {
    printf(" Definitely not constant time.\n");
    return DUDECT_LEAKAGE_FOUND;
  }
  if (max_t > t_threshold_moderate) {
    printf(" Probably not constant time.\n");
    return DUDECT_LEAKAGE_FOUND;
  }
  if (max_t < t_threshold_moderate) {
    printf(" For the moment, maybe constant time.\n");
  }
  return DUDECT_NO_LEAKAGE_EVIDENCE_YET;
}

dudect_state_t dudect_main(dudect_ctx_t *ctx) {
  prepare_inputs(ctx->config, ctx->input_data, ctx->classes);
  measure(ctx);

  bool first_time = ctx->percentiles[DUDECT_NUMBER_PERCENTILES - 1] == 0;

  dudect_state_t ret = DUDECT_NO_LEAKAGE_EVIDENCE_YET;
  if (first_time) {
    // throw away the first batch of measurements.
    // this helps warming things up.
    prepare_percentiles(ctx);
  } else {
    update_statistics(ctx);
    ret = report(ctx);
  }

  return ret;
}

int dudect_init(dudect_ctx_t *ctx, dudect_config_t *conf)
{
  ctx->config = (dudect_config_t*) calloc(1, sizeof(*conf));
  ctx->config->number_measurements = conf->number_measurements;
  ctx->config->chunk_size = conf->chunk_size;
  ctx->ticks = (int64_t*) calloc(ctx->config->number_measurements, sizeof(int64_t));
  ctx->exec_times = (int64_t*) calloc(ctx->config->number_measurements, sizeof(int64_t));
  ctx->classes = (uint8_t*) calloc(ctx->config->number_measurements, sizeof(uint8_t));
  ctx->input_data = (uint8_t*) calloc(ctx->config->number_measurements * ctx->config->chunk_size, sizeof(uint8_t));

  for (int i = 0; i < DUDECT_TESTS; i++) {
    ctx->ttest_ctxs[i] = (ttest_ctx_t *)calloc(1, sizeof(ttest_ctx_t));
    assert(ctx->ttest_ctxs[i]);
    t_init(ctx->ttest_ctxs[i]);
  }

  ctx->percentiles = (int64_t*) calloc(DUDECT_NUMBER_PERCENTILES, sizeof(int64_t));
  ctx->next_write = DUDECT_FILE_WRITE_STEP;

  #if DUDECT_LOG
  /* Z: Remove the .csv files of a previous run (remove() fails silently if a file doesn't exist).
     Uses the same ttest_csv_name() as the writer, so it always deletes exactly the files we create */
  for (int i = 0; i < DUDECT_TESTS; i++) {
    char title[256];
    ttest_csv_name(title, sizeof(title), i);
    remove(title);
  }
  #endif /* DUDECT_LOG */

  #if RTLF_FILE_LOG
  /* Z: Remove the RTLF log file of the previous run */
  char RTLF_title[256];
  rtlf_csv_name(RTLF_title, sizeof(RTLF_title));
  remove(RTLF_title);

  FILE *RTLF_f = fopen(RTLF_title, "w");
  if (RTLF_f == NULL) {
    perror(RTLF_title);
  } else {
    fprintf(RTLF_f, "V1,V2\n");
    fclose(RTLF_f);
  }
  #endif /* RTLF_input */

  assert(ctx->ticks);
  assert(ctx->exec_times);
  assert(ctx->classes);
  assert(ctx->input_data);
  assert(ctx->percentiles);

  return 0;
}

int dudect_free(dudect_ctx_t *ctx)
{
  for (int i = 0; i < DUDECT_TESTS; i++) {
    free(ctx->ttest_ctxs[i]);
  }
  free(ctx->percentiles);
  free(ctx->input_data);
  free(ctx->classes);
  free(ctx->exec_times);
  free(ctx->ticks);
  free(ctx->config);
  return 0;
}

#endif /* DUDECT_IMPLEMENTATION */

#ifdef __cplusplus
}  /* extern "C" */
#endif
