.PHONY: test-types test-depth-types test-generate-config

test-generate: test-types test-depth-types test-generate-config

test-types: build
	$(MAINT)/test-types.sh

test-depth-types: build
	$(MAINT)/test-depth-types.sh

test-generate-config: build
	../../maint/test-generate.sh $(CLI) cpp
