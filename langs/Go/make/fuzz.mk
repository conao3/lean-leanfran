.PHONY: fuzz

SEED ?= 1
N ?= 2000

fuzz:
	bash ../../maint/Go/fuzz.sh "$(SEED)" "$(N)"
