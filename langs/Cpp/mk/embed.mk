.PHONY: check-embed-scan check-embed-project check-embed-blocks check-cli-common

check-cli: check-cli-common

check-embed-scan: build
	$(MAINT)/test-scan.sh

# The scan, which starts no compiler of GCC, and the scripts that every language shares. Those write test-out/block/.
SCAN_SCRIPT = "$(MAINT)/test-scan.sh"
ifeq ($(CPP_SAME_CLANG),1)
SCAN_SCRIPT =
endif
EMBED_BLOCK_SCRIPTS = "../../maint/test-freshness.sh $(CLI) cpp" "../../maint/test-theorems.sh $(CLI) cpp" \
	$(SCAN_SCRIPT) "../../maint/test-numeric.sh $(CLI) cpp"

EMBED_PARALLEL = ../../maint/run-parallel.sh --jobs $(or $(JOBS),4)

# test-embed.sh builds a project with Make and CMake, three builds at a time, and writes in a temporary directory only.
check-embed: build
	$(EMBED_PARALLEL) "$(MAINT)/test-embed.sh" $(EMBED_BLOCK_SCRIPTS)

# The two parts of `check-embed`.
check-embed-project: build
	$(MAINT)/test-embed.sh

check-embed-blocks: build
	$(EMBED_PARALLEL) $(EMBED_BLOCK_SCRIPTS)

# The command line of C++, which starts no compiler. maint/test-cli.sh checks those of every language.
check-cli-common: build
ifneq ($(CPP_SAME_CLANG),1)
	$(MAINT)/test-cli.sh $(CLI)
endif
