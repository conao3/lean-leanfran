CHECK_TARGETS += test-verify

.PHONY: verify-fixture check-verify test-verify test-replaced

verify-fixture: vendor/autoload.php build
	bash ../../maint/PHP/setup-verify.sh

test-replaced: vendor/autoload.php build
	$(show-php-version)
	bash ../../maint/PHP/test-replaced.sh

# test-verify.sh needs several gigabytes of memory, so it runs alone.
test-verify: test-verify-pbt
	$(show-php-version)
	time bash ../../maint/PHP/test-verify.sh

VERIFY_SCRIPTS = \
	    "../../maint/test-csimp.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-isolation.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-property-parity.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-theorems.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-numeric.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-freshness.sh ../../.lake/build/bin/leanfran php"

check-verify: test-verify
	../../maint/run-parallel.sh $(VERIFY_SCRIPTS)
