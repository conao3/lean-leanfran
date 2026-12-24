.PHONY: check-publish

check: check-publish

check-publish: build
	$(MAINT)/test-publish.sh
