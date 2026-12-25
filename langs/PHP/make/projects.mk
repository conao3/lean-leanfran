.PHONY: test-projects

GENERATE_SCRIPT = "bash ../../maint/test-generate.sh ../../.lake/build/bin/leanfran php"
check-secondary: GENERATE_SCRIPT =

# These scripts have projects of their own and do not build the Lake package of this directory.
test-projects: build vendor/autoload.php
	$(show-php-version)
	../../maint/run-parallel.sh \
	    "bash ../../maint/PHP/test-numeric.sh" \
	    "bash ../../maint/PHP/test-replaced.sh" $(GENERATE_SCRIPT)
