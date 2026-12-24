# Run the targets inside the dev shell: `nix develop ../..#rust -c make check`.

export LEANFRAN_CLI := $(abspath ../../.lake/build/bin/leanfran)

.PHONY: build leanfran gen-externs externs-check check-fast test test-generate check-samples check-cli format format-check lint wasm check check-verify

build: leanfran
	lake build oracle LeanRustTest
	cargo build --workspace --exclude leanfran-difftest --exclude leanfran-public-test

leanfran:
	lake --dir ../.. build leanfran

gen-externs:
	cargo run -q -p leanfran-runtime --example gen-externs > LeanRust/RuntimeExterns.lean.tmp
	mv LeanRust/RuntimeExterns.lean.tmp LeanRust/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	cargo run -q -p leanfran-runtime --example gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanRust/RuntimeExterns.lean test-out/RuntimeExterns.lean

test: leanfran
	../../maint/Rust/test-diff.sh
	../../maint/Rust/test-public.sh
	cargo nextest run -p leanfran -p leanfran-runtime -p leanfran-build -p cargo-leanfran -p leanfran-embed-test -p leanfran-verify-test -p leanfran-wasm-test
	cargo test -q --doc -p leanfran-runtime
	tests/embed/test.sh
	tests/embed/sync.sh
	tests/project/test.sh
	../../maint/run-parallel.sh \
	    '../../maint/test-theorems.sh "$(LEANFRAN_CLI)" rust' \
	    '../../maint/test-numeric.sh "$(LEANFRAN_CLI)" rust' \
	    '../../maint/test-freshness.sh "$(LEANFRAN_CLI)" rust' \
	    '../../maint/test-property-parity.sh "$(LEANFRAN_CLI)" rust'

test-generate: leanfran
	../../maint/test-generate.sh "$(LEANFRAN_CLI)" rust

check-samples: leanfran
	$(MAKE) -C samples test

check-cli: leanfran
	../../maint/test-host.sh "$(LEANFRAN_CLI)" rust

format:
	treefmt

format-check:
	treefmt --ci

lint: leanfran
	cargo clippy -p leanfran-runtime -p leanfran -p leanfran-macros -p leanfran-build -p cargo-leanfran -p leanfran-embed-test -p leanfran-verify-test -p leanfran-wasm-test -p todo-cli -p word-count -p roman-numerals -p verified-rust -p sorted-search -p inventory -p generic-search -p step-01-functions -p step-02-theorems -p step-03-structures -p step-04-inductives -p step-05-collections -p step-06-imports -p step-07-io -p step-08-polymorphic -p step-09-lake-project -p step-10-ensures -p step-11-prop-specs -p step-12-requires -p step-13-refines -p step-14-loops -p step-15-structs-enums -p step-16-opaque -p step-17-generics --all-targets -- -D warnings

# The runtime and generated code on wasm32-unknown-unknown, run in node.
wasm: leanfran
	cargo clippy -p leanfran-runtime -p leanfran --no-default-features --target wasm32-unknown-unknown -- -D warnings
	tests/wasm/test.sh

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check
	../../maint/Rust/test-diff.sh

check: format-check externs-check lint wasm test test-generate check-samples check-cli

# The translation and the proofs with Charon, Aeneas and Mathlib, whose Lake packages (7.9 GB) the
# projects of tests/ and samples/ share (packages-dir of leanfran.toml), so the scripts run one after another.
# `check` leaves it out.
check-verify: leanfran
	tests/verify/test.sh
	tests/embed/late.sh
	../../maint/test-csimp.sh "$(LEANFRAN_CLI)" rust
	../../maint/test-isolation.sh "$(LEANFRAN_CLI)" rust
	$(MAKE) -C samples verify
