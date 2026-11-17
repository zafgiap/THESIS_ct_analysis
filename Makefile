# ---------------------------------------------------------------------------
# THESIS_dudect_test - build system
#
#   make examples          build the upstream dudect examples (sanity checks)
#   make tests             build every tests/dut_*.c (one binary per file)
#   make OPT=-O0 ...       change the optimisation level (it affects leakage!)
#   make CC=riscv64-unknown-elf-gcc ...   cross-compile (e.g. for CVA6)
#   make clean
#
# Each tests/dut_<name>.c is linked with every .c file in targets/<name>/
# (if that folder exists).
# ---------------------------------------------------------------------------

CC      ?= cc
OPT     ?= -O2
CFLAGS  ?= -std=c11 -Wall -Wextra
LDLIBS  ?= -lm

DUDECT_DIR := lib_dudect
EX_DIR     := $(DUDECT_DIR)/examples
BUILD      := build

INCS := -I$(DUDECT_DIR)

.PHONY: all examples tests clean
all: examples tests

# --- upstream examples -------------------------------------------------------
EXAMPLES := $(BUILD)/examples/dudect_simple_O0 \
            $(BUILD)/examples/dudect_simple_O2 \
            $(BUILD)/examples/dudect_aes32 \
            $(BUILD)/examples/dudect_aesbitsliced \
            $(BUILD)/examples/dudect_donna \
            $(BUILD)/examples/dudect_donnabad

examples: $(EXAMPLES)

# The simple example leaks at -O0; higher optimisation may make it constant time.
$(BUILD)/examples/dudect_simple_O0: $(EX_DIR)/simple/example.c $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) -O0 $(INCS) -DMEASUREMENTS_PER_CHUNK=100000 -o $@ $< $(LDLIBS)

$(BUILD)/examples/dudect_simple_O2: $(EX_DIR)/simple/example.c $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) -O2 $(INCS) -DMEASUREMENTS_PER_CHUNK=100000 -o $@ $< $(LDLIBS)

$(BUILD)/examples/dudect_aes32: $(wildcard $(EX_DIR)/aes32/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) $(OPT) $(INCS) -o $@ $(wildcard $(EX_DIR)/aes32/*.c) $(LDLIBS)

$(BUILD)/examples/dudect_aesbitsliced: $(wildcard $(EX_DIR)/aesbitsliced/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) $(OPT) $(INCS) -o $@ $(wildcard $(EX_DIR)/aesbitsliced/*.c) $(LDLIBS)

$(BUILD)/examples/dudect_donna: $(wildcard $(EX_DIR)/donna/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) $(OPT) $(INCS) -o $@ $(wildcard $(EX_DIR)/donna/*.c) $(LDLIBS)

$(BUILD)/examples/dudect_donnabad: $(wildcard $(EX_DIR)/donnabad/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) $(OPT) $(INCS) -o $@ $(wildcard $(EX_DIR)/donnabad/*.c) $(LDLIBS)

# --- tests --------------------------------------------------------------
TEST_SRCS := $(wildcard leakage_tests/dut_*.c)
TEST_BINS := $(patsubst leakage_tests/dut_%.c,$(BUILD)/leakage_tests/dut_%,$(TEST_SRCS))

tests: $(TEST_BINS)

.SECONDEXPANSION:
$(BUILD)/leakage_tests/dut_%: leakage_tests/dut_%.c $$(wildcard targets/$$*/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/leakage_tests
	$(CC) $(CFLAGS) $(OPT) $(INCS) -Itargets/$* -o $@ $< $(wildcard targets/$*/*.c) $(LDLIBS)

# --- misc --------------------------------------------------------------------
$(BUILD)/examples $(BUILD)/leakage_tests:
	mkdir -p $@

clean:
	rm -rf $(BUILD)
