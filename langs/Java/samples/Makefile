LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
LEANFRAN_JAVA_JAR ?= $(abspath ../test-out/leanfran-java.jar)
LEANFRAN_JAVA_CLASSPATH := $(LEANFRAN_JAVA_JAR)
export LEANFRAN_CLI LEANFRAN_JAVA_JAR LEANFRAN_JAVA_CLASSPATH

.PHONY: test verify
test: verify
	bash ../../../maint/Java/test-samples.sh

verify:
	cd embed-range && "$(LEANFRAN_CLI)" --lang java check --require proved
	cd verified-clamp && "$(LEANFRAN_CLI)" --lang java check --require proved
	grep -F 'app.Calc.clamp(' verified-clamp/src/app/facts/Facts.java
	cd verified-clamp && java -cp "$(LEANFRAN_JAVA_JAR)" io.github.conao3.leanfran.cli.ModelTester
	git diff --exit-code -- embed-range verified-clamp
