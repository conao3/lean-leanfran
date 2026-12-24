.PHONY: check-lex check-model check-translate check-flags

check-verify: check-lex check-model check-translate check-flags

check-lex:
	$(MAINT)/test-lex.sh

check-model:
	$(MAINT)/test-model.sh

check-translate:
	$(MAINT)/test-translate.sh

check-flags:
	$(MAINT)/test-flags.sh
