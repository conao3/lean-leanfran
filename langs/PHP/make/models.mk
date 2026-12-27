CHECK_TARGETS += check-embed-static

.PHONY: test-embed-samples test-embed-static check-embed-static

check-samples: test-embed-samples

test-embed-samples: build
	$(show-php-version)
	time bash ../../maint/PHP/test-embed-samples.sh

define embed-static
	$(show-php-version)
	time bash ../../maint/PHP/test-embed-static.sh
endef

test-embed-static: test-embed test-embed-samples
	$(embed-static)

# test-embed-static in `check`, where check-scripts runs test-embed.sh.
check-embed-static: check-scripts test-embed-samples
	$(embed-static)
