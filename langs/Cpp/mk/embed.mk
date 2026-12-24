.PHONY: check-embed check-embed-scan check-embed-project check-embed-blocks check-cli-common

check secondary: check-embed
check-cli: check-cli-common

check-embed: check-embed-scan check-embed-project check-embed-blocks

check-embed-scan: build
	$(MAINT)/test-scan.sh

check-embed-project: build
	$(MAINT)/test-embed.sh

# The scripts that every language shares.
check-embed-blocks: build
	../../maint/run-parallel.sh \
	    "../../maint/test-theorems.sh $(CLI) cpp" \
	    "../../maint/test-numeric.sh $(CLI) cpp" \
	    "../../maint/test-freshness.sh $(CLI) cpp"

# The command line of C++. maint/test-cli.sh checks those of every language.
check-cli-common: build
	$(MAINT)/test-cli.sh $(CLI)
