.DEFAULT_GOAL := test
.PHONY: test verify

LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
SYNTH := $(abspath ../../../maint/Verilog/synth.sh)
OUT := $(abspath ../test-out/samples)

# generate <sample> <module> <options> <output file>
generate = cd $(1) && lake build && \
	lake env "$(LEANFRAN_CLI)" --lang verilog module generate --module-name $(2) $(3) --output text --output-file "$(4)"

test:
	mkdir -p "$(OUT)"
	$(call generate,alu,Alu,--roots Alu.alu,$(OUT)/alu.v)
	$(call generate,traffic,Traffic,--sequential Traffic.controller,$(OUT)/traffic.v)
	set -e; for sample in alu traffic; do \
		verilator --binary --timing -j 2 -Wno-fatal --timescale 1ns/1ns --top-module testbench \
			--Mdir "$(OUT)/$$sample" "$$sample/testbench.v" "$(OUT)/$$sample.v" > "$(OUT)/$$sample.build.log" 2>&1 || \
			{ cat "$(OUT)/$$sample.build.log"; exit 1; }; \
		"$(OUT)/$$sample/Vtestbench" > "$(OUT)/$$sample.log"; \
		cat "$(OUT)/$$sample.log"; \
		grep -Fx "$$sample: passed" "$(OUT)/$$sample.log" > /dev/null; \
	done
	"$(SYNTH)" "$(OUT)/synth" "$(OUT)/alu.v" "$(OUT)/traffic.v"

# Lake checks the theorems of the samples, and the committed files are those that the generator writes.
verify:
	$(call generate,alu,Alu,--roots Alu.alu,generated/alu.v)
	$(call generate,traffic,Traffic,--sequential Traffic.controller,generated/traffic.v)
	git diff --exit-code -- alu/generated traffic/generated
