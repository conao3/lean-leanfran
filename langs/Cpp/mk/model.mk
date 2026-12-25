.PHONY: check-lex check-model check-translate check-flags

# Single scripts of `check-verify`, which verify.mk runs together.
check-lex:
	$(MAINT)/test-lex.sh

check-model:
	$(MAINT)/test-model.sh

check-translate:
	$(MAINT)/test-translate.sh

check-flags:
	$(MAINT)/test-flags.sh
