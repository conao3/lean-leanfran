LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
OUT := $(abspath ../test-out/samples)

.PHONY: test verify
test:
	mkdir -p "$(OUT)"
	swiftc -swift-version 6 -warnings-as-errors -emit-module -emit-library -static \
		-module-name Leanfran -emit-module-path "$(OUT)/Leanfran.swiftmodule" \
		../Sources/Leanfran/*.swift ../Sources/Leanfran/RT/*.swift -o "$(OUT)/libLeanfran.a"
	set -e; for sample in pricing sum-to; do \
		cp -R "$$sample" "$(OUT)/"; \
		(cd "$(OUT)/$$sample" && "$(LEANFRAN_CLI)" generate && \
			swiftc -swift-version 6 -warnings-as-errors -module-name Example -I .. -L .. -lLeanfran \
			generated/*.swift main.swift -o sample && ./sample); \
	done

	swift run --package-path embed-range Example
	swift run --package-path verified-clamp Example

verify:
	LEANFRAN_SWIFT_CLI="$(abspath ../test-out/leanfran-swift)" "$(LEANFRAN_CLI)" --lang swift check --dir embed-range --require proved
	LEANFRAN_SWIFT_CLI="$(abspath ../test-out/leanfran-swift)" "$(LEANFRAN_CLI)" --lang swift check --dir verified-clamp --require proved
