LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
LEANFRAN_JAVA_JAR ?= $(abspath ../test-out/leanfran-java.jar)
LEANFRAN_JAVA_CLASSPATH := $(LEANFRAN_JAVA_JAR)
export LEANFRAN_CLI LEANFRAN_JAVA_JAR LEANFRAN_JAVA_CLASSPATH

.PHONY: test verify
test:
	bash ../../../maint/Java/test-samples.sh

verify:
	cd embed-range && "$(LEANFRAN_CLI)" --lang java check --require proved
	git diff --exit-code -- embed-range
