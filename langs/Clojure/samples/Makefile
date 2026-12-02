SAMPLES := todo-cli word-count roman-numerals verified-clojure sorted-search inventory generic-search typed-schemas

EMBEDDED := todo-cli word-count verified-clojure sorted-search inventory generic-search typed-schemas
LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
LEANFRAN := "$(LEANFRAN_CLI)" --lang clojure

.PHONY: sync
sync:
	for s in $(EMBEDDED); do $(LEANFRAN) sync --dir $$s || exit 1; done

.PHONY: status
status:
	for s in $(EMBEDDED); do $(LEANFRAN) status --dir $$s || exit 1; done

.PHONY: verify
verify:
	for s in $(EMBEDDED); do $(LEANFRAN) check --require proved --dir $$s || exit 1; done
	$(MAKE) -C roman-numerals verify
	git diff --exit-code -- $(EMBEDDED) roman-numerals

.PHONY: test
test:
	for s in $(SAMPLES); do $(MAKE) -C $$s test || exit 1; done
