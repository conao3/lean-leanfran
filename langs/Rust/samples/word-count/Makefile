# `make test` generates the Rust code of the lean! blocks again, fails when the committed code is not
# up to date, and runs the tests. `cargo test` alone needs neither Lean nor the compiler leanfran.
LEANFRAN := $(abspath ../../../../.lake/build/bin/leanfran)
export PATH := $(abspath ../../target/debug):$(PATH)

.PHONY: all
all: test

.PHONY: tools
tools:
	cd ../.. && lake --dir ../.. build leanfran && cargo build -q -p cargo-leanfran

.PHONY: sync
sync: tools
	$(LEANFRAN) --lang rust sync

.PHONY: run
run:
	cargo run -q -p word-count -- text list-top-words $(ARGS) < sample.txt

.PHONY: test
test: sync
	git diff --exit-code -- .leanfran leanfran.manifest.json
	./test.sh
