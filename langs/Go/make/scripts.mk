.PHONY: prepare-oracles check-scripts check-secondary-scripts

# The Lake targets that the scripts of maint/Go name. They build them again when they run alone; after this target Lake finds
# them up to date, so that scripts that run at the same time do not write to .lake.
prepare-oracles: build
	lake build oracle oracle-control-depth oracle-fuzz oracle-io oracle-public LeanGoTest.Vectors \
	    LeanGoTest.Unsupported LeanGoTest.ControlComplexity LeanGoTest.ControlRace \
	    +LeanGoTest.PublicClient +LeanGoTest.Allocations

# Every script writes to paths of its own in test-out. test-panic.sh is the only one that runs golangci-lint, which
# refuses to run twice at the same time.
ORACLE_SCRIPTS = \
	"bash ../../maint/Go/test-public.sh" \
	"bash ../../maint/Go/test-embed.sh" \
	"bash ../../maint/Go/test-depth.sh" \
	"bash ../../maint/Go/test-io.sh" \
	"bash ../../maint/Go/test-ir-coverage.sh" \
	'bash ../../maint/Go/fuzz.sh "$(SEED)" "$(N)"' \
	"bash ../../maint/Go/test-panic.sh"

# run-parallel.sh starts the scripts in this order, the long ones first.
check-scripts: prepare-oracles
	LEANFRAN_COMPILER_BUILT=1 ../../maint/run-parallel.sh \
	    "bash ../../maint/Go/test-numeric.sh" $(VERIFY_SCRIPTS) $(ORACLE_SCRIPTS) \
	    "../../maint/test-generate.sh ../../.lake/build/bin/leanfran go" \
	    "bash ../../maint/Go/test-diff.sh" \
	    "bash ../../maint/Go/test-publish.sh" \
	    "bash ../../maint/Go/test-determinism.sh" \
	    "../../maint/test-host.sh ../../.lake/build/bin/leanfran go"

check-secondary-scripts: prepare-oracles
	LEANFRAN_COMPILER_BUILT=1 ../../maint/run-parallel.sh \
	    $(ORACLE_SCRIPTS) "bash ../../maint/Go/test-numeric.sh" "bash ../../maint/Go/test-diff.sh"
