LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
OUT := $(abspath ../test-out/samples)
# The subcommands of dart write settings and packages below these directories.
export HOME := $(abspath ../test-out/home)
export PUB_CACHE := $(abspath ../test-out/pub-cache)
DART := dart --suppress-analytics

VERIFIED := embed-range

PRINTS_embed-range := '2: true' '5: true' '6: false' 'rejected $$.ordered'

.PHONY: test verify $(VERIFIED:%=copy-%) $(VERIFIED:%=test-%) $(VERIFIED:%=verify-%)

# The samples run in copies, so that packages and build outputs stay out of the sources.
test: $(VERIFIED:%=test-%)

$(VERIFIED:%=copy-%): copy-%:
	mkdir -p "$(HOME)" "$(PUB_CACHE)" "$(OUT)"
	rm -rf "$(OUT)/$*"
	tar -cf - --exclude=.leanfran --exclude=.dart_tool --exclude=pubspec.lock $* | tar -C "$(OUT)" -xf -
	sed -i.bak 's|path: \.\./\.\.|path: "$(abspath ..)"|' "$(OUT)/$*/pubspec.yaml"
	rm "$(OUT)/$*/pubspec.yaml.bak"

# The committed code runs as it is, and leanfran finds the package that pub selected.
$(VERIFIED:%=test-%): test-%: copy-%
	cd "$(OUT)/$*" && $(DART) pub get --offline && $(DART) analyze --fatal-infos && dart bin/main.dart > "$(OUT)/$*.out"
	printf '%s\n' $(PRINTS_$*) | diff -u - "$(OUT)/$*.out"
	env -u LEANFRAN_DART_CLI "$(LEANFRAN_CLI)" --lang dart status --dir "$(OUT)/$*" --require proved

verify: $(VERIFIED:%=verify-%)
	git diff --exit-code -- $(VERIFIED)
	test -z "$$(git ls-files --others --exclude-standard -- $(VERIFIED))"

$(VERIFIED:%=verify-%): verify-%:
	LEANFRAN_DART_CLI="$(abspath ../bin/leanfran.dart)" "$(LEANFRAN_CLI)" --lang dart check --dir $* --require proved
