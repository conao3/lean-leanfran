LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
export LEANFRAN_CLI

SAMPLES := $(patsubst %/expected.txt,%,$(wildcard */expected.txt steps/*/expected.txt))

.PHONY: test verify
test:
	for sample in $(SAMPLES); do ./run.sh "$$sample" || exit 1; done

verify:
	cd verified-python && uv run --project .. \
		"$(LEANFRAN_CLI)" --lang python check --require proved
	git diff --exit-code -- verified-python
