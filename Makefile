BACKENDS ?= Rust Python TypeScript Clojure PHP Go C Java Ruby Swift CSharp Elixir Kotlin Dart Zig Cpp Elisp

.DEFAULT_GOAL := check

# The number of commands that maint/run-parallel.sh and the test scripts run at a time.
JOBS ?= $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)
export JOBS
# Where `sync` and `check` keep the support libraries that they build.
LEANFRAN_CACHE_DIR ?= $(abspath .lake/leanfran-cache)
export LEANFRAN_CACHE_DIR

# `check` enters every shell of a backend, and the other targets only the first one.
.PHONY: build check check-primary check-fast format format-check

build check check-primary check-fast format format-check:
	@set -eu; for backend in $(BACKENDS); do \
		case "$$backend" in Rust|Python|TypeScript|Clojure|PHP|Go|C|Java|Ruby|Swift|CSharp|Elixir|Kotlin|Dart|Zig|Cpp|Elisp) ;; *) echo "Unknown backend: $$backend" >&2; exit 2 ;; esac; \
		shells=$$(printf '%s' "$$backend" | tr '[:upper:]' '[:lower:]'); \
		if [ "$$backend" = Rust ]; then shells="rust-core"; fi; \
		if [ "$$backend:$@" = Python:check ]; then shells="python python312"; fi; \
		if [ "$$backend:$@" = TypeScript:check ]; then shells="typescript node22"; fi; \
		if [ "$$backend:$@" = Clojure:check ]; then shells="clojure clojure21"; fi; \
		if [ "$$backend:$@" = PHP:check ]; then shells="php php85"; fi; \
		if [ "$$backend:$@" = Go:check ]; then shells="go go126"; fi; \
		if [ "$$backend:$@" = Java:check ]; then shells="java java25"; fi; \
		if [ "$$backend:$@" = Ruby:check ]; then shells="ruby ruby40"; fi; \
		if [ "$$backend:$@" = Elixir:check ]; then shells="elixir elixir120"; fi; \
		if [ "$$backend:$@" = Kotlin:check ]; then shells="kotlin kotlin25"; fi; \
		if [ "$$backend:$@" = Cpp:check ]; then shells="cpp cpp14"; fi; \
		status=0; \
		first=1; \
		for shell in $$shells; do \
			case "$@" in check-primary) target=check ;; *) target="$@" ;; esac; \
			if [ "$$first" -eq 0 ]; then target="check-secondary"; fi; \
			first=0; \
			nix develop ".#$$shell" -c $(MAKE) -C "langs/$$backend" "$$target" || status=$$?; \
		done; \
		if [ "$$status" -ne 0 ]; then exit "$$status"; fi; \
		case "$@" in \
			check-primary) echo "check-primary: $$backend passed in .#$$shells. Skipped: the secondary shells of 'make check BACKENDS=$$backend'." ;; \
			check-fast) echo "check-fast: $$backend passed build, format-check, externs-check and the comparison with Lean's C backend in .#$$shells. Skipped: secondary shells, publish, samples, full csimp and the other checks of 'make check BACKENDS=$$backend'." ;; \
		esac; \
	done

# `make check-Ruby` builds the compiler, then checks the backend. `make -j2 check-Ruby check-Java` builds it once.
.PHONY: build-compiler
build-compiler:
	nix develop .#c -c lake build leanfran

check-%: build-compiler
	@$(MAKE) --no-print-directory check BACKENDS="$*"

# `make check-all` runs the checks of CI on this computer, several at a time, each in a worktree of its own.
.PHONY: check-all
check-all:
	bash maint/check-all.sh --jobs "$(JOBS)"

# `make run BACKEND=Ruby TARGET=test` runs a target of langs/Ruby/Makefile in the first shell of the backend.
.PHONY: run
run:
	@test -n "$(TARGET)" && test -f "langs/$(BACKEND)/Makefile" || \
		{ echo "usage: make run BACKEND=<directory of langs/> TARGET=<target>" >&2; exit 2; }
	nix develop ".#$$(printf '%s' "$(BACKEND)" | tr '[:upper:]' '[:lower:]')" -c $(MAKE) -C "langs/$(BACKEND)" $(TARGET)

.PHONY: test-verilog test-sql test-dynamodb

test-verilog:
	nix develop .#verilog -c $(MAKE) -C langs/Verilog check

test-sql:
	nix develop .#sql -c $(MAKE) -C langs/SQL check

test-dynamodb:
	nix develop .#dynamodb -c $(MAKE) -C langs/DynamoDB check

.PHONY: audit
audit:
	nix develop .#compiler -c lake -d audit build --wfail

.PHONY: build-wasm-compiler test-wasm test-wasm-browser test-wasm-sample
SAMPLE ?= ../sample

build-wasm-compiler:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake build leanfran
endif

test-wasm: build-wasm-compiler
	bash maint/C/test-wasm.sh

test-wasm-browser: build-wasm-compiler
	CHROMIUM="$(CHROMIUM)" bash maint/C/test-wasm.sh --browser

test-wasm-sample: build-wasm-compiler
	bash maint/C/test-wasm-sample.sh "$(SAMPLE)"
