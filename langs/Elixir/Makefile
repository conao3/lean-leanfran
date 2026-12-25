.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build test test-generate check-samples check-verify check-cli check check-fast check-secondary \
        format format-check gen-externs externs-check oracle

# The number of commands that maint/run-parallel.sh runs at a time.
JOBS ?= $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)
export JOBS

MAINT := ../../maint/Elixir
CLI := ../../.lake/build/bin/leanfran

build:
	mix compile --warnings-as-errors
	lake -d ../.. build leanfran
	lake env lean lib/leanfran/lean/LeanElixirLib/Elixir.lean

oracle:
	lake build LeanElixirTest elixir-oracle

test: build oracle
	mix test --warnings-as-errors
	$(MAINT)/test-diff.sh
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh
	$(MAINT)/test-determinism.sh
	$(MAINT)/test-limits.sh

test-generate: build

check-samples: build
	$(MAKE) -C samples -j4 test

check-verify: build

check-cli: build
	$(CLI) --lang elixir module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanElixir/Generate.lean)" && test -n "$$expected" && $(CLI) --lang elixir --generator-version | grep -Fx "$$expected"

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check oracle
	$(MAINT)/test-diff.sh

CHECK_TARGETS := externs-check test test-generate check-samples check-verify check-cli

check: format-check $(CHECK_TARGETS)

check-secondary: $(CHECK_TARGETS)

format:
	mix format
	$(MAKE) -C samples format

format-check:
	mix format --check-formatted
	$(MAKE) -C samples format-check

gen-externs: build
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	cp test-out/RuntimeExterns.lean LeanElixir/RuntimeExterns.lean

externs-check: build
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanElixir/RuntimeExterns.lean test-out/RuntimeExterns.lean

# Each file adds prerequisites to the targets above for one part of the backend.
-include mk/types.mk mk/embed.mk mk/model.mk mk/publish.mk
