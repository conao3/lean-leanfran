.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build pub test test-generate test-embed check-samples check-verify check-cli test-publish test-publish-script check format format-check \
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

pub: .dart_tool/package_config.json

.dart_tool/package_config.json: pubspec.yaml
	mkdir -p "$(HOME)" "$(PUB_CACHE)"
	$(DART) pub get --offline --no-example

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

# The scripts work in directories of their own, so they run at the same time.
test-embed: build
	mkdir -p test-out
	@pids=; \
	run() { log=$$1; shift; bash "$$@" > test-out/$$log.log 2>&1 & pids="$$pids $$!"; }; \
	run test-launch $(MAINT)/test-launch.sh "$(abspath $(CLI))"; \
	run test-freshness $(MAINT)/test-freshness.sh "$(abspath $(CLI))"; \
	run test-theorems ../../maint/test-theorems.sh "$(abspath $(CLI))" dart; \
	run test-freshness-shared ../../maint/test-freshness.sh "$(abspath $(CLI))" dart; \
	status=0; for pid in $$pids; do wait $$pid || status=1; done; \
	cat test-out/test-launch.log test-out/test-freshness.log test-out/test-theorems.log test-out/test-freshness-shared.log; \
	exit $$status

check-samples: build
	$(MAKE) -C samples test

# The scripts work in directories of their own, so they run at the same time.
check-verify: build
	$(MAKE) -C samples verify
	mkdir -p test-out
	@pids=; \
	run() { log=$$1; shift; bash "$$@" > test-out/$$log.log 2>&1 & pids="$$pids $$!"; }; \
	run test-model $(MAINT)/test-model.sh; \
	run test-closed $(MAINT)/test-closed.sh; \
	run test-contracts $(MAINT)/test-contracts.sh "$(abspath $(CLI))"; \
	run test-isolation ../../maint/test-isolation.sh "$(abspath $(CLI))" dart; \
	run test-csimp ../../maint/test-csimp.sh "$(abspath $(CLI))" dart; \
	run test-property-parity ../../maint/test-property-parity.sh "$(abspath $(CLI))" dart; \
	status=0; for pid in $$pids; do wait $$pid || status=1; done; \
	cat test-out/test-model.log test-out/test-closed.log test-out/test-contracts.log test-out/test-isolation.log \
	  test-out/test-csimp.log test-out/test-property-parity.log; \
	exit $$status

check-cli: build test-publish test-publish-script
	bash -euc 'cli_expect_name=check-cli; source ../../maint/cli-expect/lib.sh; \
	    cli_expect_run ../../maint/cli-expect/dart.txt leanfran "$(abspath $(CLI))" --lang dart; \
	    echo "check-cli: $$cli_expect_count checks, $$cli_expect_failures failed"; test "$$cli_expect_failures" = 0'
	bash ../../maint/test-host.sh "$(abspath $(CLI))" dart

test-publish: build
	bash $(MAINT)/test-publish.sh "$(abspath $(CLI))"

test-publish-script:
	bash $(MAINT)/test-publish-script.sh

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
