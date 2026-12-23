LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
BUILD := $(or $(MIX_BUILD_ROOT),_build)
OUT := $(abspath ../test-out/$(notdir $(or $(MIX_BUILD_ROOT),default))/samples)
export LEANFRAN_ELIXIR_EBIN := $(if $(filter /%,$(BUILD)),$(BUILD),$(abspath ../$(BUILD)))/dev/lib/leanfran/ebin

GENERATED := sum-to pricing
EMBEDDED := embed-range verified-clamp
SAMPLES := $(GENERATED) $(EMBEDDED)

RUN_sum-to := mix run -e 'SumToSample.main()'
RUN_pricing := mix run -e 'PricingSample.main()'
RUN_embed-range := mix run -e 'EmbedRange.main()'
RUN_verified-clamp := mix test --warnings-as-errors

.PHONY: test verify format format-check $(SAMPLES:%=copy-%) $(SAMPLES:%=test-%) $(EMBEDDED:%=verify-%)

# The samples run in copies, so that generated code and build outputs stay out of the sources.
test: $(SAMPLES:%=test-%)

$(SAMPLES:%=copy-%): copy-%:
	rm -rf "$(OUT)/$*"
	mkdir -p "$(OUT)"
	tar -cf - --exclude=_build --exclude=.lake --exclude=.leanfran --exclude=generated $* | tar -C "$(OUT)" -xf -
	sed -i.bak 's|path: "../.."|path: "$(abspath ..)"|' "$(OUT)/$*/mix.exs"

$(GENERATED:%=test-%): test-%: copy-%
	cd "$(OUT)/$*" && "$(LEANFRAN_CLI)" generate && mix compile --warnings-as-errors && $(RUN_$*)

$(EMBEDDED:%=test-%): test-%: copy-%
	cd "$(OUT)/$*" && "$(LEANFRAN_CLI)" --lang elixir sync && mix compile --warnings-as-errors && $(RUN_$*)

verify: $(EMBEDDED:%=verify-%)
	git diff --exit-code -- $(EMBEDDED)

$(EMBEDDED:%=verify-%): verify-%:
	"$(LEANFRAN_CLI)" --lang elixir check --dir $* --require proved
	"$(LEANFRAN_CLI)" --lang elixir status --dir $* --require proved

format format-check:
	set -e; for sample in $(SAMPLES); do \
		(cd "$$sample" && mix format $(if $(filter format-check,$@),--check-formatted)); \
	done
