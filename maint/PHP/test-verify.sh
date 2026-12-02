#!/usr/bin/env bash
set -euo pipefail

compiler="$(realpath ../../.lake/build/bin/leanfran)"
app="$(realpath -m test-out/verify)"
cd "$app"

workspace="$app/.leanfran/php/workspace"
cp Oracle.lean Semantics.lean "$workspace/"
cat >> "$workspace/lakefile.toml" <<'TOML'

[[lean_lib]]
name = "Semantics"

[[lean_exe]]
name = "verify-oracle"
root = "Oracle"
TOML
generate_semantics() {
    local class roots=()
    for class in Grid Names.Names; do
        mapfile -t -O "${#roots[@]}" roots < <(sed -nE "s/^    public static function (\w+)\(.*/LeanPhpModel.App.$class.\1/p" "$app/src/${class//.//}.php")
    done
    lake env "$compiler" --lang php module generate --internal-only --module-name Semantics --class 'Verification\Semantics' \
        --roots "${roots[@]}" LeanPhpModel.App.Names.difference \
        Php.add Php.sub Php.mul Php.neg Php.abs Php.intdiv Php.mod Php.fdiv Php.strlen Php.concat \
        Semantics.intCompare Semantics.intMin Semantics.intMax Semantics.floatCompare Semantics.boolCompare Semantics.stringEqual \
        Semantics.index Semantics.count Semantics.matchOne Semantics.floatAdd Semantics.floatSub Semantics.floatMul \
        Semantics.floatNeg Semantics.floatAbs Semantics.natOption Semantics.integerCompare Semantics.intFloat --output-file "$app/Generated.php" > "$app/generated.json"
}
(
    cd "$workspace"
    lake build verify-oracle +Semantics
    .lake/build/bin/verify-oracle > "$app/lean-native.out"
    generate_semantics

)
php native.php > php-native.out
diff -u lean-native.out php-native.out
php ../../tests/Verify/operations.php "$app/Generated.php"

(
    cd "$workspace"
    model=LeanPhpLib/Php.lean
    cp "$model" "$app/original-Php.lean"
    trap 'cp "$app/original-Php.lean" "$model"' EXIT
    sed -i 's/checked (a + b)/checked (a - b)/' "$model"
    lake build +Semantics
    generate_semantics
    code=0
    php "$app/../../tests/Verify/operations.php" "$app/Generated.php" > "$app/mutation.out" 2>&1 || code=$?
    test "$code" != 0
    grep -Fq 'RuntimeException: add' "$app/mutation.out"
    cp "$app/original-Php.lean" "$model"
    lake build +Semantics
    generate_semantics
)
php ../../tests/Verify/operations.php "$app/Generated.php"
printf 'Arithmetic model mutation detected and restored.\n'

check_result() {
    local expected="$1" file="$2" code=0
    "$compiler" --lang php check --require proved > "$file" 2>&1 || code=$?
    if [[ "$code" != "$expected" ]]; then
        cat "$file"
        printf 'Expected check exit %s, got %s\n' "$expected" "$code" >&2
        exit 1
    fi
}

php_only="$app-php-only"
mkdir -p "$php_only"
ln -sf "$(command -v php)" "$php_only/php"
ln -sf "$(command -v sha256sum)" "$php_only/sha256sum"
PATH="$php_only" "$compiler" --lang php status > status-fresh.out
grep -Fx 'App\Calc\clamp [refines]: proved' status-fresh.out

sed -i '0,/if (\$x < \$lo)/s//if ($x > $lo)/' src/Calc.php
code=0
PATH="$php_only" "$compiler" --lang php status > status-stale.out || code=$?
test "$code" = 1
grep -Fx 'App\Calc\clamp [refines]: stale' status-stale.out
grep -Fx 'App\Calc\clamp [in_range]: stale' status-stale.out
grep -Fx 'App\Calc\add [refines]: proved' status-stale.out
check_result 1 comparison.out
grep -Fx 'App\Calc\clamp [refines]: failed' comparison.out
cp "$app/../../tests/fixtures/verify/src/Calc.php" src/Calc.php

