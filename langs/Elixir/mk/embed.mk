.PHONY: test-scan test-launch

test: test-scan

check-cli: test-launch

test-scan: build
	$(MAINT)/test-scan.sh

test-launch: build
	$(MAINT)/test-launch.sh
