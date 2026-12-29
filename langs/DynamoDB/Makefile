.DEFAULT_GOAL := check
.PHONY: build test test-generate test-core test-diff test-determinism check-samples check-verify check-cli check \
        format format-check gen-externs

MAINT := ../../maint/DynamoDB
CLI := $(abspath ../../.lake/build/bin/leanfran)
BIN := .lake/build/bin

build:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	stdbuf -oL lake -d ../.. build -v leanfran
endif
	stdbuf -oL lake build -v LeanDynamoTest leanfran-dynamodb-dev dynamodb-core-test dynamodb-oracle dynamodb-samples-oracle

test-core: build
	$(BIN)/dynamodb-core-test

test-diff: build
	CLI="$(CLI)" $(MAINT)/test-diff.sh

test-determinism: build
	CLI="$(CLI)" $(MAINT)/test-determinism.sh

test-generate: test-diff test-determinism

test: test-core test-generate

check-samples: build
	$(MAKE) -C samples DYNAMODB_CLI="$(CLI) --lang dynamodb" test

check-verify: build
	$(MAKE) -C samples DYNAMODB_CLI="$(CLI) --lang dynamodb" verify

check-cli: build
	CLI="$(CLI)" $(MAINT)/test-reject.sh
	$(CLI) --lang dynamodb module generate --help
	$(CLI) --lang dynamodb --generator-version | grep -Fx 2

check: format-check test check-samples check-verify check-cli

format:

format-check:

gen-externs:
