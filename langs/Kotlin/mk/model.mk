# The translation of Kotlin functions and its checks. Included by ../Makefile.
.PHONY: translate check-translate-deps check-model check-launch check-contracts check-shared

EXTRACTOR_CLASSES := test-out/extractor-classes
EXTRACTOR := test-out/extractor.jar
TRANSLATE_SOURCES := src/main/java/io/github/conao3/leanfran/kotlin/cli/translate
COMPILER_LIB = $(dir $(realpath $(shell command -v kotlinc)))../lib

# The time of the entries in the extractor JAR, as project.build.outputTimestamp in pom.xml.
EXTRACTOR_DATE := 2026-01-01T00:00:00Z

# The plugin uses context parameters, so its language version is that of the compiler.
# The entries are sorted and have a fixed time, so that equal classes give equal bytes.
$(EXTRACTOR): $(COMPILERS) $(EXTRACTOR_SOURCES)
	rm -rf $(EXTRACTOR_CLASSES)
	mkdir -p $(EXTRACTOR_CLASSES)
	kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -language-version 2.5 \
	    -module-name leanfran-kotlin-extractor -Werror -cp $(COMPILER_LIB)/kotlin-compiler.jar \
	    -d $(EXTRACTOR_CLASSES) src/extractor/Extractor.kt
	cp -R src/extractor/META-INF $(EXTRACTOR_CLASSES)/
	cd $(EXTRACTOR_CLASSES) && find . -type f | LC_ALL=C sort | sed 's|^\./||' > ../extractor-entries
	cd $(EXTRACTOR_CLASSES) && jar --create --no-manifest --date=$(EXTRACTOR_DATE) --file ../extractor.jar @../extractor-entries

# Only Extract is compiled with the compiler on the class path, so that no other class can refer to it.
$(TRANSLATE_CLASSES).built: $(COMPILERS) $(JAVA_JAR) $(EXTRACTOR) $(CLI_SOURCES)
	rm -rf $(TRANSLATE_CLASSES)
	mkdir -p $(TRANSLATE_CLASSES)/META-INF/leanfran-kotlin
	javac $(JFLAGS) -cp $(JAVA_JAR) -d $(TRANSLATE_CLASSES) \
	    $(filter-out %/Extract.java,$(wildcard $(TRANSLATE_SOURCES)/*.java))
	javac $(JFLAGS) -cp $(JAVA_JAR):$(COMPILER_LIB)/kotlin-compiler.jar:$(COMPILER_LIB)/kotlin-stdlib.jar \
	    -d $(TRANSLATE_CLASSES) $(TRANSLATE_SOURCES)/Extract.java
	cp $(EXTRACTOR) $(TRANSLATE_CLASSES)/META-INF/leanfran-kotlin/
	touch $@

translate: jar

check-verify: check-translate-deps check-launch

# The embeddable compiler has the classes of com.intellij in another package.
check-translate-deps: build
	find $(EXTRACTOR_CLASSES) $(TRANSLATE_CLASSES) -name '*.class' | grep -Fq /Extract.class
	! grep -rlE --include='*.class' 'com[./]intellij' $(EXTRACTOR_CLASSES) $(TRANSLATE_CLASSES)

check-model: build
	$(MAINT)/test-model.sh $(CLI)

check-launch: build
	$(MAINT)/test-launch.sh $(CLI)

check-contracts: build
	$(MAINT)/test-contracts.sh $(CLI)

check-verify: check-shared

# The first version compares the replaced definitions in a new project. The other version runs them in the samples
# whose lock lists functions that replace their specs.
CSIMP = "../../maint/test-csimp.sh $(CLI) kotlin"
check-secondary: CSIMP =

# The scripts of the blocks and the models, and those that every language shares, each in a directory of its own.
check-shared: build
	../../maint/run-parallel.sh $(CSIMP) \
	    "$(MAINT)/test-contracts.sh $(CLI)" \
	    "$(MAINT)/test-embed.sh $(CLI)" \
	    "$(MAINT)/test-model.sh $(CLI)" \
	    "../../maint/test-isolation.sh $(CLI) kotlin" \
	    "../../maint/test-property-parity.sh $(CLI) kotlin" \
	    "../../maint/test-theorems.sh $(CLI) kotlin" \
	    "../../maint/test-numeric.sh $(CLI) kotlin" \
	    "../../maint/test-freshness.sh $(CLI) kotlin"
