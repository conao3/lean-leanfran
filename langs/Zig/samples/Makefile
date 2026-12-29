LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
OUT := $(abspath ../test-out/samples)
export LEANFRAN_CLI
export LEANFRAN_ZIG_CLI := $(abspath ../test-out/leanfran-zig)
export ZIG_GLOBAL_CACHE_DIR ?= $(abspath ../test-out/zig-global-cache)

.PHONY: test verify
# The path of a Zig package is relative, and the copies are one directory deeper.
test:
	mkdir -p "$(OUT)" "$(ZIG_GLOBAL_CACHE_DIR)"
	set -e; for sample in sum-to pricing embed-range verified-clamp; do \
		rm -rf "$(OUT)/$$sample"; \
		cp -R "$$sample" "$(OUT)/"; \
		sed 's|\.path = "\.\./\.\."|.path = "../../.."|' "$$sample/build.zig.zon" >"$(OUT)/$$sample/build.zig.zon"; \
	done
	cd "$(OUT)/sum-to" && "$(LEANFRAN_CLI)" generate && zig build run
	cd "$(OUT)/pricing" && "$(LEANFRAN_CLI)" generate && zig build run
	grep -Fxq '/// An order line with a positive quantity.' $(OUT)/pricing/src/generated/*.zig
	grep -Fxq '/// Sum the line totals in cents.' $(OUT)/pricing/src/generated/*.zig
	grep -Fxq '/// An empty order costs zero.' $(OUT)/pricing/src/generated/*.zig
	cd "$(OUT)/embed-range" && zig build run
	cd "$(OUT)/verified-clamp" && zig build run

verify:
	"$(LEANFRAN_CLI)" --lang zig check --dir embed-range --require proved
	"$(LEANFRAN_CLI)" --lang zig check --dir verified-clamp --require proved
	git diff --exit-code -- embed-range verified-clamp
	test -z "$$(git ls-files --others --exclude-standard -- embed-range verified-clamp)"
