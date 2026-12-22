# The public types, JSON, schemas and IO of generated code, and `leanfran generate`.
.PHONY: test-boundaries test-project

test: test-boundaries

test-generate: test-project

test-boundaries: build
	$(MAINT)/test-boundaries.sh

test-project: build
	bash ../../maint/test-generate.sh $(CLI) elixir
