LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
export LEANFRAN_CLI

SAMPLES := sum-to pricing embed-range embed-orders verified-clamp verified-cart

.PHONY: test verify
test:
	for sample in $(SAMPLES); do bash run.sh "$$sample" main.php || exit 1; done
	cd greet-cli/lean && lake build
	mkdir -p ../test-out/samples
	"$(LEANFRAN_CLI)" --lang php module generate --module-name Greeting --roots main --main main \
		--search-path greet-cli/lean/.lake/build/lib/lean --internal-only \
		--output-file ../test-out/samples/LeanGreeting.php
	bash run.sh greet-cli -d auto_prepend_file=vendor/autoload.php ../../test-out/samples/LeanGreeting.php Ada

verify:
	for sample in verified-clamp verified-cart; do bash run.sh "$$sample" --verify main.php || exit 1; done
	git diff --exit-code -- verified-clamp verified-cart
