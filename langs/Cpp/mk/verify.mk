.PHONY: check-verify-project check-random check-isolation check-parity check-csimp

check-verify: check-verify-project check-random check-isolation check-parity check-csimp

check-verify-project: build
	$(MAINT)/test-verify.sh

check-random: build
	$(MAINT)/test-random.sh

check-isolation: build
	../../maint/test-isolation.sh $(CLI) cpp

check-parity: build
	../../maint/test-property-parity.sh $(CLI) cpp

check-csimp: build
	../../maint/test-csimp.sh $(CLI) cpp
