CHECK_TARGETS += check-cli

.PHONY: check-cli

check-cli: build vendor/autoload.php
	$(show-php-version)
	bash ../../maint/test-host.sh ../../.lake/build/bin/leanfran php
