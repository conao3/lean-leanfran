.PHONY: test-publish test-publish-script

check-cli: test-publish test-publish-script

test-publish: build
	$(MAINT)/test-publish.sh

# publish.sh with a local server in place of hex.pm.
test-publish-script:
	$(MAINT)/test-publish-script.sh
