.DEFAULT_GOAL := check
.PHONY: build test test-generate test-diff test-xz test-determinism test-synth \
        check-samples check-verify check-cli check format format-check gen-externs

MAINT := ../../maint/Verilog
CLI := ../../.lake/build/bin/leanfran

build:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build leanfran
endif
	lake build LeanVerilogTest verilog-oracle

test-diff test-xz test-determinism test-synth: build
	$(MAINT)/$@.sh

test-generate: test-diff test-xz test-determinism

test: test-generate test-synth

check-samples: build
	$(MAKE) -C samples test

check-verify: build
	$(MAKE) -C samples verify

check-cli: build
	$(MAINT)/test-reject.sh
	$(CLI) --lang verilog module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanVerilog/Cli.lean)" && test -n "$$expected" && $(CLI) --lang verilog --generator-version | grep -Fx "$$expected"

check: format-check test check-samples check-verify check-cli

format:

format-check:

gen-externs:
