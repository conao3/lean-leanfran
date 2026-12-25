CHECK_TARGETS += check-verify

.PHONY: verify-fixture check-verify test-replaced

verify-fixture: vendor/autoload.php build
	bash ../../maint/PHP/setup-verify.sh

test-replaced: vendor/autoload.php build
	$(show-php-version)
	bash ../../maint/PHP/test-replaced.sh

# test-verify.sh needs several gigabytes of memory, so it runs alone.
check-verify: test-verify-pbt
	$(show-php-version)
	time bash ../../maint/PHP/test-verify.sh
	../../maint/run-parallel.sh \
	    "../../maint/test-csimp.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-isolation.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-property-parity.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-theorems.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-numeric.sh ../../.lake/build/bin/leanfran php" \
	    "../../maint/test-freshness.sh ../../.lake/build/bin/leanfran php"
