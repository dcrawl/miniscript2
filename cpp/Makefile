# MiniScript2 C++ Makefile
# Builds the transpiled C++ version

CXX = g++
CC = gcc

# Handle computed-goto mode override
ifeq ($(GOTO_MODE),on)
    GOTO_FLAG = -DVM_USE_COMPUTED_GOTO=1
else ifeq ($(GOTO_MODE),off)
    GOTO_FLAG = -DVM_USE_COMPUTED_GOTO=0
else
    GOTO_FLAG = 
endif

# Handle build mode (release or debug)
ifeq ($(BUILD_MODE),debug)
    OPT_FLAGS = -O0 -g
else
    OPT_FLAGS = -O3 -DNDEBUG
endif

# ── Profile-guided optimization (see the `pgo` target below) ────────────────
# PGO_MODE is set only by the `pgo` target's sub-makes: "gen" builds an
# instrumented binary, "use" rebuilds with the collected profile.  Unset, it
# adds nothing, so ordinary builds are unaffected.  The flags go on the C++
# objects and the link only; editline (C, REPL-only) is built as usual, which
# also keeps a gcc-built editline linkable into a clang++ build.
CXX_IS_CLANG := $(shell $(CXX) --version 2>/dev/null | grep -qi clang && echo 1)
PGO_DIR = $(abspath $(BUILDDIR))/pgo
PGO_OBJDIR = $(abspath $(BUILDDIR))/obj_pgo
PGO_TARGET = $(BUILDDIR)/miniscript-pgo
PGO_INSTR = $(PGO_DIR)/miniscript-instr
# Training workload: scripts run by the instrumented binary, from the repo root.
# Override to train on your own code, e.g. make pgo PGO_TRAIN="path/a.ms path/b.ms"
# (paths relative to the repo root).
PGO_TRAIN ?= $(patsubst ../%,%,$(wildcard ../tools/benchmarks/*.ms))
# Also run the test suite while training (PGO_TEST=0 to skip).
PGO_TEST ?= 1
# llvm-profdata merges clang's raw profiles.  On macOS it lives behind xcrun.
LLVM_PROFDATA ?= $(shell xcrun -f llvm-profdata >/dev/null 2>&1 && echo "xcrun llvm-profdata" || echo llvm-profdata)

ifeq ($(PGO_MODE),gen)
    ifeq ($(CXX_IS_CLANG),1)
        PGO_FLAGS = -fprofile-generate=$(PGO_DIR)
    else
        PGO_FLAGS = -fprofile-generate
    endif
else ifeq ($(PGO_MODE),use)
    ifeq ($(CXX_IS_CLANG),1)
        PGO_FLAGS = -fprofile-use=$(PGO_DIR)/default.profdata -Wno-profile-instr-unprofiled -Wno-profile-instr-out-of-date
    else
        # partial-training: code the workload never ran is optimized normally,
        # not for size, since the training set cannot cover every path.
        PGO_FLAGS = -fprofile-use -fprofile-partial-training -Wno-missing-profile
    endif
else
    PGO_FLAGS =
endif

CXXFLAGS = -std=gnu++11 -Wall -Wextra $(OPT_FLAGS) $(PGO_FLAGS) -Icore -I$(GENDIR) -I. $(GOTO_FLAG) $(EDITLINE_DEFINE) -MMD -MP
CFLAGS = -std=gnu99 -Wall -Wextra $(OPT_FLAGS) -Icore $(GOTO_FLAG) -MMD -MP

# AddressSanitizer flags for debugging
ASAN_CXXFLAGS = -std=gnu++11 -Wall -Wextra -O0 -g -fsanitize=address -Icore -I$(GENDIR) -I. $(GOTO_FLAG) $(EDITLINE_DEFINE) -MMD -MP
ASAN_CFLAGS = -std=gnu99 -Wall -Wextra -O0 -g -fsanitize=address -Icore $(GOTO_FLAG) -MMD -MP
ASAN_LDFLAGS = -fsanitize=address
COREDIR = core
EDITLINEDIR = editline
GENDIR = ../generated
BUILDDIR = ../build/cpp
OBJDIR = $(BUILDDIR)/obj

# Core C++ and C files (excluding test programs)
CORE_CPP_SOURCES = $(filter-out $(COREDIR)/test_%.cpp $(COREDIR)/debug_%.cpp, $(wildcard $(COREDIR)/*.cpp))
CORE_C_SOURCES = $(wildcard $(COREDIR)/*.c)
CORE_CPP_OBJECTS = $(CORE_CPP_SOURCES:$(COREDIR)/%.cpp=$(OBJDIR)/core_%.o)
CORE_C_OBJECTS = $(CORE_C_SOURCES:$(COREDIR)/%.c=$(OBJDIR)/core_%.o)
CORE_OBJECTS = $(CORE_CPP_OBJECTS) $(CORE_C_OBJECTS)

# editline sources - only on non-Windows (Unix/macOS/Linux)
ifneq ($(OS),Windows_NT)
    EDITLINE_OBJECTS = $(OBJDIR)/editline_editline.o \
                       $(OBJDIR)/editline_sysunix.o \
                       $(OBJDIR)/editline_complete.o
    EDITLINE_CFLAGS = -I$(EDITLINEDIR)
    EDITLINE_DEFINE = -DUSE_EDITLINE=1
else
    EDITLINE_OBJECTS =
    EDITLINE_CFLAGS =
    EDITLINE_DEFINE =
endif

# Generated C++ files (transpiled code)
GEN_SOURCES = $(wildcard $(GENDIR)/*.g.cpp)
GEN_OBJECTS = $(GEN_SOURCES:$(GENDIR)/%.g.cpp=$(OBJDIR)/gen_%.o)

# All objects
OBJECTS = $(CORE_OBJECTS) $(GEN_OBJECTS) $(EDITLINE_OBJECTS)

# Target executable
TARGET = $(BUILDDIR)/miniscript

# Test programs
TEST_STRING_POOL = $(BUILDDIR)/test_string_pool_debug
TEST_SIMPLE = $(BUILDDIR)/test_simple
TEST_DEBUG_BASIC = $(BUILDDIR)/test_debug_basic
TEST_TRIVIAL = $(BUILDDIR)/test_trivial
DEBUG_TRIVIAL = $(BUILDDIR)/debug_trivial
TEST_KEYBOARD = $(BUILDDIR)/test_keyboard

# ASAN objects (separate directory)
ASAN_OBJDIR = $(BUILDDIR)/obj_asan
ASAN_CORE_CPP_OBJECTS = $(CORE_CPP_SOURCES:$(COREDIR)/%.cpp=$(ASAN_OBJDIR)/core_%.o)
ASAN_CORE_C_OBJECTS = $(CORE_C_SOURCES:$(COREDIR)/%.c=$(ASAN_OBJDIR)/core_%.o)
ASAN_CORE_OBJECTS = $(ASAN_CORE_CPP_OBJECTS) $(ASAN_CORE_C_OBJECTS)
ASAN_GEN_OBJECTS = $(GEN_SOURCES:$(GENDIR)/%.g.cpp=$(ASAN_OBJDIR)/gen_%.o)
ifneq ($(OS),Windows_NT)
    ASAN_EDITLINE_OBJECTS = $(ASAN_OBJDIR)/editline_editline.o \
                            $(ASAN_OBJDIR)/editline_sysunix.o \
                            $(ASAN_OBJDIR)/editline_complete.o
else
    ASAN_EDITLINE_OBJECTS =
endif
ASAN_OBJECTS = $(ASAN_CORE_OBJECTS) $(ASAN_GEN_OBJECTS) $(ASAN_EDITLINE_OBJECTS)
ASAN_TARGET = $(BUILDDIR)/miniscript_asan

.PHONY: all pgo clean test_string_pool test_simple test_debug_basic test_trivial debug_trivial test_keyboard asan

all: $(TARGET)

asan: $(ASAN_TARGET)

test_string_pool: $(TEST_STRING_POOL)
test_simple: $(TEST_SIMPLE)
test_debug_basic: $(TEST_DEBUG_BASIC)
test_trivial: $(TEST_TRIVIAL)
debug_trivial: $(DEBUG_TRIVIAL)
test_keyboard: $(TEST_KEYBOARD)

$(TARGET): $(OBJECTS) | $(BUILDDIR)
	$(CXX) $(PGO_FLAGS) $(OBJECTS) -o $@

# Profile-guided build: $(PGO_TARGET), alongside (not replacing) the normal
# binary.  Three steps, each a fresh build in its own object directory:
#   1. build an instrumented binary,
#   2. run it on the training scripts and the test suite to record a profile,
#   3. rebuild with that profile, so the compiler lays out and inlines the
#      interpreter around the paths that actually run hot.
# The object directory is absolute because gcc records the profile path at
# compile time and the training runs from the repo root.  Works with gcc and
# clang (clang additionally needs llvm-profdata to merge the raw profiles).
pgo:
	rm -rf $(PGO_OBJDIR) $(PGO_DIR)
	mkdir -p $(PGO_DIR)
	$(MAKE) PGO_MODE=gen OBJDIR=$(PGO_OBJDIR) TARGET=$(PGO_INSTR) $(PGO_INSTR)
	@echo "Training on: $(PGO_TRAIN)$(if $(filter 1,$(PGO_TEST)), and --test)"
	cd .. && for f in $(PGO_TRAIN); do $(PGO_INSTR) "$$f" >/dev/null || exit 1; done
ifeq ($(PGO_TEST),1)
	cd .. && $(PGO_INSTR) --test >/dev/null
endif
ifeq ($(CXX_IS_CLANG),1)
	$(LLVM_PROFDATA) merge -o $(PGO_DIR)/default.profdata $(PGO_DIR)/*.profraw
endif
	rm -f $(PGO_OBJDIR)/*.o
	$(MAKE) PGO_MODE=use OBJDIR=$(PGO_OBJDIR) TARGET=$(PGO_TARGET) $(PGO_TARGET)
	@echo "PGO build complete: $(PGO_TARGET)"

# Test program - only needs core objects, not generated ones
$(TEST_STRING_POOL): $(CORE_OBJECTS) $(OBJDIR)/core_test_string_pool_debug.o | $(BUILDDIR)
	$(CXX) $(CORE_OBJECTS) $(OBJDIR)/core_test_string_pool_debug.o -o $@

# Simple test program
$(TEST_SIMPLE): $(CORE_OBJECTS) $(OBJDIR)/core_test_simple.o | $(BUILDDIR)
	$(CXX) $(CORE_OBJECTS) $(OBJDIR)/core_test_simple.o -o $@

# Basic debug test program
$(TEST_DEBUG_BASIC): $(CORE_OBJECTS) $(OBJDIR)/core_test_debug_basic.o | $(BUILDDIR)
	$(CXX) $(CORE_OBJECTS) $(OBJDIR)/core_test_debug_basic.o -o $@

# Trivial test program
$(TEST_TRIVIAL): $(CORE_OBJECTS) $(OBJDIR)/core_test_trivial.o | $(BUILDDIR)
	$(CXX) $(CORE_OBJECTS) $(OBJDIR)/core_test_trivial.o -o $@

# Debug trivial test program
$(DEBUG_TRIVIAL): $(CORE_OBJECTS) $(OBJDIR)/core_debug_trivial.o | $(BUILDDIR)
	$(CXX) $(CORE_OBJECTS) $(OBJDIR)/core_debug_trivial.o -o $@

# Keyboard test program - self-contained, only needs the keyboard module
$(TEST_KEYBOARD): $(OBJDIR)/core_keyboard.o $(OBJDIR)/core_test_keyboard.o | $(BUILDDIR)
	$(CXX) $(OBJDIR)/core_keyboard.o $(OBJDIR)/core_test_keyboard.o -o $@

# Core C++ object files
$(OBJDIR)/core_%.o: $(COREDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Core C object files
$(OBJDIR)/core_%.o: $(COREDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Generated C++ object files
$(OBJDIR)/gen_%.o: $(GENDIR)/%.g.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# editline C object files (Unix/macOS only)
$(OBJDIR)/editline_%.o: $(EDITLINEDIR)/%.c | $(OBJDIR)
	$(CC) -std=gnu99 -Wall $(OPT_FLAGS) $(EDITLINE_CFLAGS) -c $< -o $@

# ASAN target
$(ASAN_TARGET): $(ASAN_OBJECTS) | $(BUILDDIR)
	$(CXX) $(ASAN_LDFLAGS) $(ASAN_OBJECTS) -o $@

# ASAN Core C++ object files
$(ASAN_OBJDIR)/core_%.o: $(COREDIR)/%.cpp | $(ASAN_OBJDIR)
	$(CXX) $(ASAN_CXXFLAGS) -c $< -o $@

# ASAN Core C object files
$(ASAN_OBJDIR)/core_%.o: $(COREDIR)/%.c | $(ASAN_OBJDIR)
	$(CC) $(ASAN_CFLAGS) -c $< -o $@

# ASAN Generated C++ object files
$(ASAN_OBJDIR)/gen_%.o: $(GENDIR)/%.g.cpp | $(ASAN_OBJDIR)
	$(CXX) $(ASAN_CXXFLAGS) -c $< -o $@

# ASAN editline C object files (Unix/macOS only)
$(ASAN_OBJDIR)/editline_%.o: $(EDITLINEDIR)/%.c | $(ASAN_OBJDIR)
	$(CC) -std=gnu99 -Wall -O0 -g -fsanitize=address $(EDITLINE_CFLAGS) -c $< -o $@

$(ASAN_OBJDIR):
	mkdir -p $(ASAN_OBJDIR)

# Create directories
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(BUILDDIR)

# Show build info
info:
	@echo "Core sources: $(CORE_SOURCES)"
	@echo "Generated sources: $(GEN_SOURCES)"
	@echo "Objects: $(OBJECTS)"
	@echo "Target: $(TARGET)"

# Include auto-generated dependency files (the - silently ignores missing files)
-include $(OBJECTS:.o=.d)
-include $(ASAN_OBJECTS:.o=.d)