{
    sed -n '1,/theorem clamp.proof.refines/p' lean/Proofs/Calc.lean
    printf '  sorry\n\n'
    sed -n '/theorem clamp.proof.in_range/,$p' lean/Proofs/Calc.lean
} > ClampSorry.lean
cp ClampSorry.lean lean/Proofs/Calc.lean
check_result 1 sorry.out
grep -Fx 'App\Calc\clamp [refines]: sorry' sorry.out
grep -Fx 'App\Calc\clamp [in_range]: proved' sorry.out
cp "$app/../../tests/fixtures/verify/lean/Proofs/Calc.lean" lean/Proofs/Calc.lean

cp negative/Negative.php src/
cp negative/{States,Overflow,Escapes}.lean lean/Proofs/
check_result 1 states.out
grep -Fx 'App\Calc\clamp [refines]: proved' states.out
grep -Fx 'App\Negative\withSorry [refines]: sorry' states.out
grep -Fx 'App\Negative\withAxiom [refines]: axioms' states.out
grep -Fx 'App\Negative\unsafeAdd [refines]: failed' states.out
grep -Fx 'App\Negative\afterOverflow [one]: failed' states.out
grep -Fx 'App\Negative\afterUndefined [filled]: failed' states.out
grep -Fx 'App\Negative\endless [refines]: failed' states.out
grep -Fx 'App\Negative\missing [refines]: missing' states.out
grep -Fx 'App\Negative\mismatch [refines]: mismatch' states.out
while IFS=$'\t' read -r method reason; do
    grep -Fx "App\Negative\\${method} [refines]: unextracted" states.out
    row="$(grep -F ": error: unextracted App\Negative\\${method}: " states.out)"
    grep -Eq '^src/Negative\.php:[1-9][0-9]*:[1-9][0-9]*: ' <<< "$row"
    grep -Fq "$reason" <<< "$row"
done < negative/unextracted.tsv
grep -F ': error: unextracted App\Shadow\value: the namespace App\Shadow defines PHP_INT_MAX' states.out
grep -F ': error: unextracted App\Shadow\smallest: app\shadow\min hides the global function min' states.out
grep -F ': error: unextracted App\Shadow\length: app\shadow\count hides the global function count' states.out
code=0
PATH="$php_only" "$compiler" --lang php status > status-failed.out || code=$?
test "$code" = 1
grep -Fx 'App\Negative\unsafeAdd [refines]: failed' status-failed.out
if grep -E ': (stale|removed)$' status-failed.out; then
    exit 1
fi
check_stale() {
    PATH="$php_only" "$compiler" --lang php status > status-scope.out || true
    diff -u <(printf '%s' "$1") <(grep ': stale$' status-scope.out || true)
}
grep -Fx 'App\Negative\plain [refines]: missing' states.out
sed -i 's/public int \$value,/&\n        public int $other = 0,/' src/Plain.php
check_stale $'App\\Negative\\plain [refines]: stale\n'
cp "$app/../../tests/fixtures/verify/src/Plain.php" src/Plain.php
sed -i 's/^use Conao3/use ArrayObject;\n&/' src/Negative.php
check_stale ''
cp negative/Negative.php src/
printf '<?php\n\nnamespace App;\n\nfunction max(int $a, int $b): int\n{\n    return 0;\n}\n' > lib/late.php
check_stale $'App\\Negative\\maxFloats [refines]: stale\n'
rm lib/late.php
check_stale ''
printf 'All seven proof states, source positions and stale status checked.\n'

composer install --no-dev --no-interaction --no-progress
code=0
PATH="$php_only" "$compiler" --lang php status > status-parser.out 2>&1 || code=$?
test "$code" = 254
grep -F 'composer require --dev nikic/php-parser:^5.9' status-parser.out
