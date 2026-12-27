.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build pub test test-generate test-embed check-samples check-verify check-cli test-publish test-publish-script check check-fast format format-check \
        gen-externs externs-check oracle

MAINT := ../../maint/Dart
CLI := ../../.lake/build/bin/leanfran
# The subcommands of dart write settings and packages below these directories.
export HOME := $(CURDIR)/test-out/home
export PUB_CACHE := $(CURDIR)/test-out/pub-cache
DART := dart --suppress-analytics

include ../../maint/inputs.mk

build: pub
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build leanfran
endif
	lake env lean lean/LeanDartLib/Dart.lean

pub: .dart_tool/package_config.json

.dart_tool/package_config.json: pubspec.yaml
	mkdir -p "$(HOME)" "$(PUB_CACHE)"
	$(DART) pub get --offline --no-example

# The CLI without the compilation of its sources at every start, for the scripts that run it many times. The other
# scripts and the samples run bin/leanfran.dart.
DILL := test-out/leanfran.dill
DILL_SOURCES := $(shell find bin lib -name '*.dart' | LC_ALL=C sort)

test-out/dill-inputs: FORCE
	$(call write-inputs,command -v dart; $(DART) --version; printf '%s\n' $(DILL_SOURCES))

$(DILL): test-out/dill-inputs $(DILL_SOURCES) .dart_tool/package_config.json Makefile
	$(DART) compile kernel bin/leanfran.dart -o $@

oracle: build
	lake build LeanDartTest dart-oracle

test: test-generate test-embed
	$(DART) analyze --fatal-infos bin lib test
	dart test/sha256_test.dart
	dart test/utf8_test.dart
	dart test/json_test.dart
	dart test/scan_test.dart
	dart test/translate_test.dart
	dart --enable-asserts test/model_tester_test.dart
	dart --enable-asserts test/codec_test.dart
	dart --enable-asserts test/rt_test.dart
	bash $(MAINT)/test-scan.sh

# test-complexity.sh measures time, so it runs alone.
GENERATE_TESTS := diff determinism depth boundaries consumer bypass

test-generate: externs-check oracle
	../../maint/run-parallel.sh $(foreach t,$(GENERATE_TESTS),"bash $(MAINT)/test-$(t).sh")
	bash $(MAINT)/test-complexity.sh
	bash ../../maint/test-generate.sh "$(abspath $(CLI))" dart

test-embed: build
	../../maint/run-parallel.sh \
	    "bash $(MAINT)/test-launch.sh $(abspath $(CLI))" \
	    "bash $(MAINT)/test-freshness.sh $(abspath $(CLI))" \
	    "bash ../../maint/test-theorems.sh $(abspath $(CLI)) dart" \
	    "bash ../../maint/test-numeric.sh $(abspath $(CLI)) dart" \
	    "bash ../../maint/test-freshness.sh $(abspath $(CLI)) dart"

check-samples: build
	$(MAKE) -C samples test

check-verify: build $(DILL)
	$(MAKE) -C samples verify
	../../maint/run-parallel.sh \
	    "bash $(MAINT)/test-model.sh" \
	    "bash $(MAINT)/test-closed.sh" \
	    "LEANFRAN_DART_CLI=$(abspath $(DILL)) bash $(MAINT)/test-contracts.sh $(abspath $(CLI))" \
	    "LEANFRAN_DART_CLI=$(abspath $(DILL)) bash ../../maint/test-csimp.sh $(abspath $(CLI)) dart" \
	    "bash ../../maint/test-isolation.sh $(abspath $(CLI)) dart" \
	    "bash ../../maint/test-property-parity.sh $(abspath $(CLI)) dart"

check-cli: build test-publish test-publish-script
	bash -euc 'cli_expect_name=check-cli; source ../../maint/cli-expect/lib.sh; \
	    cli_expect_run ../../maint/cli-expect/dart.txt leanfran "$(abspath $(CLI))" --lang dart; \
	    echo "check-cli: $$cli_expect_count checks, $$cli_expect_failures failed"; test "$$cli_expect_failures" = 0'
	bash ../../maint/test-host.sh "$(abspath $(CLI))" dart

test-publish: build
	bash $(MAINT)/test-publish.sh "$(abspath $(CLI))"

test-publish-script:
	bash $(MAINT)/test-publish-script.sh

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check oracle
	bash $(MAINT)/test-diff.sh

check: format-check test check-samples check-verify check-cli

format: pub
	$(DART) format bin lib test

format-check: pub
	$(DART) format --output=none --set-exit-if-changed bin lib test

gen-externs:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	cp test-out/RuntimeExterns.lean LeanDart/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanDart/RuntimeExterns.lean test-out/RuntimeExterns.lean
