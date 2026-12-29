include ../../maint/inputs.mk

.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build cli oracle test test-generate check-samples check-verify check-cli check check-fast \
        format format-check gen-externs externs-check gen-reserved reserved-check

MAINT := ../../maint/Zig
CLI := ../../.lake/build/bin/leanfran
export ZIG_GLOBAL_CACHE_DIR ?= $(abspath test-out/zig-global-cache)

# The sources that people write: the generated files and the fixture of the scanner keep their layout.
FORMATTED = build.zig build.zig.zon src cli \
        $(shell git ls-files -co --exclude-standard -- 'tests/*.zig' 'tests/*.zon' 'samples/*.zig' 'samples/*.zon' \
          | grep -v -e /_lean/ -e '^tests/cli/project/')

CLI_BIN := test-out/leanfran-zig
CLI_SOURCES := build.zig build.zig.zon src/version.zig $(shell find cli -name '*.zig' | LC_ALL=C sort)

test-out/cli-inputs: FORCE
	$(call write-inputs,command -v zig; zig version; printf '%s\n' $(CLI_SOURCES))

cli: $(CLI_BIN)

$(CLI_BIN): test-out/cli-inputs $(CLI_SOURCES) Makefile
	mkdir -p "$(ZIG_GLOBAL_CACHE_DIR)" test-out
	zig build leanfran-cli --prefix "$(abspath test-out/cli-prefix)"
	cp test-out/cli-prefix/bin/leanfran-zig $(CLI_BIN)

build: cli
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build leanfran
endif

oracle:
	stdbuf -oL lake build -v LeanZigTest zig-oracle

test-generate: build oracle
	$(MAINT)/../run-parallel.sh \
	    "$(MAINT)/test-diff.sh" \
	    "$(MAINT)/test-boundaries.sh" \
	    "$(MAINT)/../test-generate.sh $(CLI) zig" \
	    "$(MAINT)/test-io.sh" \
	    "$(MAINT)/test-json.sh" \
	    "$(MAINT)/test-determinism.sh" \
	    "$(MAINT)/test-limits.sh"

test: test-generate
	zig build test
	zig build test -Doptimize=ReleaseSafe -Dleanfran_rc_check=true
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh
	$(MAINT)/test-testing.sh

check-samples: build
	$(MAKE) -C samples test

# test-model.sh uses system calls of Linux.
MODEL := $(if $(filter Linux,$(shell uname -s)),"$(MAINT)/test-model.sh")

check-verify: build
	$(MAINT)/../run-parallel.sh $(MODEL) \
	    "$(MAINT)/test-contracts.sh" \
	    "$(MAINT)/../test-csimp.sh $(CLI) zig" \
	    "$(MAINT)/../test-isolation.sh $(CLI) zig" \
	    "$(MAINT)/../test-property-parity.sh $(CLI) zig"
	$(MAKE) -C samples verify

check-cli: build
	$(MAINT)/../run-parallel.sh \
	    "$(MAINT)/../test-theorems.sh $(CLI) zig" \
	    "$(MAINT)/../test-numeric.sh $(CLI) zig" \
	    "$(MAINT)/../test-freshness.sh $(CLI) zig" \
	    "$(MAINT)/../test-host.sh $(CLI) zig"
	$(MAINT)/test-scan.sh
	$(MAINT)/test-launch.sh
	$(MAINT)/test-publish.sh
	$(CLI) --lang zig module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanZig/Generate.lean)" && test -n "$$expected" && $(CLI) --lang zig --generator-version | grep -Fx "$$expected"

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check reserved-check oracle
	$(MAINT)/test-diff.sh

check: format-check externs-check reserved-check test check-samples check-verify check-cli

format:
	zig fmt $(FORMATTED)

format-check:
	zig fmt --check $(FORMATTED)

gen-externs:
	$(MAINT)/gen-externs > LeanZig/RuntimeExterns.lean.tmp
	mv LeanZig/RuntimeExterns.lean.tmp LeanZig/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanZig/RuntimeExterns.lean test-out/RuntimeExterns.lean

gen-reserved:
	$(MAINT)/gen-reserved > LeanZig/Reserved.lean.tmp
	mv LeanZig/Reserved.lean.tmp LeanZig/Reserved.lean

reserved-check:
	mkdir -p test-out
	$(MAINT)/gen-reserved > test-out/Reserved.lean
	diff -u LeanZig/Reserved.lean test-out/Reserved.lean
