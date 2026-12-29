export LEANFRAN_CLI := $(abspath ../../.lake/build/bin/leanfran)

VERIFY_TESTS := leanfran.verify-test leanfran.translate-test leanfran.translate-more-test leanfran.core-model-test leanfran.csimp-test leanfran.refused-test leanfran.inline-contract-test

# The tests of the workers. The last worker of a suite runs all the others, new ones included. Those of VERIFY_TESTS
# are whole namespaces: kaocha skips nothing in a namespace that --focus names.
CORE_1 := leanfran.embed-test/functions-with-verification-marks
CORE_2 := leanfran.embed-test/functions-and-blocks-that-use-each-other leanfran.embed-test/sync-reports-the-functions-that-have-no-model
CORE_3 := leanfran.embed-test/auto-sync-generates-the-blocks-that-need-no-functions leanfran.embed-test/functions-call-those-of-other-namespaces
VERIFY_1 := leanfran.csimp-test
VERIFY_2 := leanfran.refused-test

RUN_PARALLEL := ../../maint/run-parallel.sh --jobs 4
KAOCHA := ../../maint/Clojure/test-kaocha.sh
CORE_WORKERS := "$(KAOCHA) core-1 $(addprefix --focus ,$(CORE_1))" \
	"$(KAOCHA) core-2 $(addprefix --focus ,$(CORE_2))" \
	"$(KAOCHA) core-3 $(addprefix --focus ,$(CORE_3))" \
	"$(KAOCHA) core-4 $(addprefix --skip ,$(VERIFY_TESTS) $(CORE_1) $(CORE_2) $(CORE_3))"
CHECK_CORE_WORKERS := $(KAOCHA) --check --skip "$(VERIFY_TESTS)" core-1 core-2 core-3 core-4
VERIFY_WORKERS := "$(KAOCHA) verify-1 $(addprefix --focus ,$(VERIFY_1))" \
	"$(KAOCHA) verify-2 $(addprefix --focus ,$(VERIFY_2))" \
	"$(KAOCHA) verify-3 $(addprefix --focus ,$(filter-out $(VERIFY_1) $(VERIFY_2),$(VERIFY_TESTS)))"
CHECK_VERIFY_WORKERS := $(KAOCHA) --check --focus "$(VERIFY_TESTS)" verify-1 verify-2 verify-3

TEST_CSIMP := "../../maint/test-csimp.sh $(LEANFRAN_CLI) clojure"
VERIFY_SCRIPTS := "../../maint/test-isolation.sh $(LEANFRAN_CLI) clojure" \
	"../../maint/test-property-parity.sh $(LEANFRAN_CLI) clojure" \
	"../../maint/test-theorems.sh $(LEANFRAN_CLI) clojure" \
	"../../maint/test-numeric.sh $(LEANFRAN_CLI) clojure" \
	"../../maint/test-freshness.sh $(LEANFRAN_CLI) clojure"

# The JVMs of the tests are many and short: that of the CLI, which computes class paths, and those that it starts.
export CLJ_JVM_OPTS := -XX:TieredStopAtLevel=1 -XX:-UsePerfData
export JAVA_OPTS := $(CLJ_JVM_OPTS)

.PHONY: all
all: build

.PHONY: build
build:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	stdbuf -oL lake --dir ../.. build -v leanfran
endif

.PHONY: format
format:
	treefmt
	cljstyle fix src test resources samples cljs-test

.PHONY: format-check
format-check:
	treefmt --ci
	cljstyle check src test resources samples cljs-test

.PHONY: lint
lint:
	clj-kondo --lint src test resources samples/todo-cli/src samples/word-count/src samples/verified-clojure/src samples/sorted-search/src samples/typed-schemas/src samples/inventory/src samples/generic-search/src samples/portable/src samples/portable/test cljs-test

# Regenerate the code of the Lean blocks of the tests and the lock.
.PHONY: sync
sync: build
	$(LEANFRAN_CLI) --lang clojure check --dir test

# The classes of the library namespaces for the projects of the tests.
.PHONY: cli-classes
cli-classes:
	clojure -P -M:test
	../../maint/Clojure/compile-cli.sh

.PHONY: test
test: build cli-classes check-cljs
	$(LEANFRAN_CLI) --lang clojure status --dir test
	$(RUN_PARALLEL) $(CORE_WORKERS) "../../maint/Clojure/test-diff.sh"
	$(CHECK_CORE_WORKERS)

.PHONY: check-verify-tests
check-verify-tests: build cli-classes
	$(RUN_PARALLEL) $(VERIFY_WORKERS)
	$(CHECK_VERIFY_WORKERS)

.PHONY: check-verify-scripts
check-verify-scripts: build cli-classes
	$(RUN_PARALLEL) $(TEST_CSIMP) $(VERIFY_SCRIPTS)

# Both parts of the verification, which CI may run in separate lanes.
.PHONY: check-verify
check-verify: check-verify-tests check-verify-scripts

.PHONY: check-samples
check-samples: build
	$(MAKE) -C samples check
	test -z "$$(git status --porcelain --untracked-files=all -- samples)"

.PHONY: check-cli
check-cli: build
	../../maint/test-host.sh $(LEANFRAN_CLI) clojure

.PHONY: gen-externs externs-check
gen-externs externs-check:

.PHONY: test-generate
test-generate: build
	../../maint/test-generate.sh ../../.lake/build/bin/leanfran clojure

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
.PHONY: check-fast
check-fast: build format-check externs-check
	../../maint/Clojure/test-diff.sh

.PHONY: check
check: check-core check-verify

# test, test-generate and check-cli at the same time.
.PHONY: check-tests
check-tests: build cli-classes
	$(LEANFRAN_CLI) --lang clojure status --dir test
	$(RUN_PARALLEL) $(CORE_WORKERS) "../../maint/Clojure/test-diff.sh" \
	    "../../maint/test-generate.sh ../../.lake/build/bin/leanfran clojure" \
	    "../../maint/test-host.sh $(LEANFRAN_CLI) clojure"
	$(CHECK_CORE_WORKERS)

.PHONY: check-boundary
check-boundary: build
	bash ../../maint/Clojure/test-boundary.sh

.PHONY: check-core-tests
check-core-tests: format-check lint check-boundary check-tests check-cljs

.PHONY: check-cljs
check-cljs: build
	../../maint/Clojure/test-cljs.sh

.PHONY: check-core
check-core: check-core-tests check-samples

# The checks on the lowest JDK: those of check without the tools that do not depend on the JDK, and without
# test-csimp.sh, whose replaced functions leanfran.csimp-test also runs.
.PHONY: check-secondary
check-secondary: check-secondary-core check-secondary-verify

.PHONY: check-secondary-core
check-secondary-core: check-tests check-samples

.PHONY: check-secondary-verify
check-secondary-verify: build cli-classes
	$(RUN_PARALLEL) $(VERIFY_WORKERS) $(VERIFY_SCRIPTS)
	$(CHECK_VERIFY_WORKERS)

.PHONY: jar
jar:
	clojure -T:build jar

.PHONY: deploy
deploy:
	clojure -T:build deploy
