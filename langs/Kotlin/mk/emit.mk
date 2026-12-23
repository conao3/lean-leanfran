# The code of the IR functions, compared with the native program.
.PHONY: oracle test-emit

test: test-emit

oracle:
	lake build LeanKotlinTest kotlin-oracle

test-emit: build oracle
	$(MAINT)/test-determinism.sh
	$(MAINT)/test-diff.sh
	$(MAINT)/test-depth.sh
	$(MAINT)/test-complexity.sh
