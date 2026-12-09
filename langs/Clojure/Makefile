export LEANFRAN_CLI := $(abspath ../../.lake/build/bin/leanfran)

VERIFY_TESTS := leanfran.verify-test leanfran.translate-test leanfran.translate-more-test leanfran.core-model-test leanfran.csimp-test leanfran.refused-test leanfran.inline-contract-test

.PHONY: all
all: build

.PHONY: build
build:
	lake --dir ../.. build leanfran

.PHONY: format
format:
	treefmt
	cljstyle fix src test resources samples

.PHONY: format-check
format-check:
	treefmt --ci
	cljstyle check src test resources samples

.PHONY: lint
lint:
	clj-kondo --lint src test resources samples/todo-cli/src samples/word-count/src samples/verified-clojure/src samples/sorted-search/src samples/typed-schemas/src samples/inventory/src samples/generic-search/src

# Regenerate the code of the Lean blocks of the tests and the lock.
.PHONY: sync
sync: build
	$(LEANFRAN_CLI) --lang clojure check --dir test

.PHONY: test
test: build
	$(LEANFRAN_CLI) --lang clojure status --dir test
	../../maint/Clojure/test-diff.sh
	clojure -M:test $(addprefix --skip ,$(VERIFY_TESTS))

.PHONY: check-verify-tests
check-verify-tests: build
	clojure -M:test $(addprefix --focus ,$(VERIFY_TESTS))

.PHONY: check-verify-scripts
check-verify-scripts: build
	@bash -euo pipefail -c '\
	  dir=$$(mktemp -d); trap "rm -rf \"$$dir\"" EXIT; \
	  scripts=(test-theorems.sh test-isolation.sh test-freshness.sh test-property-parity.sh test-csimp.sh); \
	  pids=(); \
	  for s in "$${scripts[@]}"; do \
	    ../../maint/"$$s" ../../.lake/build/bin/leanfran clojure >"$$dir/$$s.log" 2>&1 & \
	    pids+=("$$!"); \
	  done; \
	  status=0; \
	  for i in "$${!scripts[@]}"; do \
	    s="$${scripts[$$i]}"; \
	    if ! wait "$${pids[$$i]}"; then status=1; fi; \
	    cat "$$dir/$$s.log"; \
	  done; \
	  exit "$$status"'

.PHONY: check-verify
check-verify: check-verify-tests check-verify-scripts

.PHONY: check-samples
check-samples: build
	$(MAKE) -C samples status verify
	test -z "$$(git status --porcelain --untracked-files=all -- samples)"
	$(MAKE) -C samples test

.PHONY: check-cli
check-cli: build
	../../maint/test-host.sh $(LEANFRAN_CLI) clojure

.PHONY: gen-externs
gen-externs:

.PHONY: test-generate
test-generate: build
	../../maint/test-generate.sh ../../.lake/build/bin/leanfran clojure

.PHONY: check
check: check-core check-verify

.PHONY: check-core-tests
check-core-tests: format-check lint test test-generate check-cli

.PHONY: check-core
check-core: check-core-tests check-samples

.PHONY: jar
jar:
	clojure -T:build jar

.PHONY: deploy
deploy:
	clojure -T:build deploy
