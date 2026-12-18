.DEFAULT_GOAL := check
.PHONY: build gen-externs test check check-cli check-models check-model check-translate check-fuzz check-verify check-integration check-random check-samples test-generate format format-check

c_sources := $(wildcard support/*.c support/*.h support/wasm/*.c tests/*.c tests/link/*.c tests/types/*.c \
	tests/embed/app/src/*.c tests/embed/app/src/*.h tests/embed/app/src/nested/*.h \
	tests/verify/*.c tests/verify/translation/*.c tests/verify/translation/*.h \
	tests/verify/states/src/*.c tests/verify/random/src/*.c tests/verify/trust/src/*.c \
	tests/verify/records/*.c tests/verify/records/src/*.c tests/verify/records/src/*.h tests/verify/files/src/*.c \
	tests/verify/csimp/*.c tests/verify/csimp/src/*.c tests/verify/csimp/src/*.h \
	tests/verify/types/*.c tests/verify/types/src/*.c \
	samples/pricing/*.c samples/verified-clamp/src/*.c ../../tests/generate/c/*.c ../../tests/generate/c/src/*.c)
clang_format := clang-format --style='{BasedOnStyle: LLVM, IndentWidth: 4}'
VERIFY_TARGET ?= check-verify

build:
	lake --dir ../.. build leanfran
	lake build LeanCLib

check: check-models $(VERIFY_TARGET) check-integration test-generate check-cli

check-models: build format-check check-model check-translate check-fuzz
	lake build LeanC LeanC.Cli

check-integration: test check-random check-samples

test: build
	../../maint/C/test-diff.sh
	../../maint/C/test-link.sh
	../../maint/C/test-embed.sh
	../../maint/C/test-fresh.sh
	../../maint/C/test-schema.sh

check-model: build
	../../maint/C/test-model.sh

check-translate: build
	../../maint/C/test-translate.sh

check-fuzz: build
	../../maint/C/test-fuzz.sh

check-verify: build
	../../maint/C/test-verify.sh
	../../maint/C/test-csimp.sh
	../../maint/C/test-types.sh
	../../maint/test-theorems.sh ../../.lake/build/bin/leanfran c
	../../maint/test-isolation.sh ../../.lake/build/bin/leanfran c
	../../maint/test-freshness.sh ../../.lake/build/bin/leanfran c
	../../maint/test-property-parity.sh ../../.lake/build/bin/leanfran c

check-random: build
	../../maint/C/test-random.sh

check-samples: build
	../../maint/C/test-samples.sh

test-generate: build
	../../maint/test-generate.sh ../../.lake/build/bin/leanfran c

check-cli gen-externs:

format:
	$(clang_format) -i $(c_sources)

format-check:
	$(clang_format) --dry-run --Werror $(c_sources)
