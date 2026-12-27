.PHONY: check-verify-scripts check-verify-project check-random

check-verify: check-verify-scripts

check-verify-project: build
	$(MAINT)/test-verify.sh

check-random: build
	$(MAINT)/test-random.sh

# The programs in Lean that the scripts run. The scripts start at the same time, so none of them may build a module.
VERIFY_MODULES := LeanCppLib LeanCppTest.Lex.Main LeanCppTest.Verify.Model LeanCppTest.Verify.Main \
	LeanCppTest.Verify.Flags

# maint/test-csimp.sh checks which functions replace their specs, and this does not depend on the GCC. test-samples.sh
# compiles a replacement with the secondary GCC, and checks that it rejects one after a change of the signature.
CSIMP_SCRIPT = "../../maint/test-csimp.sh $(CLI) cpp"
ifeq ($(LEANFRAN_CPP_SECONDARY),1)
CSIMP_SCRIPT =
endif

# These scripts start no compiler of GCC.
VERIFY_SCRIPT = "$(MAINT)/test-verify.sh"
CLANG_SCRIPTS = "$(MAINT)/test-lex.sh" "$(MAINT)/test-flags.sh"
ifeq ($(CPP_SAME_CLANG),1)
VERIFY_SCRIPT =
CLANG_SCRIPTS =
endif

# JOBS sets the number of scripts at a time, and that of the cases of test-verify.sh, which takes the longest. The
# scripts of maint/ are those that every language shares.
check-verify-scripts: build
	lake build $(VERIFY_MODULES)
	../../maint/run-parallel.sh --jobs $(or $(JOBS),3) \
	    $(VERIFY_SCRIPT) \
	    $(CSIMP_SCRIPT) \
	    "../../maint/test-isolation.sh $(CLI) cpp" \
	    "../../maint/test-property-parity.sh $(CLI) cpp" \
	    "$(MAINT)/test-random.sh" \
	    "$(MAINT)/test-translate.sh" \
	    "$(MAINT)/test-model.sh" \
	    $(CLANG_SCRIPTS)
