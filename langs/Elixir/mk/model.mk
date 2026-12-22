.PHONY: check-model

check-verify: check-model

check-model: build
	$(MAINT)/test-model.sh
