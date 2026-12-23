.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build pub test test-generate check-samples check-verify check-cli check format format-check gen-externs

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

test: build
	lake build LeanDartTest
	$(DART) analyze --fatal-infos bin lib test
	dart test/sha256_test.dart
	dart test/utf8_test.dart
	dart test/json_test.dart
	dart test/scan_test.dart
	bash ../../maint/Dart/test-scan.sh

test-generate: build

check-samples: build
	$(MAKE) -C samples test

check-verify: build

check-cli: build
	bash -euc 'cli_expect_name=check-cli; source ../../maint/cli-expect/lib.sh; \
	    cli_expect_run ../../maint/cli-expect/dart.txt leanfran "$(abspath $(CLI))" --lang dart; \
	    echo "check-cli: $$cli_expect_count checks, $$cli_expect_failures failed"; test "$$cli_expect_failures" = 0'
	bash ../../maint/test-host.sh "$(abspath $(CLI))" dart

check: format-check test test-generate check-samples check-verify check-cli

format: pub
	$(DART) format bin lib test

format-check: pub
	$(DART) format --output=none --set-exit-if-changed bin lib test

# The runtime has no externs yet, so LeanDart/RuntimeExterns.lean is an empty list.
gen-externs: build
