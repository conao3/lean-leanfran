SAMPLES := todo-cli word-count roman-numerals verified-clojure sorted-search inventory generic-search typed-schemas

EMBEDDED := todo-cli word-count typed-schemas
LEANFRAN := $(abspath ../../../.lake/build/bin/leanfran) --lang clojure

.PHONY: sync
sync:
	for s in $(EMBEDDED); do $(LEANFRAN) sync --dir $$s || exit 1; done

.PHONY: status
status:
	for s in $(EMBEDDED); do $(LEANFRAN) status --dir $$s || exit 1; done

.PHONY: test
test:
	for s in $(SAMPLES); do $(MAKE) -C $$s test || exit 1; done
