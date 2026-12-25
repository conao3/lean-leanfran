.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build test test-generate check-samples check-verify check-cli check check-fast \
        format format-check gen-externs externs-check oracle

MAINT := ../../maint/Swift
CLI := ../../.lake/build/bin/leanfran

.PHONY: cli
cli:
	swift build --product leanfran-swift -Xswiftc -warnings-as-errors
	mkdir -p test-out
	cp "$$(swift build --show-bin-path)/leanfran-swift" test-out/

build: cli
	lake -d ../.. build leanfran
	lake build LeanSwift LeanSwift.Cli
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

check-verify: build block-library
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

check: format-check externs-check test check-samples check-verify check-cli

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
