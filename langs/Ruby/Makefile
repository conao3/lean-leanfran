.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build test test-generate check-samples check-verify check-cli check check-fast check-secondary \
        format format-check gen-externs externs-check oracle gem

MAINT := ../../maint/Ruby
CLI := ../../.lake/build/bin/leanfran
HANDWRITTEN := lib test $(MAINT)/gen-externs

build:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build leanfran
endif

oracle:
	lake build LeanRubyTest ruby-oracle

test: build oracle
	$(MAINT)/test-diff.sh
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh
	$(MAINT)/test-determinism.sh
	$(MAINT)/test-boundaries.sh
	$(MAINT)/test-limits.sh

test-generate: build
	../../maint/test-generate.sh $(CLI) ruby

check-samples: build
	$(MAKE) -C samples test

check-verify: build
	ruby -Ilib test/model_tester.rb
	$(MAINT)/test-model.sh
	$(MAINT)/test-contracts.sh
	../../maint/run-parallel.sh \
	    "../../maint/test-csimp.sh $(CLI) ruby" \
	    "../../maint/test-isolation.sh $(CLI) ruby" \
	    "../../maint/test-property-parity.sh $(CLI) ruby" \
	    "../../maint/test-theorems.sh $(CLI) ruby" \
	    "../../maint/test-numeric.sh $(CLI) ruby" \
	    "../../maint/test-freshness.sh $(CLI) ruby" \
	    "../../maint/test-host.sh $(CLI) ruby"
	ruby -Ilib $(MAINT)/test-scan.rb
	$(MAINT)/test-launch.sh $(CLI)
	$(MAKE) -C samples verify

check-cli: build
	$(CLI) --lang ruby module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanRuby/Generate.lean)" && test -n "$$expected" && $(CLI) --lang ruby --generator-version | grep -Fx "$$expected"
	$(MAINT)/test-gem.sh $(CLI)

gem:
	$(MAINT)/build-gem.sh

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check oracle
	$(MAINT)/test-diff.sh

check: format-check externs-check test test-generate check-samples check-verify check-cli

check-secondary: externs-check test test-generate check-samples check-verify check-cli

format:
	rubocop -a $(HANDWRITTEN)

format-check:
	rubocop $(HANDWRITTEN)

gen-externs:
	$(MAINT)/gen-externs > LeanRuby/RuntimeExterns.lean.tmp
	mv LeanRuby/RuntimeExterns.lean.tmp LeanRuby/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanRuby/RuntimeExterns.lean test-out/RuntimeExterns.lean
