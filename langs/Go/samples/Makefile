LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
export LEANFRAN_CLI

VERIFIED := verified-clamp verified-nibble

.PHONY: test verify
test:
	$(MAKE) -C .. -f make/samples.mk check-samples
	cd embed-range && go run .
	cd embed-models && go run .
	for sample in $(VERIFIED); do (cd "$$sample" && go test ./...) || exit 1; done

verify:
	for sample in $(VERIFIED); do "$(LEANFRAN_CLI)" --lang go check --require proved --dir "$$sample" || exit 1; done
	git diff --exit-code -- $(VERIFIED)
