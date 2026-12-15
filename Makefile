# ---------------------------------------------------------------------------
# THESIS_dudect_test - build system instructions
#
#   make examples          	build the upstream dudect examples (sanity checks)
#   make tests             	build every TH_leakage_tests/TH_<name>_test/ for RISC-V
#   make TH_<name>_test    	build a single RISC-V leakage test
#   make binsec            	build every TH_targets/TH_<name>/TH_<name>_binsec.c for RISC-V
#   make TH_<name>_binsec  	build a single RISC-V Binsec harness
#   make x86-tests         	build every TH_leakage_tests/TH_<name>_test/ for x86-64
#   make x86-TH_<name>_test build a single x86-64 leakage test
#	make tb				   	build every TH_targets/TH_<name>_tb/
#	make TH_<name>_tb      	build a single tb code    
#   make OPT=-O0 ...       	change the optimisation level (possibly affects leakage!)
#   make clean
#
# Each TH_leakage_tests/TH_<name>_test/ is linked with every .c file in
# TH_targets/TH_<name>/ except the tb file (headers are in the include path).
# ---------------------------------------------------------------------------

# ---------------------------------------------------------------------------
# x86 Compilation setup: default (this section includes shared options among RISC-V & x86 architectures)
# ---------------------------------------------------------------------------
CC      := gcc
OPT     ?= -O2
CFLAGS  ?= -std=c11 -Wall -Wextra -D_DEFAULT_SOURCE
LDLIBS  ?= -lm

DUDECT_DIR := lib_dudect
EX_DIR     := $(DUDECT_DIR)/examples
BUILD      := build
X86_BUILD  := $(BUILD)/x86

INCS := -I$(DUDECT_DIR)

# ---------------------------------------------------------------------------
# CVA6 RISC-V Compilation setup: toolchain and runtime options for both 
# 64-bit and 32-bit architectures + multilib support
# ---------------------------------------------------------------------------
RISCV        	?= $(HOME)/RV64/toolchain-medany
CVA6         	?= $(HOME)/RV64/CVA6_project/cva6
RISCV_CC     	?= $(RISCV)/bin/riscv-none-elf-gcc
ARCH         	?= rv64gc
ABI          	?= lp64d
RISCV_BUILD  	:= $(BUILD)/riscv
BINSEC_BUILD 	:= $(BUILD)/binsec

UART_DIR  		= $(CVA6)/corev_apu/fpga/src/bootrom/src
COMMON   		:= $(CVA6)/verif/tests/custom/common
ENV      		:= $(CVA6)/verif/tests/custom/env
CRT      		:= $(COMMON)/crt.S
SYSCALLS 		:= $(HOME)/RV64/custom_syscall/custom_syscall.c
LINKER   		?= $(CVA6)/config/gen_from_riscv_config/linker/link.ld
UART 	  		= $(UART_DIR)/uart.c

RISCV_CFLAGS  	?= -std=gnu11 -Wall -Wextra -march=$(ARCH) -mabi=$(ABI) $(OPT) -I$(UART_DIR) -g -mcmodel=medany -fno-builtin
RISCV_CPPFLAGS 	?= -I$(COMMON) -I$(ENV)
RISCV_LDFLAGS 	?= -static -nostdlib -T $(LINKER)
RISCV_LDLIBS  	?= -lc -lgcc -lm

# ---------------------------------------------------------------------------
# Absolute path of the folder where dudect.h writes the t-test .csv files,
# so the leakage test binaries can be launched from any directory - Reconfigure this file logic
# for the CVA6S+ implementation
# ---------------------------------------------------------------------------
RESULTS_DIR := $(CURDIR)/TH_results
CRYPTO_NAME ?=
DEFS        := -DDUDECT_RESULTS_DIR='"$(RESULTS_DIR)"' -DDUDECT_CRYPTO_NAME='"$(CRYPTO_NAME)"'

.PHONY: all examples tests clean
all: examples tests

# ---------------------------------------------------------------------------
# Upstream examples
# ---------------------------------------------------------------------------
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

# ---------------------------------------------------------------------------
#	RISC-V leakage tests 
# 
#	The code below compiles and links every new custom TH_leakage_tests/ test
#	automatically, targetting the RISC-V (CVA6) architecture
#
# Convention:
#   TH_leakage_tests/TH_<name>_test/*.c   dudect test program that will be executed (one main())
#   TH_targets/TH_<name>/*.c, *.h         the implementation under test
# Output:
#   build/riscv/TH_<name>_test.elf
#----------------------------------------------------------------------------

TESTS_DIR   := TH_leakage_tests
TARGETS_DIR := TH_targets

# Assume we only have TH_simple as a test: TEST_NAMES = TH_simple
TEST_NAMES := $(patsubst $(TESTS_DIR)/%_test/,%,$(wildcard $(TESTS_DIR)/TH_*_test/))

# Assume we only have TH_simple as a test:
# TEST_BINS = build/riscv/TH_simple_test.elf
TEST_BINS  := $(patsubst %,$(RISCV_BUILD)/%_test.elf,$(TEST_NAMES))

tests: $(TEST_BINS)

# Shortcut: `make TH_*` builds just that one
# The rule after .PHONY has no command, the work is done by the next rule
.PHONY: $(TEST_NAMES:%=%_test)
$(TEST_NAMES:%=%_test): %_test: $(RISCV_BUILD)/%_test.elf

