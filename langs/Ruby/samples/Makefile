LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
export LEANFRAN_RUBY_LIB := $(abspath ../lib)
.PHONY: test verify
test:
	cd verified-clamp && "$(LEANFRAN_CLI)" --lang ruby sync && ruby -I../../lib main.rb
	cd embed-range && "$(LEANFRAN_CLI)" --lang ruby sync && ruby -I../../lib main.rb
	cd pricing && "$(LEANFRAN_CLI)" generate && ruby --disable-gems -I../../lib main.rb
	cd sum-to && "$(LEANFRAN_CLI)" generate && ruby --disable-gems -I../../lib main.rb

verify:
	cd verified-clamp && "$(LEANFRAN_CLI)" --lang ruby check --require proved
	cd embed-range && "$(LEANFRAN_CLI)" --lang ruby check --require proved
