.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build gen-externs externs-check test check check-fast check-cli check-models check-model check-translate check-fuzz check-verify check-integration check-lanes check-random check-samples test-generate format format-check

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

# At most four commands run at a time, and fewer with a lower JOBS.
run_parallel := ../../maint/run-parallel.sh --jobs $(or $(filter 1 2 3,$(JOBS)),4)
verify_projects := states records trust header files dead
# The scripts of a lane run in order: test-diff.sh and test-link.sh build in tests/cases.
link_lane := ../../maint/C/test-diff.sh && ../../maint/C/test-link.sh
embed_lane := ../../maint/C/test-embed.sh
fresh_lane := ../../maint/C/test-fresh.sh && ../../maint/C/test-schema.sh
generate_test := ../../maint/test-generate.sh ../../.lake/build/bin/leanfran c

build:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake --dir ../.. build leanfran
endif
	lake build LeanCLib

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check
	../../maint/C/test-diff.sh

check: check-models $(VERIFY_TARGET) check-integration test-generate check-cli

check-models: build format-check check-model check-translate check-fuzz

# test-random.sh measures time, so it runs on its own after the lanes.
check-integration: check-lanes check-random check-samples

check-lanes: build
	$(eval generate_done := yes)
	$(run_parallel) \
	    "$(embed_lane)" \
	    "$(link_lane)" \
	    "$(fresh_lane) && $(generate_test)"

test: build
	$(link_lane)
	$(embed_lane)
	$(fresh_lane)

check-model: build
	../../maint/C/test-model.sh

check-translate: build
	../../maint/C/test-translate.sh

check-fuzz: build
	../../maint/C/test-fuzz.sh

check-verify: build
	$(run_parallel) \
	    "../../maint/C/test-csimp.sh" \
	    $(foreach project,$(verify_projects),"../../maint/C/test-verify.sh $(project)") \
	    "../../maint/C/test-types.sh" \
	    "../../maint/test-isolation.sh ../../.lake/build/bin/leanfran c" \
	    "../../maint/test-property-parity.sh ../../.lake/build/bin/leanfran c" \
	    "../../maint/test-theorems.sh ../../.lake/build/bin/leanfran c" \
	    "../../maint/test-numeric.sh ../../.lake/build/bin/leanfran c" \
	    "../../maint/test-freshness.sh ../../.lake/build/bin/leanfran c"

check-random: build
	../../maint/C/test-random.sh

check-samples: build
	../../maint/C/test-samples.sh

# check-lanes runs this test, and a make with both targets runs it once.
test-generate: build
	$(if $(generate_done),,$(generate_test))

check-cli gen-externs externs-check:

format:
	$(clang_format) -i $(c_sources)

format-check:
	$(clang_format) --dry-run --Werror $(c_sources)
