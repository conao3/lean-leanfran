# Run the targets inside the dev shell: `nix develop ../..#python -c make check`.

.PHONY: build gen-externs externs-check check-fast test test-generate check-samples check-verify check-cli format format-check bench check check-secondary

# Several processes run the tests, so none keeps the cache of pytest. A new file belongs to the second group.
PYTEST := uv run pytest -q -p no:cacheprovider
HOST_TESTS := "$(PYTEST) tests/test_project.py" "$(PYTEST) --ignore=tests/test_project.py --ignore=tests/test_verify.py"

# `make test` runs these groups. `check` and `check-secondary` run them at the same time as the scripts of `check-verify`.
TEST_GROUPS = $(HOST_TESTS)
check check-secondary: TEST_GROUPS =
check check-secondary: VERIFY_GROUPS = $(HOST_TESTS)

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
	$(if $(TEST_GROUPS),../../maint/run-parallel.sh $(TEST_GROUPS))

# The first version compares the replaced definitions in a new project. The other version runs them in the samples
# whose lock lists functions that replace their specs.
CSIMP = "../../maint/test-csimp.sh ../../.lake/build/bin/leanfran python"
check-secondary: CSIMP =

check-verify: build
	../../maint/run-parallel.sh "$(PYTEST) tests/test_verify.py" $(VERIFY_GROUPS) $(CSIMP) \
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
