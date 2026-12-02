LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)

.PHONY: test verify
test:
	../../../maint/C/test-samples.sh

verify:
	cd verified-clamp && "$(LEANFRAN_CLI)" --lang c check --require proved
	git diff --exit-code -- verified-clamp
