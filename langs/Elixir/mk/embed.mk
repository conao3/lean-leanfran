.PHONY: test-scan test-launch

test: test-scan

check-cli: test-launch

test-scan: build
	$(MAINT)/test-scan.sh

test-launch: build
	$(MAINT)/test-launch.sh

# The scripts that every language shares.
.PHONY: test-host test-theorems test-freshness

check-cli: test-host test-theorems test-freshness

test-host: build
	bash ../../maint/test-host.sh $(CLI) elixir

test-theorems: build
	bash ../../maint/test-theorems.sh $(CLI) elixir

test-freshness: build
	bash ../../maint/test-freshness.sh $(CLI) elixir
