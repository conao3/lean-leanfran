.PHONY: types-fixture test-types test-depth-types test-generate-config

test-generate: test-types test-depth-types test-generate-config

# The Lean project and the generated C++ that both scripts read.
types-fixture: build
	$(MAINT)/types-fixture.sh

test-types: types-fixture
	$(MAINT)/test-types.sh

test-depth-types: types-fixture
	$(MAINT)/test-depth-types.sh

test-generate-config: build
	../../maint/test-generate.sh $(CLI) cpp
