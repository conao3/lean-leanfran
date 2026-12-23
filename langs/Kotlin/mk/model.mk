# The translation of Kotlin functions and its checks. Included by ../Makefile.
.PHONY: extractor translate check-translate-deps check-model check-launch

EXTRACTOR_CLASSES := test-out/extractor-classes
EXTRACTOR := test-out/extractor.jar
TRANSLATE_CLASSES := test-out/translate-classes
TRANSLATE_SOURCES := src/main/java/io/github/conao3/leanfran/kotlin/cli/translate
COMPILER_LIB = $(dir $(realpath $(shell command -v kotlinc)))../lib

# The plugin uses context parameters, so its language version is that of the compiler.
extractor:
	rm -rf $(EXTRACTOR_CLASSES)
	mkdir -p $(EXTRACTOR_CLASSES)
	kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -language-version 2.5 \
	    -module-name leanfran-kotlin-extractor -Werror -cp $(COMPILER_LIB)/kotlin-compiler.jar \
	    -d $(EXTRACTOR_CLASSES) src/extractor/Extractor.kt
	cp -R src/extractor/META-INF $(EXTRACTOR_CLASSES)/
	jar --create --file $(EXTRACTOR) -C $(EXTRACTOR_CLASSES) .

# Only Extract is compiled with the compiler on the class path, so that no other class can refer to it.
translate: build extractor
	rm -rf $(TRANSLATE_CLASSES)
	mkdir -p $(TRANSLATE_CLASSES)/META-INF/leanfran-kotlin
	javac $(JFLAGS) -cp $(JAVA_JAR) -d $(TRANSLATE_CLASSES) \
	    $(filter-out %/Extract.java,$(wildcard $(TRANSLATE_SOURCES)/*.java))
	javac $(JFLAGS) -cp $(JAVA_JAR):$(COMPILER_LIB)/kotlin-compiler.jar:$(COMPILER_LIB)/kotlin-stdlib.jar \
	    -d $(TRANSLATE_CLASSES) $(TRANSLATE_SOURCES)/Extract.java
	cp $(EXTRACTOR) $(TRANSLATE_CLASSES)/META-INF/leanfran-kotlin/

check-verify: check-translate-deps check-model check-launch

# The embeddable compiler has the classes of com.intellij in another package.
check-translate-deps: translate
	find $(EXTRACTOR_CLASSES) $(TRANSLATE_CLASSES) -name '*.class' | grep -Fq /Extract.class
	! grep -rlE --include='*.class' 'com[./]intellij' $(EXTRACTOR_CLASSES) $(TRANSLATE_CLASSES)

check-model: translate
	$(MAINT)/test-model.sh $(CLI)

check-launch: translate
	$(MAINT)/test-launch.sh $(CLI)
