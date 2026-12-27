.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build check check-fast check-secondary test test-generate check-samples check-verify check-cli \
        test-smoke test-serial verify-samples check-commands format format-check gen-externs externs-check jar

JFLAGS := --release 21 -encoding UTF-8 -Xlint:all -Werror
KFLAGS := -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 \
          -language-version 2.3 -api-version 2.3 -module-name leanfran-kotlin -Werror
KTFMT := ktfmt --kotlinlang-style
JAVA_JAR := test-out/leanfran-java.jar
JAR := test-out/leanfran-kotlin.jar
CLI := ../../.lake/build/bin/leanfran
MAINT := ../../maint/Kotlin
# The classes of each layer of the JAR. A layer is complete when the file <directory>.built exists.
API_CLASSES := test-out/classes
CLI_CLASSES := test-out/cli-classes
TRANSLATE_CLASSES := test-out/translate-classes
JAVA_SOURCES := $(shell find ../Java/src/main/java -name '*.java' | LC_ALL=C sort)
API_SOURCES := $(shell find src/main/kotlin -name '*.kt' | LC_ALL=C sort)
CLI_SOURCES := $(shell find src/main/java -name '*.java' | LC_ALL=C sort)
EXTRACTOR_SOURCES := $(shell find src/extractor -type f | LC_ALL=C sort)
# Handwritten sources; the generated files keep the layout of the emitter.
KOTLIN_SOURCES = $(shell git ls-files --cached --others --exclude-standard -- 'src/*.kt' 'tests/*.kt' 'samples/*.kt' ':!samples/*/_lean/*')

include ../../maint/inputs.mk

# The compilers and the names of the sources, which every layer depends on.
COMPILERS := test-out/compiler-inputs $(MAKEFILE_LIST) $(wildcard mk/*.mk)

test-out/compiler-inputs: FORCE
	$(call write-inputs,realpath "$$(command -v javac)" "$$(command -v kotlinc)"; javac --version; \
	    printf '%s\n' $(JAVA_SOURCES) $(API_SOURCES) $(CLI_SOURCES) $(EXTRACTOR_SOURCES))

# LEANFRAN_COMPILER_BUILT is set by a caller that has built the compiler.
build: jar
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build leanfran
endif
	lake build LeanKotlinLib

jar: $(JAR)

# langs/Java/test-out belongs to the Java checks, so the shared runtime is built here.
$(JAVA_JAR): $(COMPILERS) $(JAVA_SOURCES) ../../LICENSE
	rm -rf test-out/java-classes
	mkdir -p test-out/java-classes/META-INF
	cp ../../LICENSE test-out/java-classes/META-INF/LICENSE
	printf 'Automatic-Module-Name: io.github.conao3.leanfran\n' > test-out/java-manifest
	javac $(JFLAGS) -d test-out/java-classes $(JAVA_SOURCES)
	jar --create --file $(JAVA_JAR) --manifest test-out/java-manifest -C test-out/java-classes .

$(API_CLASSES).built: $(COMPILERS) $(JAVA_JAR) $(API_SOURCES) ../../LICENSE
	rm -rf $(API_CLASSES)
	mkdir -p $(API_CLASSES)/META-INF
	cp ../../LICENSE $(API_CLASSES)/META-INF/LICENSE
	kotlinc $(KFLAGS) -cp $(JAVA_JAR) -d $(API_CLASSES) src/main/kotlin
	touch $@

$(JAR): $(API_CLASSES).built $(CLI_CLASSES).built $(TRANSLATE_CLASSES).built
	printf 'Automatic-Module-Name: io.github.conao3.leanfran.kotlin\n' > test-out/manifest
	jar --create --file $(JAR) --manifest test-out/manifest -C $(API_CLASSES) . -C $(CLI_CLASSES) . -C $(TRANSLATE_CLASSES) .

test: test-smoke test-serial

SMOKE_SCRIPTS = $(MAINT)/test-smoke.sh
test-smoke: build oracle
	$(SMOKE_SCRIPTS)

# The time and the stack depth, which no other script may disturb.
test-serial: build oracle
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh

test-generate: build

check-samples: build
	$(MAKE) -C samples test

check-verify: verify-samples

verify-samples: build
	$(MAKE) -C samples verify

check-cli: check-commands

check-commands: build
	$(CLI) --lang kotlin module generate --help
	expected="$$(sed -En 's/^def generatorVersion[[:space:]]*(:[[:space:]]*String[[:space:]]*)?:=[[:space:]]*"([0-9]+)"$$/\2/p' LeanKotlin/Generate.lean)" && test -n "$$expected" && $(CLI) --lang kotlin --generator-version | grep -Fx "$$expected"

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check oracle
	$(MAINT)/test-diff.sh

# check-scripts runs the scripts of test, test-generate, check-verify and check-cli that others may run beside. The
# remaining targets run one at a time.
check: format-check externs-check check-scripts test-serial check-samples check-translate-deps verify-samples check-deps check-commands

check-secondary: check-scripts test-serial check-samples check-translate-deps verify-samples check-deps check-commands

format:
	$(KTFMT) $(KOTLIN_SOURCES)

format-check:
	$(KTFMT) --dry-run --set-exit-if-changed $(KOTLIN_SOURCES)

gen-externs:
	$(MAINT)/gen-externs > LeanKotlin/RuntimeExterns.lean.tmp
	mv LeanKotlin/RuntimeExterns.lean.tmp LeanKotlin/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanKotlin/RuntimeExterns.lean test-out/RuntimeExterns.lean

# Each part of the backend adds its targets, and prerequisites of the targets above, in its own file.
-include mk/emit.mk mk/types.mk mk/embed.mk mk/model.mk mk/publish.mk
