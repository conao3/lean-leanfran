.PHONY: check-model test-models

check-verify: check-model test-models

check-model: build
	$(MAINT)/test-model.sh

# The translation of functions and the random tests of Leanfran.Testing.
test-models: build
	mix test --warnings-as-errors test/model_translate_test.exs test/testing_test.exs
