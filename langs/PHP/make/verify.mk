CHECK_TARGETS += check-verify

.PHONY: verify-fixture check-verify

verify-fixture: vendor/autoload.php build
	bash ../../maint/PHP/setup-verify.sh

check-verify: test-verify-pbt
	$(show-php-version)
	time bash ../../maint/PHP/test-verify.sh
	bash ../../maint/PHP/test-replaced.sh
	bash ../../maint/test-theorems.sh ../../.lake/build/bin/leanfran php
	bash ../../maint/test-isolation.sh ../../.lake/build/bin/leanfran php
	bash ../../maint/test-freshness.sh ../../.lake/build/bin/leanfran php
	bash ../../maint/test-property-parity.sh ../../.lake/build/bin/leanfran php
	bash ../../maint/test-csimp.sh ../../.lake/build/bin/leanfran php
