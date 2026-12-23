.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build pub test test-generate check-samples check-verify check-cli check format format-check \
        gen-externs externs-check oracle

MAINT := ../../maint/Dart
CLI := ../../.lake/build/bin/leanfran
# The subcommands of dart write settings and packages below these directories.
export HOME := $(CURDIR)/test-out/home
export PUB_CACHE := $(CURDIR)/test-out/pub-cache
DART := dart --suppress-analytics

build: pub
	lake -d ../.. build leanfran
	lake build LeanDart LeanDart.Cli
	lake env lean lean/LeanDartLib/Dart.lean

pub:
	mkdir -p "$(HOME)" "$(PUB_CACHE)"
	$(DART) pub get --offline --no-example

oracle: build
	lake build LeanDartTest dart-oracle

test: test-generate
	$(DART) analyze --fatal-infos bin lib test
	dart test/sha256_test.dart
	dart test/utf8_test.dart
	dart test/json_test.dart
	dart test/scan_test.dart
	dart --enable-asserts test/codec_test.dart
	dart --enable-asserts test/rt_test.dart
	bash $(MAINT)/test-scan.sh

# The scripts are independent of each other, so they run at the same time. test-complexity.sh measures time, so it runs alone.
GENERATE_TESTS := diff determinism depth boundaries consumer bypass

test-generate: externs-check oracle
	mkdir -p test-out
	@pids=; for t in $(GENERATE_TESTS); do \
	  bash $(MAINT)/test-$$t.sh > test-out/test-$$t.log 2>&1 & pids="$$pids $$!"; \
	done; \
	status=0; for pid in $$pids; do wait $$pid || status=1; done; \
	for t in $(GENERATE_TESTS); do cat test-out/test-$$t.log; done; \
	exit $$status
	bash $(MAINT)/test-complexity.sh
	bash ../../maint/test-generate.sh "$(abspath $(CLI))" dart

check-samples: build
	$(MAKE) -C samples test

check-verify: build

check-cli: build
	bash -euc 'cli_expect_name=check-cli; source ../../maint/cli-expect/lib.sh; \
	    cli_expect_run ../../maint/cli-expect/dart.txt leanfran "$(abspath $(CLI))" --lang dart; \
	    echo "check-cli: $$cli_expect_count checks, $$cli_expect_failures failed"; test "$$cli_expect_failures" = 0'
	bash ../../maint/test-host.sh "$(abspath $(CLI))" dart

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
