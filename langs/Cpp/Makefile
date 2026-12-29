.DEFAULT_GOAL := check
.PHONY: build check check-runtime check-verify-suite check-fast check-secondary check-secondary-runtime \
        check-secondary-verify secondary secondary-runtime secondary-verify test test-generate check-samples \
        check-verify check-cli check-embed check-publish format format-check gen-externs externs-check

CLI := ../../.lake/build/bin/leanfran
MAINT := ../../maint/Cpp
CLANG_FORMAT := clang-format --style='{BasedOnStyle: LLVM, IndentWidth: 4}'
CPP_SOURCES = $(shell git ls-files --cached --others --exclude-standard -- \
	'include/*.hpp' 'include/**/*.hpp' 'src/*.cpp' 'src/**/*.cpp' 'tests/**/*.cpp' 'tests/**/*.hpp' \
	'samples/**/*.cpp' 'samples/**/*.hpp' ':!samples/**/leanfran-cpp/*' ':!tests/**/leanfran-cpp/*')
# The sources of the CMake static library, whose paths the library's build does not show.
CMAKE_SOURCES = $(shell git ls-files --cached --others --exclude-standard -- \
	'include/*.hpp' 'include/**/*.hpp' 'src/*.cpp' 'src/**/*.cpp' 'CMakeLists.txt' | LC_ALL=C sort)

include ../../maint/inputs.mk

# 1 in `check-secondary` when clang-identity.sh found the Clang of `check` in the shell. The scripts that start no
# compiler of GCC would then repeat the run of `check`, so the variable leaves them out: test-verify.sh, test-lex.sh,
# test-flags.sh, test-scan.sh and test-cli.sh. Each has failing stand-ins for GCC on PATH, and fails when one runs.
CPP_SAME_CLANG :=
ifeq ($(LEANFRAN_CPP_SECONDARY),1)
ifeq ($(shell cat test-out/clang-identity 2>/dev/null),same)
CPP_SAME_CLANG := 1
endif
endif

# The library that the consumers of the package link, also a check of the CMake build. With LEANFRAN_COMPILER_BUILT the
# caller has built the compiler.
build: test-out/cmake-build/libleanfran_cpp.a
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake --dir ../.. build leanfran
endif
	stdbuf -oL lake build -v LeanCppLib

test-out/cmake-build/runtime.inputs: FORCE
	$(call write-inputs,command -v cmake; $${CXX:-c++} --version; cmake --version; printf '%s\n' $(CMAKE_SOURCES))

test-out/cmake-build/libleanfran_cpp.a: test-out/cmake-build/runtime.inputs $(CMAKE_SOURCES) Makefile mk/core.mk
	cmake -S . -B test-out/cmake-build -G Ninja
	cmake --build test-out/cmake-build --target leanfran_cpp

test: build

test-generate: build

check-samples: build
	$(MAKE) -C samples test

check-verify: build
	$(MAKE) -C samples verify

check-cli: build

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check test-core test-emit

# The two halves of `check` take about the same time, and each can run on a machine of its own.
check: check-runtime check-verify-suite

# The sources, the runtime and the generated code.
check-runtime: build format-check externs-check test test-generate

# The samples, the blocks, the translation and the proofs of C++ functions, the command line and the package.
check-verify-suite: build check-samples check-verify check-cli check-embed check-publish

# The checks with the GCC of another shell, whole or in the same halves. The builds of Clang are those of `check` when
# both shells have one Clang.
check-secondary check-secondary-runtime check-secondary-verify:
	$(MAINT)/clang-identity.sh
	LEANFRAN_CPP_SECONDARY=1 $(MAKE) $(@:check-%=%)

secondary: secondary-runtime secondary-verify

secondary-runtime: build test test-generate

secondary-verify: build check-samples check-verify check-cli check-embed

format:
	@if [ -n "$(strip $(CPP_SOURCES))" ]; then $(CLANG_FORMAT) -i $(CPP_SOURCES); fi

format-check:
	@if [ -n "$(strip $(CPP_SOURCES))" ]; then $(CLANG_FORMAT) --dry-run --Werror $(CPP_SOURCES); fi

gen-externs:

externs-check:

-include mk/core.mk mk/num.mk mk/generate.mk mk/embed.mk mk/model.mk mk/verify.mk mk/publish.mk
