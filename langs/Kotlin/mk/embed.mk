# The host CLI, the checks of the scan command and those of the embedded blocks. Included by ../Makefile.
.PHONY: jar-cli check-host check-scan check-deps check-blocks check-theorems check-freshness

CLI_CLASSES := test-out/cli-classes
CLI_SOURCES := src/main/java/io/github/conao3/leanfran/kotlin/cli
CLI_PACKAGE := io/github/conao3/leanfran/kotlin/cli

# For the annotations of the Kotlin classes, which javac reads; check-deps rejects a reference to it.
STDLIB = $(dir $(realpath $(shell command -v kotlinc)))../lib/kotlin-stdlib.jar

build: jar-cli

# The CLI has the version constants of the compiled Kotlin classes and calls the translator, so it is compiled after them.
jar-cli: jar translate
	rm -rf $(CLI_CLASSES)
	mkdir -p $(CLI_CLASSES)
	javac $(JFLAGS) -cp test-out/classes:$(TRANSLATE_CLASSES):$(JAVA_JAR):$(STDLIB) -d $(CLI_CLASSES) $(CLI_SOURCES)/*.java
	jar --update --file $(JAR) -C $(CLI_CLASSES) . -C $(TRANSLATE_CLASSES) .

check-cli: check-host check-scan check-deps

check-host: build
	../../maint/test-host.sh $(CLI) kotlin

check-scan: build
	$(MAINT)/test-scan.sh $(CLI)

# The CLI runs without kotlin-stdlib and a compiler.
# The public API refers to neither the CLI, kotlin-reflect nor a compiler. test-scan.sh reads the constant pools.
check-deps: build
	jdeps --multi-release 21 -cp test-out/classes:$(TRANSLATE_CLASSES):$(JAVA_JAR) -summary $(CLI_CLASSES)/$(CLI_PACKAGE)/*.class > test-out/cli-deps
	grep -Fq -- '-> java.base' test-out/cli-deps
	! grep -Ev -- '-> (java\.base|test-out/classes|$(TRANSLATE_CLASSES)|$(JAVA_JAR))$$' test-out/cli-deps
	jdeps --multi-release 21 -cp $(JAVA_JAR):$(STDLIB) -verbose:package test-out/classes > test-out/api-deps
	grep -Fq -- '-> kotlin.jvm.internal ' test-out/api-deps
	! grep -E -- '-> (kotlin\.reflect|com\.intellij|org\.jetbrains\.kotlin|io\.github\.conao3\.leanfran\.kotlin\.cli)[. ]' test-out/api-deps

check-verify: check-blocks check-theorems check-freshness

check-blocks: build
	$(MAINT)/test-embed.sh $(CLI)

check-theorems: build
	../../maint/test-theorems.sh $(CLI) kotlin

check-freshness: build
	../../maint/test-freshness.sh $(CLI) kotlin
