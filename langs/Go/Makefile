.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build check check-fast check-secondary check-cli test-generate format format-check gen-externs externs-check

GO_SOURCES := leanfran.go value.go marshal.go json.go schema rt samples/sum-to/main.go samples/pricing/main.go ../../maint/Go/gen-externs ../../maint/Go/fuzz-gen ../../maint/Go/numeric
CHECK_TARGETS :=

include make/*.mk

build:
	lake --dir ../.. build leanfran

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check test-diff

check: format-check externs-check $(CHECK_TARGETS) check-cli test-generate

check-secondary: test-runtime test-diff test-numeric test-public test-io test-panic test-depth test-complexity test-ir-coverage test-race test-kernel test-value-cost test-value-regions test-value-misuse test-array-cost fuzz test-embed-scan test-embed check-samples

check-cli: build
	../../maint/test-host.sh ../../.lake/build/bin/leanfran go

test-generate: build
	../../maint/test-generate.sh ../../.lake/build/bin/leanfran go

format:
	gofumpt -w $(GO_SOURCES)

format-check:
	go version
	@files="$$(gofumpt -l $(GO_SOURCES))" || exit $$?; \
	if [ -n "$$files" ]; then printf '%s\n' "$$files"; exit 1; fi

.PHONY: generate-externs-inventory
gen-externs externs-check: generate-externs-inventory

generate-externs-inventory:
	mkdir -p test-out
	go run ../../maint/Go/gen-externs/main.go rt > test-out/RuntimeExterns.lean

gen-externs:
	cp test-out/RuntimeExterns.lean LeanGo/RuntimeExterns.lean

externs-check:
	diff -u LeanGo/RuntimeExterns.lean test-out/RuntimeExterns.lean
	@LC_ALL=C; export LC_ALL; \
	sed -n 's/^  "\([^"]*\)".*/\1/p' ../PHP/LeanPhp/RuntimeExterns.lean | sort > test-out/php-externs.txt; \
	sed -n 's/^  "\([^"]*\)".*/\1/p' LeanGo/RuntimeExterns.lean | sort > test-out/go-externs.txt; \
	test -s test-out/php-externs.txt && test -s test-out/go-externs.txt || exit 1; \
	missing="$$(comm -23 test-out/php-externs.txt test-out/go-externs.txt)" || exit $$?; \
	if [ -n "$$missing" ]; then printf 'Missing PHP runtime externs:\n%s\n' "$$missing"; exit 1; fi
