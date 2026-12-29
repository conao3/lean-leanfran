.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build test test-generate check-samples check-verify check-cli check check-fast \
        check-parallel check-serial format format-check gen-externs externs-check oracle

MAINT := ../../maint/Swift
CLI := ../../.lake/build/bin/leanfran

.PHONY: cli
cli:
	swift build --product leanfran-swift -Xswiftc -warnings-as-errors
	mkdir -p test-out
	cp "$$(swift build --show-bin-path)/leanfran-swift" test-out/

build: cli
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build leanfran
endif
	swift build -Xswiftc -warnings-as-errors

oracle:
	lake build LeanSwiftTest swift-oracle

test-generate: build oracle
	$(MAINT)/test-diff.sh
	$(MAINT)/test-determinism.sh
	$(MAINT)/test-boundaries.sh
	$(MAINT)/test-limits.sh
	$(MAINT)/../test-generate.sh $(CLI) swift

test: test-generate
	$(MAINT)/test-tasks.sh
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh

check-samples: build
	$(MAKE) -C samples test

# The scripts below link this library, so one build of it comes first. Other scripts compile the runtime with other flags.
.PHONY: block-library
block-library: cli
	$(MAINT)/build-block-library.sh

.PHONY: check-model-tester
check-model-tester: block-library
	swiftc -swift-version 6 -warnings-as-errors -I test-out/block -L test-out/block -lLeanfran \
	    Sources/LeanfranTesting/Testing.swift Tests/ModelTesterTests.swift -o test-out/model-tester
	LEANFRAN_RUNS=2 test-out/model-tester

check-verify: build block-library check-model-tester
	$(MAINT)/../run-parallel.sh \
	    "$(MAINT)/test-model.sh" \
	    "$(MAINT)/test-contracts.sh" \
	    "$(MAINT)/../test-csimp.sh $(CLI) swift" \
	    "$(MAINT)/../test-isolation.sh $(CLI) swift" \
	    "$(MAINT)/../test-property-parity.sh $(CLI) swift"
	$(MAKE) -C samples verify

check-cli: build
	$(MAINT)/../run-parallel.sh \
	    "$(MAINT)/../test-theorems.sh $(CLI) swift" \
	    "$(MAINT)/../test-numeric.sh $(CLI) swift" \
	    "$(MAINT)/../test-freshness.sh $(CLI) swift" \
	    "$(MAINT)/../test-host.sh $(CLI) swift"
	$(MAINT)/test-scan.sh
	$(MAINT)/test-launch.sh
	$(MAINT)/test-no-freshness.sh
	$(MAINT)/test-publish.sh
	$(CLI) --lang swift module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanSwift/Generate.lean)" && test -n "$$expected" && $(CLI) --lang swift --generator-version | grep -Fx "$$expected"

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check oracle
	$(MAINT)/test-diff.sh

# The untimed checks run at the same time after the compiler, the oracle and the block library are ready.
check-parallel: build oracle block-library check-model-tester
	$(MAINT)/../run-parallel.sh \
	    "$(MAINT)/test-diff.sh && $(MAINT)/test-determinism.sh && $(MAINT)/test-boundaries.sh && $(MAINT)/test-limits.sh && $(MAINT)/../test-generate.sh $(CLI) swift" \
	    "$(MAINT)/test-model.sh" \
	    "$(MAINT)/test-contracts.sh" \
	    "$(MAINT)/../test-csimp.sh $(CLI) swift" \
	    "$(MAINT)/../test-isolation.sh $(CLI) swift" \
	    "$(MAINT)/../test-property-parity.sh $(CLI) swift" \
	    "$(MAINT)/../test-theorems.sh $(CLI) swift" \
	    "$(MAINT)/../test-numeric.sh $(CLI) swift" \
	    "$(MAINT)/../test-freshness.sh $(CLI) swift" \
	    "$(MAINT)/../test-host.sh $(CLI) swift" \
	    "$(MAINT)/test-scan.sh" \
	    "$(MAINT)/test-launch.sh" \
	    "$(MAINT)/test-no-freshness.sh" \
	    "$(MAINT)/test-publish.sh"

# The timing checks and the samples need the files of the chain and run one after another.
check-serial: check-parallel
	$(MAINT)/test-tasks.sh
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh
	$(MAKE) -C samples test
	$(MAKE) -C samples verify
	$(CLI) --lang swift module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanSwift/Generate.lean)" && test -n "$$expected" && $(CLI) --lang swift --generator-version | grep -Fx "$$expected"

check: format-check externs-check check-serial

format:
	swift-format format -i -r Sources Tests

format-check:
	swift-format lint --strict -r Sources Tests

gen-externs:
	$(MAINT)/gen-externs > LeanSwift/RuntimeExterns.lean.tmp
	mv LeanSwift/RuntimeExterns.lean.tmp LeanSwift/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanSwift/RuntimeExterns.lean test-out/RuntimeExterns.lean
