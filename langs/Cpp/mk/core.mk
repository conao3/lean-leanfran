.PHONY: test-core test-emit test-depth

test: test-core test-emit test-depth
check: externs-check

test-core:
	$(MAINT)/test-core.sh

test-emit:
	$(MAINT)/test-emit.sh

test-depth:
	$(MAINT)/test-depth.sh

gen-externs: core-gen-externs
externs-check: core-externs-check

.PHONY: core-gen-externs core-externs-check
core-gen-externs:
	$(MAINT)/gen-externs

core-externs-check:
	$(MAINT)/gen-externs --check
