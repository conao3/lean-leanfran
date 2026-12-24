.PHONY: test-scan test-launch

test: test-scan

check-cli: test-launch

test-scan: build
	$(MAINT)/test-scan.sh

test-launch: build
	$(MAINT)/test-launch.sh

# The scripts that every language shares.
.PHONY: test-blocks

check-cli: test-blocks

test-blocks: build
	../../maint/run-parallel.sh \
	    "../../maint/test-theorems.sh $(CLI) elixir" \
	    "../../maint/test-numeric.sh $(CLI) elixir" \
	    "../../maint/test-freshness.sh $(CLI) elixir" \
	    "../../maint/test-host.sh $(CLI) elixir"
