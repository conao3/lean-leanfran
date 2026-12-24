BACKENDS ?= Rust Python TypeScript Clojure PHP Go C Java Ruby Swift CSharp Elixir Kotlin Dart Zig Cpp

.DEFAULT_GOAL := check
.PHONY: build check format format-check

build check format format-check:
	@set -eu; for backend in $(BACKENDS); do \
		case "$$backend" in Rust|Python|TypeScript|Clojure|PHP|Go|C|Java|Ruby|Swift|CSharp|Elixir|Kotlin|Dart|Zig|Cpp) ;; *) echo "Unknown backend: $$backend" >&2; exit 2 ;; esac; \
		shells=$$(printf '%s' "$$backend" | tr '[:upper:]' '[:lower:]'); \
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
			target="$@"; \
			if [ "$$first" -eq 0 ]; then target="check-secondary"; fi; \
			first=0; \
			nix develop ".#$$shell" -c $(MAKE) -C "langs/$$backend" "$$target" || status=$$?; \
		done; \
		if [ "$$status" -ne 0 ]; then exit "$$status"; fi; \
	done

.PHONY: test-verilog test-sql

test-verilog:
	nix develop .#verilog -c $(MAKE) -C langs/Verilog check

test-sql:
	nix develop .#sql -c $(MAKE) -C langs/SQL check

.PHONY: build-wasm-compiler test-wasm test-wasm-browser test-wasm-sample
SAMPLE ?= ../sample

build-wasm-compiler:
	lake build leanfran

test-wasm: build-wasm-compiler
	bash maint/C/test-wasm.sh

test-wasm-browser: build-wasm-compiler
	CHROMIUM="$(CHROMIUM)" bash maint/C/test-wasm.sh --browser

test-wasm-sample: build-wasm-compiler
	bash maint/C/test-wasm-sample.sh "$(SAMPLE)"
