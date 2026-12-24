LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
OUT := $(abspath ../test-out/samples)
export LEANFRAN_CLI
export LEANFRAN_ZIG_CLI := $(abspath ../test-out/leanfran-zig)
export ZIG_GLOBAL_CACHE_DIR ?= $(abspath ../test-out/zig-global-cache)

.PHONY: test verify
# The path of a Zig package is relative, and the copies are one directory deeper.
test:
	mkdir -p "$(OUT)" "$(ZIG_GLOBAL_CACHE_DIR)"
	set -e; for sample in sum-to pricing; do \
		rm -rf "$(OUT)/$$sample"; \
		cp -R "$$sample" "$(OUT)/"; \
		sed 's|\.path = "\.\./\.\."|.path = "../../.."|' "$$sample/build.zig.zon" >"$(OUT)/$$sample/build.zig.zon"; \
		(cd "$(OUT)/$$sample" && "$(LEANFRAN_CLI)" generate && zig build run); \
	done
	cd embed-range && zig build run
	cd verified-clamp && zig build run

verify:
	"$(LEANFRAN_CLI)" --lang zig check --dir embed-range --require proved
	"$(LEANFRAN_CLI)" --lang zig check --dir verified-clamp --require proved
