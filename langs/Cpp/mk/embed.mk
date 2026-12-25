.PHONY: check-embed-scan check-embed-project check-embed-blocks check-cli-common

check-cli: check-cli-common

check-embed: check-embed-project check-embed-blocks

check-embed-scan: build
	$(MAINT)/test-scan.sh

# This script runs three builds at a time, so it runs on its own.
check-embed-project: build
	$(MAINT)/test-embed.sh

# The scan and the scripts that every language shares.
check-embed-blocks: build
	../../maint/run-parallel.sh --jobs 2 \
	    "../../maint/test-freshness.sh $(CLI) cpp" \
	    "../../maint/test-theorems.sh $(CLI) cpp" \
	    "$(MAINT)/test-scan.sh" \
	    "../../maint/test-numeric.sh $(CLI) cpp"

# The command line of C++. maint/test-cli.sh checks those of every language.
check-cli-common: build
	$(MAINT)/test-cli.sh $(CLI)
