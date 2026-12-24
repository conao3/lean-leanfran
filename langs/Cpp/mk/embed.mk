.PHONY: check-embed check-embed-scan check-embed-project check-embed-freshness check-embed-theorems check-cli-common

check check-secondary: check-embed
check-cli: check-cli-common

check-embed: check-embed-scan check-embed-project check-embed-freshness check-embed-theorems

check-embed-scan: build
	$(MAINT)/test-scan.sh

check-embed-project: build
	$(MAINT)/test-embed.sh

check-embed-freshness: build
	../../maint/test-freshness.sh $(CLI) cpp

check-embed-theorems: build
	../../maint/test-theorems.sh $(CLI) cpp

# The command lines of every language in maint/cli-expect.
check-cli-common: build
	../../maint/test-cli.sh $(CLI)
