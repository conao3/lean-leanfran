.DEFAULT_GOAL := check
.PHONY: build check check-fast check-secondary secondary test test-generate check-samples check-verify check-cli \
        format format-check gen-externs externs-check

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

# The library that the consumers of the package link, also a check of the CMake build.
build: test-out/cmake-build/libleanfran_cpp.a
	lake --dir ../.. build leanfran
	lake build LeanCpp LeanCpp.Cli LeanCppLib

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

check: format-check test test-generate check-samples check-verify check-cli

# The checks with the GCC of another shell. The builds of Clang are those of `check` when both shells have one Clang.
check-secondary:
	$(MAINT)/clang-identity.sh
	LEANFRAN_CPP_SECONDARY=1 $(MAKE) secondary

secondary: test test-generate check-samples check-verify check-cli

format:
	@if [ -n "$(strip $(CPP_SOURCES))" ]; then $(CLANG_FORMAT) -i $(CPP_SOURCES); fi

format-check:
	@if [ -n "$(strip $(CPP_SOURCES))" ]; then $(CLANG_FORMAT) --dry-run --Werror $(CPP_SOURCES); fi

gen-externs:

externs-check:

-include mk/core.mk mk/num.mk mk/generate.mk mk/embed.mk mk/model.mk mk/verify.mk mk/publish.mk
