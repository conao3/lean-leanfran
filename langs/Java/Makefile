.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build check check-fast check-secondary test test-generate check-samples check-verify check-cli \
        test-scripts test-serial verify-scripts verify-samples cli-scripts check-deps check-scripts \
        format format-check gen-externs externs-check jar oracle

JFLAGS := --release 21 -encoding UTF-8 -Xlint:all -Werror
JAR := test-out/leanfran-java.jar
CLI := ../../.lake/build/bin/leanfran
MAINT := ../../maint/Java
JAVA_SOURCES := $(shell find src/main/java -name '*.java' | LC_ALL=C sort)

include ../../maint/inputs.mk

# LEANFRAN_COMPILER_BUILT is set by a caller that has built the compiler.
build: jar
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake -d ../.. build leanfran
endif

jar: $(JAR)

test-out/jar-inputs: FORCE
	$(call write-inputs,command -v javac; javac --version; printf '%s\n' $(JFLAGS) $(JAVA_SOURCES))

$(JAR): test-out/jar-inputs $(JAVA_SOURCES) ../../LICENSE Makefile
	rm -rf test-out/classes
	mkdir -p test-out/classes/META-INF
	cp ../../LICENSE test-out/classes/META-INF/LICENSE
	printf 'Automatic-Module-Name: io.github.conao3.leanfran\n' > test-out/manifest
	javac $(JFLAGS) -d test-out/classes $(JAVA_SOURCES)
	jar --create --file $(JAR) --manifest test-out/manifest -C test-out/classes .

oracle:
	lake build LeanJavaTest java-oracle

# The scripts of the targets below, as commands for run-parallel.sh. Every script writes to a new directory. The first
# command has the scripts that run Lake in this directory, and test-determinism.sh builds a module there.
TEST_SCRIPTS = "$(MAINT)/test-diff.sh && $(MAINT)/test-determinism.sh && $(MAINT)/test-boundaries.sh" \
    "$(MAINT)/test-limits.sh"
GENERATE_SCRIPTS = "../../maint/test-generate.sh $(CLI) java"
VERIFY_SCRIPTS = $(CSIMP) \
    "LEANFRAN_RUNS=2 java -cp $(JAR) src/test/java/ModelTesterCheck.java" \
    "$(MAINT)/test-model.sh" \
    "$(MAINT)/test-contracts.sh" \
    "../../maint/test-isolation.sh $(CLI) java" \
    "../../maint/test-property-parity.sh $(CLI) java" \
    "../../maint/test-theorems.sh $(CLI) java" \
    "../../maint/test-numeric.sh $(CLI) java" \
    "../../maint/test-freshness.sh $(CLI) java"
CLI_SCRIPTS = "../../maint/test-host.sh $(CLI) java" \
    "python3 $(MAINT)/test-scan.py $(CLI)" \
    "$(MAINT)/test-launch.sh"

# The first version compares the replaced definitions in a new project. The other version runs them in the samples
# whose lock lists functions that replace their specs.
CSIMP = "../../maint/test-csimp.sh $(CLI) java"
check-secondary: CSIMP =

test: test-scripts test-serial

test-scripts: build oracle
	../../maint/run-parallel.sh $(TEST_SCRIPTS)

# The time and the stack depth, which no other script may disturb.
test-serial: build oracle
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh

test-generate: build
	../../maint/run-parallel.sh $(GENERATE_SCRIPTS)

check-samples: build
	$(MAKE) -C samples test

check-verify: verify-scripts verify-samples

verify-scripts: build
	../../maint/run-parallel.sh $(VERIFY_SCRIPTS)

verify-samples: build
	$(MAKE) -C samples verify

check-cli: cli-scripts check-deps

cli-scripts: build
	../../maint/run-parallel.sh $(CLI_SCRIPTS)

check-deps: build
	cd test-out/classes && jdeps --print-module-deps io/github/conao3/leanfran/*.class io/github/conao3/leanfran/rt | grep -Fx java.base
	cd test-out/classes && jdeps --print-module-deps --class-path . io/github/conao3/leanfran/cli | grep -Fx java.base,jdk.compiler

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check oracle
	$(MAINT)/test-diff.sh

# The scripts of test, test-generate, check-verify and check-cli that others may run beside, in one call. The modules
# that they read from .lake/ are built before.
check-scripts: build oracle
	../../maint/run-parallel.sh $(VERIFY_SCRIPTS) $(TEST_SCRIPTS) $(GENERATE_SCRIPTS) $(CLI_SCRIPTS)

check: format-check externs-check check-scripts test-serial check-samples verify-samples check-deps

check-secondary: check-scripts test-serial check-samples verify-samples check-deps

format:
	treefmt

format-check:
	treefmt --ci

gen-externs:
	$(MAINT)/gen-externs > LeanJava/RuntimeExterns.lean.tmp
	mv LeanJava/RuntimeExterns.lean.tmp LeanJava/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanJava/RuntimeExterns.lean test-out/RuntimeExterns.lean
