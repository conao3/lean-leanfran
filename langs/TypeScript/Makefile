# Run the targets inside the dev shell: `nix develop ../..#typescript -c make check`.

.PHONY: install build pack gen-externs externs-check check-fast test test-public test-generate check-cli fuzz typecheck-generated embed-links embed-fixture status test-embed format format-check verify-links verify-fixture check-verify check-samples bench check check-secondary

LEANFRAN := ../../.lake/build/bin/leanfran --lang typescript
PACK_SOURCES := $(shell find src -type f | LC_ALL=C sort) package.json pnpm-lock.yaml pnpm-workspace.yaml tsconfig.json vite.config.ts

install:
	pnpm install --frozen-lockfile

include ../../maint/inputs.mk

build: install
ifeq ($(LEANFRAN_COMPILER_BUILT),)
	lake --dir ../.. build leanfran
endif
	lake build LeanTsTest

pack: install dist/LICENSE

test-out/pack-inputs: FORCE
	$(call write-inputs,command -v vp; node --version; printf '%s\n' $(PACK_SOURCES))

# The license is the last file of dist/.
dist/LICENSE: test-out/pack-inputs $(PACK_SOURCES) ../../LICENSE Makefile | install
	vp pack
	cp ../../LICENSE dist/LICENSE

gen-externs: install
	node ../../maint/TypeScript/gen-externs.ts > LeanTs/RuntimeExterns.lean.tmp
	mv LeanTs/RuntimeExterns.lean.tmp LeanTs/RuntimeExterns.lean

# The committed extern list must match the runtime.
externs-check: gen-externs
	git diff --exit-code -- LeanTs/RuntimeExterns.lean

test: build
	../../maint/TypeScript/test-diff.sh

fuzz: build
	../../maint/TypeScript/fuzz.sh

test-public: build
	../../maint/TypeScript/test-public.sh

test-generate: build pack
	../../maint/test-generate.sh ../../.lake/build/bin/leanfran typescript

check-cli: build pack
	../../maint/test-host.sh ../../.lake/build/bin/leanfran typescript

# Type-check and lint every module the diff-test generated (test-out/ is gitignored, so it is passed explicitly).
typecheck-generated: test test-public fuzz
	vp lint $$(find test-out -name '*.ts' -not -path 'test-out/embed/*' -not -path 'test-out/project/*' -not -path 'test-out/verify/*')

# The fixture imports leanfran and zod (its models are read by importing its modules).
embed-links: install
	mkdir -p test/embed/app/node_modules
	ln -sfn ../../../.. test/embed/app/node_modules/leanfran
	ln -sfn ../../../../node_modules/zod test/embed/app/node_modules/zod

# Regenerate the committed modules of the embedding fixture.
embed-fixture: build pack embed-links
	$(LEANFRAN) sync --dir test/embed/app

# The committed modules of the embedding fixture are fresh (without running Lake).
status: build pack embed-links verify-links
	$(LEANFRAN) status --dir test/embed/app
	$(LEANFRAN) status --dir test/verify/app

test-embed: build pack
	vp test test/embed.test.ts

verify-links: install
	mkdir -p test/verify/app/node_modules
	ln -sfn ../../../.. test/verify/app/node_modules/leanfran
	ln -sfn ../../../../node_modules/zod test/verify/app/node_modules/zod

verify-fixture: build pack verify-links
	$(LEANFRAN) check --dir test/verify/app

# The first version compares the replaced definitions in a new project. The other version runs them in the samples
# whose lock lists functions that replace their specs.
CSIMP = "../../maint/test-csimp.sh ../../.lake/build/bin/leanfran typescript"
check-secondary: CSIMP =

check-verify: build pack
	../../maint/run-parallel.sh test/verify/test.sh $(CSIMP) \
	    "../../maint/test-isolation.sh ../../.lake/build/bin/leanfran typescript" \
	    "../../maint/test-property-parity.sh ../../.lake/build/bin/leanfran typescript" \
	    "../../maint/test-theorems.sh ../../.lake/build/bin/leanfran typescript" \
	    "../../maint/test-numeric.sh ../../.lake/build/bin/leanfran typescript" \
	    "../../maint/test-freshness.sh ../../.lake/build/bin/leanfran typescript"

check-samples: build pack
	$(MAKE) -C samples status
	test -z "$$(git status --porcelain --untracked-files=all -- samples)"
	$(MAKE) -C samples verify test
	git diff --exit-code -- samples
	test -z "$$(git ls-files --others --exclude-standard -- samples)"

bench: build
	lake build oracle-bench
	node samples/bench/bench.ts

format:
	treefmt
	vp fmt

format-check: install
	treefmt --ci
	vp fmt --check

# The checks of the edit loop: the sources and the comparison with Lean's C backend.
check-fast: build format-check externs-check test

check: format-check externs-check test test-public test-generate check-cli fuzz typecheck-generated status build pack verify-links check-verify check-samples
	node --test test/oracle-node.test.mjs
	vp run check

check-secondary: externs-check test test-public test-generate check-cli fuzz typecheck-generated status build pack verify-links check-verify check-samples
	node --test test/oracle-node.test.mjs
