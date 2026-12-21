LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
.PHONY: test verify
test:
	cd pricing && "$(LEANFRAN_CLI)" generate && ruby --disable-gems -I../../lib main.rb
	cd sum-to && "$(LEANFRAN_CLI)" generate && ruby --disable-gems -I../../lib main.rb

verify:
