.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build test test-generate check-samples check-verify check-cli check \
        format format-check gen-externs

MAINT := ../../maint/Verilog
CLI := ../../.lake/build/bin/leanfran

build:
	lake -d ../.. build leanfran
	lake build LeanVerilog LeanVerilog.Cli LeanVerilogTest verilog-oracle

test-generate: build
	$(MAINT)/test-diff.sh
	$(MAINT)/test-xz.sh
	$(MAINT)/test-determinism.sh

test: test-generate
	$(MAINT)/test-synth.sh

check-samples: build
	$(MAKE) -C samples test

check-verify: build
	$(MAKE) -C samples verify

check-cli: build
	$(MAINT)/test-reject.sh
	$(CLI) --lang verilog module generate --help
	$(CLI) --lang verilog --generator-version | grep -Fx 1

check: format-check test check-samples check-verify check-cli

format:

format-check:

gen-externs:
