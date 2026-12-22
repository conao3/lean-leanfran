.DEFAULT_GOAL := test
.PHONY: test verify

LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
MAINT := $(abspath ../../../maint/Verilog)
OUT := $(abspath ../test-out/samples)
SUMMARIES := $(OUT)/alu.json $(OUT)/traffic.json $(OUT)/counter.json

# generate <sample> <module> <options> <output file> <summary>
generate = cd $(1) && lake build && \
	lake env "$(LEANFRAN_CLI)" --lang verilog module generate --module-name $(2) $(3) --output-file "$(4)" > "$(5)"
ALU := --roots Alu.alu
TRAFFIC := --sequential Traffic.controller --init Traffic.start
COUNTER := --sequential Counter.counter --init Counter.start

# The testbenches show how to use the modules. The other checks are those of the test definitions of the backend.
test:
	mkdir -p "$(OUT)"
	$(call generate,alu,Alu,$(ALU),$(OUT)/alu.v,$(OUT)/alu.json)
	$(call generate,traffic,Traffic,$(TRAFFIC),$(OUT)/traffic.v,$(OUT)/traffic.json)
	$(call generate,counter,Counter,$(COUNTER),$(OUT)/counter.v,$(OUT)/counter.json)
	set -e; for sample in alu traffic counter; do \
		iverilog -g2001 -Wall -Wno-timescale -s testbench -o "$(OUT)/$$sample.vvp" "$$sample/testbench.v" "$(OUT)/$$sample.v"; \
		vvp -n "$(OUT)/$$sample.vvp" > "$(OUT)/$$sample.log"; \
		cat "$(OUT)/$$sample.log"; \
		grep -Fx "$$sample: passed" "$(OUT)/$$sample.log" > /dev/null; \
	done
	lake -d .. build verilog-samples-oracle
	../.lake/build/bin/verilog-samples-oracle 20000 > "$(OUT)/expected"
	"$(MAINT)/simulate.sh" verilator "$(OUT)/verilator" "$(OUT)/expected" $(SUMMARIES)
	"$(MAINT)/simulate.sh" icarus "$(OUT)/icarus" "$(OUT)/expected" $(SUMMARIES)
	"$(MAINT)/synth.sh" "$(OUT)/synth" "$(MAINT)/limits/samples.txt" "$(OUT)/alu.v" "$(OUT)/traffic.v" "$(OUT)/counter.v"

# Lake checks the theorems of the samples, and the committed files are those that the generator writes.
verify:
	mkdir -p "$(OUT)"
	$(call generate,alu,Alu,$(ALU),generated/alu.v,$(OUT)/alu.verify.json)
	$(call generate,traffic,Traffic,$(TRAFFIC),generated/traffic.v,$(OUT)/traffic.verify.json)
	$(call generate,counter,Counter,$(COUNTER),generated/counter.v,$(OUT)/counter.verify.json)
	git diff --exit-code -- alu/generated traffic/generated counter/generated
	test -z "$$(git ls-files --others --exclude-standard -- alu/generated traffic/generated counter/generated)"
