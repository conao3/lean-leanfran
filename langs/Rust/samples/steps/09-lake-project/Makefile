LEANFRAN := ../../../../../.lake/build/bin/leanfran

.PHONY: all
all: test

.PHONY: leanfran
leanfran:
	cd ../../.. && lake --dir ../.. build leanfran

# Check the Lean library (proofs included) and regenerate src/generated/.
.PHONY: generate
generate: leanfran
	$(LEANFRAN) generate
	rustfmt --edition 2021 src/generated/mod.rs

.PHONY: test
test: generate
	git diff --exit-code -- src/generated
	cargo test -q -p step-09-lake-project
