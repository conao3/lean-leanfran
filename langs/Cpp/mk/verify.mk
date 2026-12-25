.PHONY: check-verify-project check-random check-proofs

check-verify: check-verify-project check-random check-proofs

check-verify-project: build
	$(MAINT)/test-verify.sh

check-random: build
	$(MAINT)/test-random.sh

# The scripts that every language shares.
check-proofs: build
	../../maint/run-parallel.sh \
	    "../../maint/test-csimp.sh $(CLI) cpp" \
	    "../../maint/test-isolation.sh $(CLI) cpp" \
	    "../../maint/test-property-parity.sh $(CLI) cpp"
