.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build check check-fast check-secondary test test-generate check-samples check-verify check-cli \
        format format-check gen-externs externs-check jar oracle

JFLAGS := --release 21 -encoding UTF-8 -Xlint:all -Werror
JAR := test-out/leanfran-java.jar
CLI := ../../.lake/build/bin/leanfran

# The number of commands that maint/run-parallel.sh runs at a time.
JOBS ?= $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)
export JOBS

MAINT := ../../maint/Java
JAVA_SOURCES := $(shell find src/main/java -name '*.java' | LC_ALL=C sort)

include ../../maint/inputs.mk

build: jar
	lake -d ../.. build leanfran
	lake build LeanJava LeanJava.Cli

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

test: build oracle
	$(MAINT)/test-diff.sh
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh
	$(MAINT)/test-determinism.sh
	$(MAINT)/test-boundaries.sh
	$(MAINT)/test-limits.sh

test-generate: build
	../../maint/test-generate.sh $(CLI) java

check-samples: build
	$(MAKE) -C samples test

# The first version compares the replaced definitions in a new project. The other version runs them in the samples
# whose lock lists functions that replace their specs.
CSIMP = "../../maint/test-csimp.sh $(CLI) java"
check-secondary: CSIMP =

check-verify: build
	$(MAINT)/test-model.sh
	$(MAINT)/test-contracts.sh
	../../maint/run-parallel.sh $(CSIMP) \
	    "../../maint/test-isolation.sh $(CLI) java" \
	    "../../maint/test-property-parity.sh $(CLI) java" \
	    "../../maint/test-theorems.sh $(CLI) java" \
	    "../../maint/test-numeric.sh $(CLI) java" \
	    "../../maint/test-freshness.sh $(CLI) java"
	$(MAKE) -C samples verify

check-cli: build
	../../maint/test-host.sh $(CLI) java
	python3 $(MAINT)/test-scan.py $(CLI)
	$(MAINT)/test-launch.sh
	cd test-out/classes && jdeps --print-module-deps io/github/conao3/leanfran/*.class io/github/conao3/leanfran/rt | grep -Fx java.base
	cd test-out/classes && jdeps --print-module-deps --class-path . io/github/conao3/leanfran/cli | grep -Fx java.base,jdk.compiler

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check oracle
	$(MAINT)/test-diff.sh

check: format-check externs-check test test-generate check-samples check-verify check-cli

check-secondary: test test-generate check-samples check-verify check-cli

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
