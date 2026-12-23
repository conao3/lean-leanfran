include ../../maint/inputs.mk

.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build cli test test-generate check-samples check-verify check-cli check \
        format format-check gen-externs

CLI := ../../.lake/build/bin/leanfran
export ZIG_GLOBAL_CACHE_DIR ?= $(abspath test-out/zig-global-cache)

cli:
	mkdir -p "$(ZIG_GLOBAL_CACHE_DIR)" test-out
	zig build leanfran-cli --prefix "$(abspath test-out/cli-prefix)"
	cp test-out/cli-prefix/bin/leanfran-zig test-out/leanfran-zig

build: cli
	lake -d ../.. build leanfran
	lake build LeanZig LeanZig.Cli

test-generate: build

test: test-generate
	zig build test

check-samples:
	$(MAKE) -C samples test

check-verify:

check-cli: build
	$(CLI) --lang zig --version
	$(CLI) --lang zig --generator-version | grep -Fx 1
	test-out/leanfran-zig --version

check: format-check test check-samples check-verify check-cli

format:
	zig fmt build.zig build.zig.zon src cli

format-check:
	zig fmt --check build.zig build.zig.zon src cli

gen-externs:
