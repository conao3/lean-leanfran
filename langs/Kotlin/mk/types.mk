# The public types and functions, and `leanfran generate`. Included by ../Makefile.
.PHONY: test-types test-project

test: test-types

test-types: build
	$(MAINT)/test-boundaries.sh
	$(MAINT)/test-consumer.sh
	$(MAINT)/test-bypass.sh

test-generate: test-project

test-project: build
	../../maint/test-generate.sh $(CLI) kotlin
