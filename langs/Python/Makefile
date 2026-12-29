# Run the targets inside the dev shell: `nix develop ../..#python -c make check`.

.PHONY: build gen-externs externs-check check-fast test test-generate check-samples check-verify check-cli format format-check bench check check-secondary

# Several processes run the tests, so none keeps the cache of pytest. A new file belongs to the second group.
PYTEST := uv run pytest -q -p no:cacheprovider
HOST_TESTS := "$(PYTEST) tests/test_project.py" "$(PYTEST) --ignore=tests/test_project.py --ignore=tests/test_verify.py"

# tests/test_verify.py runs as two shards in separate processes with private temporary roots. Every test function is
# in exactly one shard, and each module-scoped fixture stays within one shard.
VERIFY_SHARD_1_TESTS := \
    test_check \
    test_proved_functions_replace_their_specs \
    test_status_marks_changed_functions \
    test_status_marks_the_functions_of_a_changed_block \
    test_wrong_proof_and_wrong_statement \
    test_untranslatable_function \
    test_property_checks \
    test_module_reports_multiple_counterexamples \
    test_property_failure \
    test_property_settings \
    test_property_runs_repeat_the_inputs_of_a_small_type \
    test_property_runs_count_the_accepted_inputs \
    test_strings \
    test_strings_of_characters_above_the_basic_plane
VERIFY_SHARD_2_TESTS := \
    test_large_constrained_input_limits_spec_for_loop \
    test_sometimes_counts_accepted_inputs \
    test_sometimes_reports_predicate_error \
    test_wide_shrink_limits_spec_on_intermediate_inputs \
    test_specs_that_take_too_many_steps_fail \
    test_function_hash_covers_the_models_of_its_types \
    test_ensures_labels \
    test_replaced_specs_in_any_import_order \
    test_replaced_specs_while_the_module_of_the_function_initializes \
    test_replaced_specs_of_a_module_that_fails_to_import \
    test_replaced_specs_convert_the_values \
    test_ambiguous_options_have_no_public_spec \
    test_functions_that_replace_no_spec \
    test_proved_operations \
    test_refused_operations \
    test_operations \
    test_boundary_values \
    test_large_numbers_of_fast_functions \
    test_lean_spec_that_never_finishes
VERIFY_SHARD = rm -rf test-out/tmp-verify-$(1) && mkdir -p test-out/tmp-verify-$(1) && \
    TMPDIR='$(abspath test-out/tmp-verify-$(1))' $(PYTEST)
VERIFY_TESTS = \
    "$(call VERIFY_SHARD,1) $(addprefix tests/test_verify.py::,$(VERIFY_SHARD_1_TESTS))" \
    "$(call VERIFY_SHARD,2) $(addprefix tests/test_verify.py::,$(VERIFY_SHARD_2_TESTS))"

# `make test` runs these groups. `check` and `check-secondary` run them at the same time as the scripts of `check-verify`.
TEST_GROUPS = $(HOST_TESTS)
VERIFY_GROUPS = $(VERIFY_TESTS)
check check-secondary: TEST_GROUPS =
check check-secondary: VERIFY_GROUPS = $(VERIFY_TESTS) $(HOST_TESTS)

build:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake --dir ../.. build leanfran
endif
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
	../../maint/run-parallel.sh $(VERIFY_GROUPS) $(CSIMP) \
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
