.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build test test-generate check-samples check-verify check-cli check \
        format format-check gen-externs externs-check oracle

export DOTNET_NOLOGO := 1
export DOTNET_CLI_TELEMETRY_OPTOUT := 1
export DOTNET_SKIP_FIRST_TIME_EXPERIENCE := 1

MAINT := ../../maint/CSharp
CLI := ../../.lake/build/bin/leanfran
SOURCES := src tests

build:
	lake -d ../.. build leanfran
	lake build LeanCSharp LeanCSharp.Cli
	$(MAINT)/build.sh src/Leanfran

oracle:
	lake build LeanCSharpTest csharp-oracle

test-generate: build oracle
	$(MAINT)/test-diff.sh
	$(MAINT)/test-determinism.sh
	$(MAINT)/test-boundaries.sh
	$(MAINT)/test-limits.sh
	$(MAINT)/../test-generate.sh $(CLI) csharp

test: test-generate
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh

check-samples:
	$(MAKE) -C samples test

check-verify:
	$(MAKE) -C samples verify

check-cli: build
	$(CLI) --lang csharp module generate --help
	$(CLI) --lang csharp --generator-version | grep -Fx 1

check: format-check externs-check test check-samples check-verify check-cli

# Folder mode reads the handwritten files without a restore or a build.
format:
	set -e; for dir in $(SOURCES); do dotnet format whitespace $$dir --folder; done

format-check:
	set -e; for dir in $(SOURCES); do dotnet format whitespace $$dir --folder --verify-no-changes; done

gen-externs:
	$(MAINT)/gen-externs > LeanCSharp/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanCSharp/RuntimeExterns.lean test-out/RuntimeExterns.lean
