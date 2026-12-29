.DEFAULT_GOAL := check
.PHONY: build test test-generate test-core test-e2e test-l3 test-diff test-ddl test-determinism \
        check-samples check-verify check-cli check format format-check gen-externs

MAINT := ../../maint/SQL
CLI := ../../.lake/build/bin/leanfran
BIN := .lake/build/bin

build:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build -v leanfran
endif
	lake build -v LeanSqlTest sql-core-test sql-l3-gen leanfran-sql-dev sql-oracle sql-e2e-test sql-samples-oracle

test-core: build
	$(BIN)/sql-core-test

test-e2e: build
	lake env $(BIN)/sql-e2e-test

test-l3: build
	$(MAINT)/test-l3.sh

test-diff: build
	CLI="$(abspath $(CLI))" $(MAINT)/test-diff.sh

test-ddl: build
	$(MAINT)/test-ddl.sh

test-determinism: build
	CLI="$(abspath $(CLI))" $(MAINT)/test-determinism.sh

test-generate: test-e2e test-l3 test-diff test-determinism

test: test-core test-generate test-ddl

check-samples: build
	$(MAKE) -C samples SQL_CLI="$(abspath $(CLI)) --lang sql" test

check-verify: build
	$(MAKE) -C samples SQL_CLI="$(abspath $(CLI)) --lang sql" verify

check-cli: build
	CLI="$(abspath $(CLI))" $(MAINT)/test-reject.sh
	$(CLI) --lang sql module generate --help
	$(CLI) --lang sql --generator-version | grep -Fx 2

check: format-check test check-samples check-verify check-cli

format:

format-check:

gen-externs:
