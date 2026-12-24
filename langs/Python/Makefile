# Run the targets inside the dev shell: `nix develop ../..#python -c make check`.

.PHONY: build gen-externs externs-check check-fast test test-generate check-samples check-verify check-cli format format-check bench check check-secondary

build:
	lake --dir ../.. build leanfran
	lake build oracle oracle-io oracle-json oracle-bench LeanPythonTest
	uv sync -q

gen-externs:
	uv run python ../../maint/Python/gen_externs.py > LeanPython/RuntimeExterns.lean.tmp
	mv LeanPython/RuntimeExterns.lean.tmp LeanPython/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	uv run python ../../maint/Python/gen_externs.py > test-out/RuntimeExterns.lean
	diff -u LeanPython/RuntimeExterns.lean test-out/RuntimeExterns.lean

test: build
	../../maint/Python/test-diff.sh
	uv run pytest -q --ignore=tests/test_verify.py

check-verify: build
	uv run pytest -q tests/test_verify.py
	../../maint/run-parallel.sh \
	    "../../maint/test-csimp.sh ../../.lake/build/bin/leanfran python" \
	    "../../maint/test-isolation.sh ../../.lake/build/bin/leanfran python" \
	    "../../maint/test-property-parity.sh ../../.lake/build/bin/leanfran python" \
	    "../../maint/test-theorems.sh ../../.lake/build/bin/leanfran python" \
	    "../../maint/test-numeric.sh ../../.lake/build/bin/leanfran python" \
	    "../../maint/test-freshness.sh ../../.lake/build/bin/leanfran python"

test-generate: build
	../../maint/test-generate.sh ../../.lake/build/bin/leanfran python

check-cli: build
	../../maint/test-host.sh ../../.lake/build/bin/leanfran python

# Check the committed samples with status, then sync, run and compare every sample.
check-samples: build
	../../maint/Python/test-samples.sh

format:
	treefmt

format-check:
	treefmt --ci

bench: build
	uv run python samples/bench/bench.py

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check
	../../maint/Python/test-diff.sh

check: format-check externs-check test check-verify check-samples test-generate check-cli

check-secondary: externs-check test check-verify check-samples test-generate check-cli
