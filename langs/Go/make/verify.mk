.PHONY: check-verify test-verify-samples

GO_SOURCES += lean/assets.go leanfrantest testdata/verify/states/states.go testdata/verify/translation testdata/verify/properties testdata/verify/refused testdata/verify/operations testdata/verify/replace testdata/verify/model/model_test.go samples/verified-clamp/clamp.go samples/verified-nibble/nibble.go
CHECK_TARGETS += check-verify

check-verify: build
	go test ./leanfrantest
	../../maint/run-parallel.sh \
	    "bash ../../maint/Go/test-verify.sh" \
	    "../../maint/test-csimp.sh ../../.lake/build/bin/leanfran go" \
	    "bash ../../maint/Go/test-verify-replace.sh" \
	    "bash ../../maint/Go/test-verify-random.sh" \
	    "../../maint/test-isolation.sh ../../.lake/build/bin/leanfran go" \
	    "../../maint/test-property-parity.sh ../../.lake/build/bin/leanfran go" \
	    "../../maint/test-theorems.sh ../../.lake/build/bin/leanfran go" \
	    "../../maint/test-numeric.sh ../../.lake/build/bin/leanfran go" \
	    "../../maint/test-freshness.sh ../../.lake/build/bin/leanfran go"

check-samples: test-verify-samples

test-verify-samples: build
	bash ../../maint/Go/test-verify-samples.sh
