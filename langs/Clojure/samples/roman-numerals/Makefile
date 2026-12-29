LEANFRAN_CLI := ../../../../.lake/build/bin/leanfran

.PHONY: all
all: test

.PHONY: leanfran
leanfran:
	$(MAKE) -C ../.. build

# Check the Lean library (proofs included) and regenerate src/roman/core.clj.
.PHONY: generate
generate: leanfran
	cd lean && stdbuf -oL lake build -v
	$(LEANFRAN_CLI) --lang clojure module generate --module-name Roman --clojure-namespace roman.core \
	  --search-path lean/.lake/build/lib/lean --output-file src/roman/core.clj --output text
	cljstyle fix src/roman/core.clj

.PHONY: verify
verify: generate
	git diff --exit-code -- src/roman/core.clj

.PHONY: test
test:
	./test.sh
