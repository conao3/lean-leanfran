# `make test` builds from the committed code and runs the tests: no Lean, Charon or Aeneas.
# `make verify` translates the functions and checks the proofs again (inside the repository's
# `nix develop`, with Mathlib in ../../../.lake-aeneas/packages) and fails when the committed code, lock or
# manifest is not up to date.
LEANFRAN := $(abspath ../../../../../.lake/build/bin/leanfran)
export PATH := $(abspath ../../../target/debug):$(PATH)

.PHONY: all
all: test

.PHONY: test
test:
	cargo test -q -p step-15-structs-enums

.PHONY: tools
tools:
	cd ../../.. && lake --dir ../.. build leanfran && cargo build -q -p cargo-leanfran

.PHONY: verify
verify: tools
	$(LEANFRAN) --lang rust check --require proved
	git diff --exit-code -- .leanfran leanfran.lock leanfran.manifest.json
