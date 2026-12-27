.PHONY: build test test-generate check-samples check-verify check-cli check check-fast \
        format format-check gen-externs externs-check

build:
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake --dir ../.. build leanfran
endif
	lake build elisp-oracle Bridge

check check-fast: format-check test

test test-generate check-samples check-verify check-cli: build
	bash ../../maint/Elisp/test.sh

format format-check:
	emacs -Q --batch Test.el --eval '(progn (check-parens) (indent-region (point-min) (point-max)) (if (equal "$@" "format") (save-buffer) (when (buffer-modified-p) (error "Run make format"))))'

gen-externs externs-check:
