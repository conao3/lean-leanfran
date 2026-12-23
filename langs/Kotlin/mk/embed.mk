# The host CLI, the checks of the scan command and those of the embedded blocks. Included by ../Makefile.
.PHONY: check-host check-scan check-deps check-blocks check-theorems check-freshness

CLI_PACKAGE := io/github/conao3/leanfran/kotlin/cli

# For the annotations of the Kotlin classes, which javac reads; check-deps rejects a reference to it.
STDLIB = $(dir $(realpath $(shell command -v kotlinc)))../lib/kotlin-stdlib.jar

# The CLI has the version constants of the compiled Kotlin classes and calls the translator, so it is compiled after them.
$(CLI_CLASSES).built: $(COMPILERS) $(JAVA_JAR) $(API_CLASSES).built $(TRANSLATE_CLASSES).built $(CLI_SOURCES)
	rm -rf $(CLI_CLASSES)
	mkdir -p $(CLI_CLASSES)
	javac $(JFLAGS) -cp $(API_CLASSES):$(TRANSLATE_CLASSES):$(JAVA_JAR):$(STDLIB) -d $(CLI_CLASSES) \
	    $(filter src/main/java/$(CLI_PACKAGE)/%.java,$(filter-out $(TRANSLATE_SOURCES)/%,$(CLI_SOURCES)))
	touch $@

check-cli: check-host check-scan check-deps

check-host: build
	../../maint/test-host.sh $(CLI) kotlin

check-scan: build
	$(MAINT)/test-scan.sh $(CLI)

# The CLI runs without kotlin-stdlib and a compiler.
# The public API refers to neither the CLI, kotlin-reflect nor a compiler. test-scan.sh reads the constant pools.
check-deps: build
	jdeps --multi-release 21 -cp $(API_CLASSES):$(TRANSLATE_CLASSES):$(JAVA_JAR) -summary $(CLI_CLASSES)/$(CLI_PACKAGE)/*.class > test-out/cli-deps
	grep -Fq -- '-> java.base' test-out/cli-deps
	! grep -Ev -- '-> (java\.base|$(API_CLASSES)|$(TRANSLATE_CLASSES)|$(JAVA_JAR))$$' test-out/cli-deps
	jdeps --multi-release 21 -cp $(JAVA_JAR):$(STDLIB) -verbose:package $(API_CLASSES) > test-out/api-deps
	grep -Fq -- '-> kotlin.jvm.internal ' test-out/api-deps
	! grep -E -- '-> (kotlin\.reflect|com\.intellij|org\.jetbrains\.kotlin|io\.github\.conao3\.leanfran\.kotlin\.cli)[. ]' test-out/api-deps

check-verify: check-blocks check-theorems check-freshness

check-blocks: build
	$(MAINT)/test-embed.sh $(CLI)

check-theorems: build
	../../maint/test-theorems.sh $(CLI) kotlin

check-freshness: build
	../../maint/test-freshness.sh $(CLI) kotlin
