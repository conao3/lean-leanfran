.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build test test-generate check-samples check-verify check-cli check check-fast \
        check-parallel check-serial format format-check gen-externs externs-check oracle

export DOTNET_NOLOGO := 1
export DOTNET_CLI_TELEMETRY_OPTOUT := 1
export DOTNET_SKIP_FIRST_TIME_EXPERIENCE := 1

MAINT := ../../maint/CSharp
CLI := ../../.lake/build/bin/leanfran
SOURCES := src tests
CLI_DLL := test-out/cli/Leanfran.Cli.dll
RUNTIME := test-out/runtime
DOTNET_SOURCES := $(shell find src -type f | LC_ALL=C sort) Directory.Build.props NuGet.config $(MAINT)/build.sh $(MAINT)/env.sh

include ../../maint/inputs.mk

test-out/dotnet-inputs: FORCE
	$(call write-inputs,command -v dotnet; dotnet --version; printf '%s\n' $(DOTNET_SOURCES))

# The files of the CLI, as the NuGet package has them.
.PHONY: cli
cli: $(CLI_DLL)

$(CLI_DLL): test-out/dotnet-inputs $(DOTNET_SOURCES) Makefile
	$(MAINT)/build.sh src/Leanfran.Cli
	rm -rf test-out/cli
	mkdir -p test-out/cli
	cd test-out/artifacts/bin/Leanfran.Cli/release && \
		cp Leanfran.Cli.deps.json Leanfran.Cli.runtimeconfig.json Leanfran.Cli.dll ../../../../cli/

$(RUNTIME): test-out/dotnet-inputs $(DOTNET_SOURCES) Makefile
	$(MAINT)/build.sh src/Leanfran
	touch $@

build: cli $(RUNTIME)
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build leanfran
endif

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

check-samples: build
	$(MAKE) -C samples test

check-verify: build
	$(MAINT)/test-model.sh
	$(MAINT)/test-contracts.sh
	$(MAINT)/../run-parallel.sh \
	    "$(MAINT)/../test-csimp.sh $(CLI) csharp" \
	    "$(MAINT)/../test-isolation.sh $(CLI) csharp" \
	    "$(MAINT)/../test-property-parity.sh $(CLI) csharp"
	$(MAKE) -C samples verify

check-cli: build
	$(MAINT)/../run-parallel.sh \
	    "$(MAINT)/../test-theorems.sh $(CLI) csharp" \
	    "$(MAINT)/../test-numeric.sh $(CLI) csharp" \
	    "$(MAINT)/../test-freshness.sh $(CLI) csharp" \
	    "$(MAINT)/../test-host.sh $(CLI) csharp"
	$(MAINT)/test-scan.sh
	$(MAINT)/test-launch.sh
	$(MAINT)/test-publish.sh
	$(CLI) --lang csharp module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanCSharp/Generate.lean)" && test -n "$$expected" && $(CLI) --lang csharp --generator-version | grep -Fx "$$expected"

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check oracle
	$(MAINT)/test-diff.sh

# The untimed checks run at the same time after the compiler, the runtime and the oracle are ready.
check-parallel: build oracle
	$(MAINT)/../run-parallel.sh \
	    "$(MAINT)/test-diff.sh && $(MAINT)/test-determinism.sh" \
	    "$(MAINT)/test-boundaries.sh" \
	    "$(MAINT)/test-limits.sh" \
	    "$(MAINT)/../test-generate.sh $(CLI) csharp" \
	    "$(MAINT)/test-model.sh" \
	    "$(MAINT)/test-contracts.sh" \
	    "$(MAINT)/../test-csimp.sh $(CLI) csharp" \
	    "$(MAINT)/../test-isolation.sh $(CLI) csharp" \
	    "$(MAINT)/../test-property-parity.sh $(CLI) csharp" \
	    "$(MAINT)/../test-theorems.sh $(CLI) csharp" \
	    "$(MAINT)/../test-numeric.sh $(CLI) csharp" \
	    "$(MAINT)/../test-freshness.sh $(CLI) csharp" \
	    "$(MAINT)/../test-host.sh $(CLI) csharp" \
	    "$(MAINT)/test-scan.sh" \
	    "$(MAINT)/test-launch.sh" \
	    "$(MAINT)/test-publish.sh"

# The timing checks and the samples need the files of the chain and run one after another.
check-serial: check-parallel
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh
	$(MAKE) -C samples test
	$(MAKE) -C samples verify
	$(CLI) --lang csharp module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanCSharp/Generate.lean)" && test -n "$$expected" && $(CLI) --lang csharp --generator-version | grep -Fx "$$expected"

check: format-check externs-check check-serial

# Folder mode reads the handwritten files without a restore or a build.
format:
	set -e; for dir in $(SOURCES); do dotnet format whitespace $$dir --folder; done

format-check:
	set -e; for dir in $(SOURCES); do dotnet format whitespace $$dir --folder --verify-no-changes; done

gen-externs:
	$(MAINT)/gen-externs > LeanCSharp/RuntimeExterns.lean.tmp
	mv LeanCSharp/RuntimeExterns.lean.tmp LeanCSharp/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanCSharp/RuntimeExterns.lean test-out/RuntimeExterns.lean
