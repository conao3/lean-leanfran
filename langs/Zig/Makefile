include ../../maint/inputs.mk

.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build cli oracle test test-generate check-samples check-verify check-cli check \
        format format-check gen-externs externs-check gen-reserved reserved-check

MAINT := ../../maint/Zig
CLI := ../../.lake/build/bin/leanfran
export ZIG_GLOBAL_CACHE_DIR ?= $(abspath test-out/zig-global-cache)

# The sources that people write: the generated files and the fixture of the scanner keep their layout.
FORMATTED = build.zig build.zig.zon src cli \
        $(shell git ls-files -co --exclude-standard -- 'tests/*.zig' 'tests/*.zon' 'samples/*.zig' 'samples/*.zon' \
          | grep -v -e /_lean/ -e '^tests/cli/project/')

cli:
	mkdir -p "$(ZIG_GLOBAL_CACHE_DIR)" test-out
	zig build leanfran-cli --prefix "$(abspath test-out/cli-prefix)"
	cp test-out/cli-prefix/bin/leanfran-zig test-out/leanfran-zig

build: cli
	lake -d ../.. build leanfran
	lake build LeanZig LeanZig.Cli

oracle:
	lake build LeanZigTest zig-oracle

test-generate: build oracle
	$(MAINT)/test-diff.sh
	$(MAINT)/test-determinism.sh
	$(MAINT)/test-boundaries.sh
	$(MAINT)/test-limits.sh
	$(MAINT)/test-io.sh
	$(MAINT)/test-json.sh
	$(MAINT)/../test-generate.sh $(CLI) zig

test: test-generate
	zig build test
	zig build test -Doptimize=ReleaseSafe -Dleanfran_rc_check=true
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh
	$(MAINT)/test-testing.sh

check-samples: build
	$(MAKE) -C samples test

check-verify: build
	$(MAINT)/test-model.sh
	$(MAINT)/test-contracts.sh
	$(MAINT)/../test-isolation.sh $(CLI) zig
	$(MAINT)/../test-property-parity.sh $(CLI) zig
	$(MAINT)/../test-csimp.sh $(CLI) zig
	$(MAKE) -C samples verify

check-cli: build
	$(MAINT)/../test-host.sh $(CLI) zig
	$(MAINT)/test-scan.sh
	$(MAINT)/test-launch.sh
	$(MAINT)/../test-theorems.sh $(CLI) zig
	$(MAINT)/../test-freshness.sh $(CLI) zig
	$(CLI) --lang zig module generate --help
	$(CLI) --lang zig --generator-version | grep -Fx 1

check: format-check externs-check reserved-check test check-samples check-verify check-cli

format:
	zig fmt $(FORMATTED)

format-check:
	zig fmt --check $(FORMATTED)

gen-externs:
	$(MAINT)/gen-externs > LeanZig/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanZig/RuntimeExterns.lean test-out/RuntimeExterns.lean

gen-reserved:
	$(MAINT)/gen-reserved > LeanZig/Reserved.lean

reserved-check:
	mkdir -p test-out
	$(MAINT)/gen-reserved > test-out/Reserved.lean
	diff -u LeanZig/Reserved.lean test-out/Reserved.lean
