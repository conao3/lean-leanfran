.PHONY: check-model test-models test-contracts verify-samples test-isolation test-csimp test-property-parity

check-verify: check-model test-models test-contracts verify-samples test-isolation test-csimp test-property-parity

check-model: build
	$(MAINT)/test-model.sh

# The translation of functions and the random tests of Leanfran.Testing.
test-models: build
	mix test --warnings-as-errors test/model_translate_test.exs test/testing_test.exs

test-contracts: build
	$(MAINT)/test-contracts.sh

# The committed outputs, manifests and locks of the samples.
verify-samples: build
	$(MAKE) -C samples -j2 verify

# The scripts that every language shares.
test-isolation: build
	bash ../../maint/test-isolation.sh $(CLI) elixir

test-csimp: build
	bash ../../maint/test-csimp.sh $(CLI) elixir

test-property-parity: build
	bash ../../maint/test-property-parity.sh $(CLI) elixir
