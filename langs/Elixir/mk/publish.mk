.PHONY: test-publish

check-cli: test-publish

test-publish: build
	$(MAINT)/test-publish.sh
