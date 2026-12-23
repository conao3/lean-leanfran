LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
JARS := $(abspath ../test-out/leanfran-kotlin.jar):$(abspath ../test-out/leanfran-java.jar)
OUT := $(abspath ../test-out/samples)
STDLIB = $(dir $(realpath $(shell command -v kotlinc)))../lib/kotlin-stdlib.jar
export LEANFRAN_KOTLIN_CLASSPATH := $(JARS)

GENERATED := pricing sum-to
SAMPLES := $(GENERATED) embed-range

PRINTS_pricing := 'rejected $$.positive' '575 cents'
PRINTS_sum-to := 5000050000
PRINTS_embed-range := '0: false' '1: true' '100: true' '101: false'

.PHONY: test verify $(SAMPLES:%=copy-%) $(GENERATED:%=generate-%) $(SAMPLES:%=test-%)

# The samples run in copies, so that generated code and build outputs stay out of the sources.
test: $(SAMPLES:%=test-%)

$(SAMPLES:%=copy-%): copy-%:
	rm -rf "$(OUT)/$*"
	mkdir -p "$(OUT)"
	tar -cf - --exclude=.lake --exclude=.leanfran $* | tar -C "$(OUT)" -xf -

$(GENERATED:%=test-%): test-%: generate-%

$(GENERATED:%=generate-%): generate-%: copy-%
	cd "$(OUT)/$*" && "$(LEANFRAN_CLI)" generate

$(SAMPLES:%=test-%): test-%: copy-%
	cd "$(OUT)/$*" && kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -Werror -Wextra \
	    -cp "$(JARS)" -d classes $(if $(filter $*,$(GENERATED)),generated) src/main/kotlin
	java -cp "$(OUT)/$*/classes:$(JARS):$(STDLIB)" sample.MainKt > "$(OUT)/$*.out"
	printf '%s\n' $(PRINTS_$*) | diff -u - "$(OUT)/$*.out"

verify:
	"$(LEANFRAN_CLI)" --lang kotlin check --dir embed-range --require proved
	git diff --exit-code -- embed-range
	test -z "$$(git ls-files --others --exclude-standard -- embed-range)"
