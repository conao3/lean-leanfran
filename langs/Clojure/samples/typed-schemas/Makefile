.PHONY: all
all: test

# Regenerate .clj-kondo/leanfran/types/config.edn from the signatures.
.PHONY: kondo-config
kondo-config:
	clojure -M -e "(require 'accounts.core 'leanfran.types) (leanfran.types/write-kondo-config! ['accounts.core])"

.PHONY: run
run:
	clojure -M -m accounts.main

.PHONY: test
test: kondo-config
	git diff --exit-code -- .clj-kondo/leanfran/types/config.edn
	./test.sh
