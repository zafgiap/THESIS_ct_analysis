# ---------------------------------------------------------------------------
# THESIS_dudect_test - build system
#
#   make examples          build the upstream dudect examples (sanity checks)
#   make tests             build every TH_leakage_tests/TH_<name>_test/
#	make tb				   build every TH_targets/TH_<name>_tb/
#   make TH_<name>_test    build a single leakage test
#	make TH_<name>_tb      build a single tb code    
#   make OPT=-O0 ...       change the optimisation level (it affects leakage!)
#   make CC=riscv64-unknown-elf-gcc ...   cross-compile (e.g. for CVA6)
#   make clean
#
# Each TH_leakage_tests/TH_<name>_test/ is linked with every .c file in
# TH_targets/TH_<name>/ (headers there are on the include path).
# ---------------------------------------------------------------------------

CC      ?= cc
OPT     ?= -O2
CFLAGS  ?= -std=c11 -Wall -Wextra
LDLIBS  ?= -lm

DUDECT_DIR := lib_dudect
EX_DIR     := $(DUDECT_DIR)/examples
BUILD      := build

INCS := -I$(DUDECT_DIR)

# Absolute path of the folder where dudect.h writes the t-test .csv files,
# so the leakage test binaries can be launched from any directory - Reconfigure this file logic
# for the CVA6S+ implementation
RESULTS_DIR := $(CURDIR)/TH_results
DEFS        := -DDUDECT_RESULTS_DIR='"$(RESULTS_DIR)"'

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
	$(CC) $(CFLAGS) -O0 $(INCS) $(DEFS) -o $@ $< $(LDLIBS)

$(BUILD)/examples/dudect_simple_O2: $(EX_DIR)/simple/example.c $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) -O2 $(INCS) $(DEFS) -o $@ $< $(LDLIBS)

$(BUILD)/examples/dudect_aes32: $(wildcard $(EX_DIR)/aes32/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) $(OPT) $(INCS) $(DEFS) -o $@ $(wildcard $(EX_DIR)/aes32/*.c) $(LDLIBS)

$(BUILD)/examples/dudect_aesbitsliced: $(wildcard $(EX_DIR)/aesbitsliced/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) $(OPT) $(INCS) $(DEFS) -o $@ $(wildcard $(EX_DIR)/aesbitsliced/*.c) $(LDLIBS)

$(BUILD)/examples/dudect_donna: $(wildcard $(EX_DIR)/donna/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) $(OPT) $(INCS) $(DEFS) -o $@ $(wildcard $(EX_DIR)/donna/*.c) $(LDLIBS)

$(BUILD)/examples/dudect_donnabad: $(wildcard $(EX_DIR)/donnabad/*.c) $(DUDECT_DIR)/dudect.h | $(BUILD)/examples
	$(CC) $(CFLAGS) $(OPT) $(INCS) $(DEFS) -o $@ $(wildcard $(EX_DIR)/donnabad/*.c) $(LDLIBS)

# --- leakage tests -----------------------------------------------------------
# 
#	The code below compiles and links every new custom TH_leakage_tests/ test
#	we create, automatically
#
# Convention:
#   TH_leakage_tests/TH_<name>_test/*.c   dudect test program (one main())
#   TH_targets/TH_<name>/*.c, *.h         implementation under test
# Output:
#   build/TH_leakage_tests/TH_<name>_test
#------------------------------------------------------------------------------

TESTS_DIR   := TH_leakage_tests
TARGETS_DIR := TH_targets

# Assume we only have TH_simple as a test: TEST_NAMES = TH_simple
TEST_NAMES := $(patsubst $(TESTS_DIR)/%_test/,%,$(wildcard $(TESTS_DIR)/TH_*_test/))

# Assume we only have TH_simple as a test: TEST_BINS = build/TH_leakage_tests/TH_simple_test
TEST_BINS  := $(patsubst %,$(BUILD)/$(TESTS_DIR)/%_test,$(TEST_NAMES))

tests: $(TEST_BINS)

# Shortcut: `make TH_*` builds just that one
# The rule after .PHONY has no command, the work is done by the next rule
.PHONY: $(TEST_NAMES:%=%_test)
$(TEST_NAMES:%=%_test): %_test: $(BUILD)/$(TESTS_DIR)/%_test

.SECONDEXPANSION:
$(BUILD)/$(TESTS_DIR)/%_test: $$(wildcard $(TESTS_DIR)/$$*_test/*.c $(TESTS_DIR)/$$*_test/*.h) \
                              $$(filter-out $(TARGETS_DIR)/$$*/$$*_tb.c,$$(wildcard $(TARGETS_DIR)/$$*/*.c $(TARGETS_DIR)/$$*/*.h)) \
                              $(DUDECT_DIR)/dudect.h | $(BUILD)/$(TESTS_DIR)
	$(CC) $(CFLAGS) $(OPT) $(INCS) $(DEFS) -I$(TARGETS_DIR)/$* -o $@ $(filter %.c,$^) $(LDLIBS)

# --- TH_testbenches ----------------------------------------------------------
# Convention:
#   TH_targets/TH_<name>/TH_<name>_tb.c   testbench (one main())
# Output:
#   build/TH_testbenches/TH_<name>_tb
#------------------------------------------------------------------------------

# Assume only TH_simple has a testbench: TB_NAMES = TH_simple
TB_NAMES := $(patsubst %_tb.c,%,$(notdir $(wildcard $(TARGETS_DIR)/TH_*/TH_*_tb.c)))
TB_BINS  := $(patsubst %,$(BUILD)/TH_testbenches/%_tb,$(TB_NAMES))

.PHONY: tb
tb: $(TB_BINS)

# Shortcut: `make TH_simple_tb` builds just that one
.PHONY: $(TB_NAMES:%=%_tb)
$(TB_NAMES:%=%_tb): %_tb: $(BUILD)/TH_testbenches/%_tb

$(BUILD)/TH_testbenches/%_tb: $$(wildcard $(TARGETS_DIR)/$$*/*.c $(TARGETS_DIR)/$$*/*.h) | $(BUILD)/TH_testbenches
	$(CC) $(CFLAGS) $(OPT) -I$(TARGETS_DIR)/$* -o $@ $(filter %.c,$^) $(LDLIBS)

$(BUILD)/TH_testbenches:
	mkdir -p $@

# --- Create build/examples/ & build/TH_leakage_tests/ ------------------------
$(BUILD)/examples $(BUILD)/$(TESTS_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD)
