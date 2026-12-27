.PHONY: prepare-oracles check-scripts check-secondary-scripts

# The Lake targets that the scripts below name. They build them again when they run alone; after this target Lake finds
# them up to date, so that scripts that run at the same time do not write to .lake.
prepare-oracles: build
	lake build LeanPhpTest
	lake build oracle oracle-control-depth oracle-fuzz oracle-io

# Every script writes to paths of its own in test-out.
ORACLE_SCRIPTS = \
	"time bash ../../maint/PHP/test-embed.sh" \
	"bash ../../maint/PHP/test-depth.sh" \
	"bash ../../maint/PHP/test-io.sh" \
	"bash ../../maint/PHP/test-diff.sh" \
	"bash ../../maint/PHP/test-ir-coverage.sh" \
	"bash ../../maint/PHP/fuzz.sh"

# run-parallel.sh starts the scripts in this order, the long ones first.
check-scripts: vendor/autoload.php prepare-oracles
	$(show-php-version)
	LEANFRAN_COMPILER_BUILT=1 ../../maint/run-parallel.sh \
	    "bash ../../maint/PHP/test-numeric.sh" $(VERIFY_SCRIPTS) \
	    "bash ../../maint/PHP/test-replaced.sh" \
	    "bash ../../maint/test-generate.sh ../../.lake/build/bin/leanfran php" $(ORACLE_SCRIPTS) \
	    "bash ../../maint/test-host.sh ../../.lake/build/bin/leanfran php" \
	    "bash ../../maint/PHP/test-publish.sh"

check-secondary-scripts: vendor/autoload.php prepare-oracles
	$(show-php-version)
	LEANFRAN_COMPILER_BUILT=1 ../../maint/run-parallel.sh \
	    "bash ../../maint/PHP/test-replaced.sh" "bash ../../maint/PHP/test-numeric.sh" $(ORACLE_SCRIPTS)
