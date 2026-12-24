LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)

.PHONY: test verify
test:
	../../../maint/Cpp/test-samples.sh

verify:
	cd verified-clamp && "$(LEANFRAN_CLI)" --lang cpp check --require proved
	git diff --exit-code -- verified-clamp
	test -z "$$(git ls-files --others --exclude-standard -- verified-clamp)"
