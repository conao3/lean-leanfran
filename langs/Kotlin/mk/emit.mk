# The code of the IR functions, compared with the native program. Included by ../Makefile, whose test-serial has the
# scripts that measure the stack depth and the time.
.PHONY: oracle test-emit

test: test-emit

oracle:
	lake build LeanKotlinTest kotlin-oracle

EMIT_SCRIPTS = $(MAINT)/test-determinism.sh && $(MAINT)/test-diff.sh
test-emit: build oracle
	$(EMIT_SCRIPTS)
