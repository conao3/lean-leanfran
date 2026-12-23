.NOTPARALLEL:
.DEFAULT_GOAL := check
.PHONY: build check check-secondary test test-generate check-samples check-verify check-cli \
        format format-check gen-externs externs-check jar

JFLAGS := --release 21 -encoding UTF-8 -Xlint:all -Werror
KFLAGS := -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 \
          -language-version 2.3 -api-version 2.3 -module-name leanfran-kotlin -Werror
KTFMT := ktfmt --kotlinlang-style
JAVA_JAR := test-out/leanfran-java.jar
JAR := test-out/leanfran-kotlin.jar
CLI := ../../.lake/build/bin/leanfran
MAINT := ../../maint/Kotlin
# Handwritten sources; the generated files keep the layout of the emitter.
KOTLIN_SOURCES = $(shell git ls-files --cached --others --exclude-standard -- 'src/*.kt' 'tests/*.kt' 'samples/*.kt' ':!samples/*/_lean/*')

build: jar
	lake -d ../.. build leanfran
	lake build LeanKotlin LeanKotlin.Cli LeanKotlinLib

# langs/Java/test-out belongs to the Java checks, so the shared runtime is built here.
jar:
	rm -rf test-out/java-classes test-out/classes
	mkdir -p test-out/java-classes/META-INF test-out/classes/META-INF
	cp ../../LICENSE test-out/java-classes/META-INF/LICENSE
	cp ../../LICENSE test-out/classes/META-INF/LICENSE
	printf 'Automatic-Module-Name: io.github.conao3.leanfran\n' > test-out/java-manifest
	printf 'Automatic-Module-Name: io.github.conao3.leanfran.kotlin\n' > test-out/manifest
	find ../Java/src/main/java -name '*.java' | LC_ALL=C sort > test-out/java-sources
	javac $(JFLAGS) -d test-out/java-classes @test-out/java-sources
	jar --create --file $(JAVA_JAR) --manifest test-out/java-manifest -C test-out/java-classes .
	kotlinc $(KFLAGS) -cp $(JAVA_JAR) -d test-out/classes src/main/kotlin
	jar --create --file $(JAR) --manifest test-out/manifest -C test-out/classes .

test: build
	$(MAINT)/test-smoke.sh

test-generate: build

check-samples: build
	$(MAKE) -C samples test

check-verify: build
	$(MAKE) -C samples verify

check-cli: build
	$(CLI) --lang kotlin module generate --help
	$(CLI) --lang kotlin --generator-version | grep -Fx 1

check: format-check externs-check test test-generate check-samples check-verify check-cli

check-secondary: test test-generate check-samples check-verify check-cli

format:
	$(KTFMT) $(KOTLIN_SOURCES)

format-check:
	$(KTFMT) --dry-run --set-exit-if-changed $(KOTLIN_SOURCES)

gen-externs:
	$(MAINT)/gen-externs > LeanKotlin/RuntimeExterns.lean

externs-check:
	mkdir -p test-out
	$(MAINT)/gen-externs > test-out/RuntimeExterns.lean
	diff -u LeanKotlin/RuntimeExterns.lean test-out/RuntimeExterns.lean

# Each part of the backend adds its targets, and prerequisites of the targets above, in its own file.
-include mk/emit.mk mk/types.mk mk/embed.mk mk/model.mk mk/publish.mk
