# The public types and functions, and `leanfran generate`. Included by ../Makefile.
.PHONY: test-types test-project

test: test-types

TYPES_SCRIPTS = $(MAINT)/test-boundaries.sh && $(MAINT)/test-consumer.sh && $(MAINT)/test-bypass.sh
test-types: build
	$(TYPES_SCRIPTS)

test-generate: test-project

PROJECT_SCRIPTS = ../../maint/test-generate.sh $(CLI) kotlin
test-project: build
	$(PROJECT_SCRIPTS)