.SECONDEXPANSION:
$(RISCV_BUILD)/%_test.elf: $$(wildcard $(TESTS_DIR)/$$*_test/*.c $(TESTS_DIR)/$$*_test/*.h) \
                              $$(filter-out $(TARGETS_DIR)/$$*/$$*_tb.c $(TARGETS_DIR)/$$*/$$*_binsec.c,$$(wildcard $(TARGETS_DIR)/$$*/*.c $(TARGETS_DIR)/$$*/*.h)) \
                              $(DUDECT_DIR)/dudect.h $(CRT) $(SYSCALLS) $(LINKER) | $(RISCV_BUILD)
	$(RISCV_CC) $(RISCV_CFLAGS) $(RISCV_CPPFLAGS) $(INCS) $(DEFS) -I$(TARGETS_DIR)/$* \
		$(RISCV_LDFLAGS) $(CRT) $(SYSCALLS) $(UART) $(filter-out $(SYSCALLS),$(filter %.c,$^)) \
		-o $@ $(RISCV_LDLIBS)

# ---------------------------------------------------------------------------
# RISC-V Binsec harnesses
#
# The code below compiles, links and creates a binary .elf file
# for every TH_<name>_binsec.c. This .elf is used for the constant-time
# evaluation of the tested cryptographic code by the BINSEC tool
#
# Convention:
#   TH_targets/TH_<name>/TH_<name>_binsec.c  Binsec harness (one main())
#   TH_targets/TH_<name>/*.c, *.h            implementation under test
# Output:
#   build/binsec/TH_<name>_binsec.elf
# ---------------------------------------------------------------------------
BINSEC_NAMES := $(patsubst %_binsec.c,%,$(notdir $(wildcard $(TARGETS_DIR)/TH_*/TH_*_binsec.c)))
BINSEC_BINS  := $(patsubst %,$(BINSEC_BUILD)/%_binsec.elf,$(BINSEC_NAMES))

.PHONY: binsec $(BINSEC_NAMES:%=%_binsec)
binsec: $(BINSEC_BINS)

$(BINSEC_NAMES:%=%_binsec): %_binsec: $(BINSEC_BUILD)/%_binsec.elf

$(BINSEC_BUILD)/%_binsec.elf: $$(wildcard $(TARGETS_DIR)/$$*/$$*_binsec.c $(TARGETS_DIR)/$$*/*.h) \
                             $$(filter-out $(TARGETS_DIR)/$$*/$$*_tb.c $(TARGETS_DIR)/$$*/$$*_binsec.c,$$(wildcard $(TARGETS_DIR)/$$*/*.c)) \
                             $(CRT) $(SYSCALLS) $(LINKER) | $(BINSEC_BUILD)
	$(RISCV_CC) $(RISCV_CFLAGS) $(RISCV_CPPFLAGS) $(INCS) -I$(TARGETS_DIR)/$* \
		$(RISCV_LDFLAGS) $(CRT) $(SYSCALLS) $(UART) $(filter-out $(SYSCALLS),$(filter %.c,$^)) \
		-o $@ $(RISCV_LDLIBS)

# ---------------------------------------------------------------------------
#	x86-64 leakage tests
# 
#	The code below compiles and links every new custom TH_leakage_tests/ test
#	automatically, targetting the x86 architecture
#
# Convention:
#   TH_leakage_tests/TH_<name>_test/*.c   dudect test program that will be executed (one main())
#   TH_targets/TH_<name>/*.c, *.h         the implementation under test
# Output:
#	build/x86/x86-TH_<name>_test
# ---------------------------------------------------------------------------
X86_TEST_BINS := $(patsubst %,$(X86_BUILD)/%_test,$(TEST_NAMES))

.PHONY: x86-tests
x86-tests: $(X86_TEST_BINS)

# Shortcut: `make x86-TH_<name>_test` builds just one test for x86-64
.PHONY: $(TEST_NAMES:%=x86-%_test)
$(TEST_NAMES:%=x86-%_test): x86-%_test: $(X86_BUILD)/%_test

$(X86_BUILD)/%_test: $$(wildcard $(TESTS_DIR)/$$*_test/*.c $(TESTS_DIR)/$$*_test/*.h) \
                     $$(filter-out $(TARGETS_DIR)/$$*/$$*_tb.c $(TARGETS_DIR)/$$*/$$*_binsec.c,$$(wildcard $(TARGETS_DIR)/$$*/*.c $(TARGETS_DIR)/$$*/*.h)) \
                     $(DUDECT_DIR)/dudect.h | $(X86_BUILD)
	$(CC) $(CFLAGS) $(OPT) $(INCS) $(DEFS) -I$(TARGETS_DIR)/$* \
		-o $@ $(filter %.c,$^) $(LDLIBS)

#------------------------------------------------------------------------------
#	TH_testbenches
#
#	The code below compiles and links every TH_targets/ *_tb file
#	automatically, targetting the x86 architecture
#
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

$(BUILD)/TH_testbenches/%_tb: $$(filter-out $(TARGETS_DIR)/$$*/$$*_binsec.c,$$(wildcard $(TARGETS_DIR)/$$*/*.c $(TARGETS_DIR)/$$*/*.h)) | $(BUILD)/TH_testbenches
	$(CC) $(CFLAGS) $(OPT) -I$(TARGETS_DIR)/$* -o $@ $(filter %.c,$^) $(LDLIBS)

$(BUILD)/TH_testbenches:
	mkdir -p $@

#------------------------------------------------------------------------------
#	Build directories
#------------------------------------------------------------------------------
$(BUILD)/examples $(RISCV_BUILD) $(BINSEC_BUILD) $(X86_BUILD):
	mkdir -p $@

#------------------------------------------------------------------------------
#	Clean build files
#------------------------------------------------------------------------------
clean:
	rm -rf $(BUILD)

