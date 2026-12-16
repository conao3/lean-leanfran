LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
LEANFRAN_JAVA_JAR ?= $(abspath ../test-out/leanfran-java.jar)
export LEANFRAN_CLI LEANFRAN_JAVA_JAR

.PHONY: test verify
test:
	bash ../../../maint/Java/test-samples.sh

verify:
