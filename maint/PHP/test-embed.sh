#!/usr/bin/env bash
set -euo pipefail

project_template=tests/fixtures/embed
out=$(realpath -m test-out/embed)
project="$out/project"
compiler=$(realpath ../../.lake/build/bin/leanfran)
php=$(command -v php)
temp_path="$out/php-only"

rm -rf -- "$out"
mkdir -p -- "$project" "$out/saved" "$temp_path"
cp -R -- "$project_template/." "$project/"
ln -s -- "$php" "$temp_path/php"
ln -s -- "$(command -v sha256sum)" "$temp_path/sha256sum"

cd "$project"
export COMPOSER_DISABLE_NETWORK=1
composer install --no-interaction

assert_status() {
    local expected=$1 name=$2 actual=0
    shift 2
    "$@" > "$out/$name.log" 2>&1 || actual=$?
    cat "$out/$name.log"
    printf '%s exit=%s\n' "$name" "$actual"
    test "$actual" -eq "$expected"
}

php_status() {
    PATH="$temp_path" "$compiler" --lang php status "$@"
}

compare_generated() {
    local block blocks=("$@")
    (($#)) || blocks=(Pricing Basket Catalog Receipt)
    for block in "${blocks[@]}"; do
        diff -r "$out/saved/$block" "src/$block"
    done
}

php_wrapper() {
    mkdir -p "$out/wrapper"
    printf '#!%s\nexport %s\nexec %q "$@"\n' "$(command -v bash)" "$1" "$php" > "$out/wrapper/php"
    chmod +x "$out/wrapper/php"
}

test ! -e vendor/bin/leanfran
assert_status 0 sync-first env LEANFRAN_CLI=not-the-compiler "$compiler" --lang php sync --dir "$project"
cp -R src/{Basket,Pricing,Catalog,Receipt} "$out/saved/"
assert_status 0 sync-second env PATH="$(dirname "$compiler"):$PATH" composer lean:sync
compare_generated
package_cli=vendor/conao3/leanfran/bin/leanfran
assert_status 255 package-scan php "$package_cli" scan
grep -Fxq 'leanfran: run leanfran --lang php sync, check or status in the Composer project' "$out/package-scan.log"
assert_status 252 bad-argument "$compiler" --lang php status --unknown
grep -Fq "unknown option '--unknown' for status" "$out/bad-argument.log"
assert_status 255 missing-package "$compiler" --lang php status --dir "$temp_path"
grep -Fq 'run `composer require conao3/leanfran` in' "$out/missing-package.log"
release=$(sed -n "s/^    public const VERSION = '\(.*\)';$/\1/p" vendor/conao3/leanfran/src/Lean.php)
for command in sync check status; do
    assert_status 255 "older-compiler-$command" php "$package_cli" "$command" --dir "$project"
    test "$(cat "$out/older-compiler-$command.log")" = "leanfran: the leanfran compiler that ran this package is older than conao3/leanfran $release; install the compiler of this release with nix profile install 'github:conao3/lean-leanfran/v$release#leanfran'"
done
for case in constant installed earlier; do
    other="$out/other-release-$case"
    mkdir -p "$other/vendor/conao3/leanfran/src" "$other/vendor/conao3/leanfran/bin" "$other/vendor/composer"
    printf '{}\n' > "$other/composer.json"
    printf '<?php exit(2);\n' > "$other/vendor/conao3/leanfran/bin/leanfran"
    printf '<?php\nfinal class Lean\n{\n' > "$other/vendor/conao3/leanfran/src/Lean.php"
    [[ $case != constant ]] || printf "    public const VERSION = '0.0.0';\n" >> "$other/vendor/conao3/leanfran/src/Lean.php"
    printf '}\n' >> "$other/vendor/conao3/leanfran/src/Lean.php"
    [[ $case == earlier ]] || printf '{"packages": [{"name": "conao3/leanfran", "version": "0.0.1"}]}\n' > "$other/vendor/composer/installed.json"
    assert_status 255 "other-release-$case" "$compiler" --lang php sync --dir "$other"
    case $case in
        constant) installed='conao3/leanfran 0.0.0 is installed' ;;
        installed) installed='conao3/leanfran 0.0.1 is installed' ;;
        earlier) installed='conao3/leanfran of an earlier release is installed' ;;
    esac
    test "$(cat "$out/other-release-$case.log")" = "leanfran: $installed, but this compiler is $release; install the package of this compiler's release with \`composer require conao3/leanfran:$release\`"
done
printf 'Repeated sync: PHP and manifests are byte-identical\n'

call_pricing=(php -r 'require "vendor/autoload.php"; echo App\Pricing::width(new App\Pricing\Range(lo: 2, hi: 5)), "\n";')
assert_status 0 pricing "${call_pricing[@]}"
grep -Fxq '3' "$out/pricing.log"

php run.php > "$out/php"
{
    cat .leanfran/php/workspace/LeanPhpEmbed.lean
    printf '\n'
    for name in Pricing Basket Catalog Receipt; do
        php -r 'echo "open LeanPhpEmbed.B", bin2hex("App\\" . $argv[1]), "\n";' "$name"
    done
    cat <<'LEAN'
open LeanPhpModels.App LeanPhpModels.App.Input

def main : IO Unit := do
  let r : Range := ⟨2, 5, by decide⟩
  IO.println (width r)
  IO.println (twiceWidth r)
  IO.println (sameRange r).lo
  IO.println (receiptWidth r)
  let order := receiptOrder {
    percent := 100, percent_le := by decide
    count := 2, count_ge := by decide
    remaining := 0, debt := -7, debt_le := by decide
    delta := -2, delta_le := by decide
    label := "♥", label_min_length := by decide
    colors := [.Blue]
    items := [1, 2], items_min_items := by decide, items_items_ge := by decide
    pair := (-10, .Special), pair_first_ge := by decide, pair_first_le := by decide
    note := none, note_min_length := by decide
    detail := some ⟨true, 2.5, [.Red]⟩
    units := 2, units_ge := by decide
    «class» := 4
  }
  IO.println order.percent
  IO.println order.count
  IO.println order.remaining
  IO.println order.debt
  IO.println order.delta
  IO.println order.label
  IO.println (match order.colors.head? with | some .Blue => "Blue" | _ => "other")
  IO.println (String.intercalate "," (order.items.map toString))
  IO.println order.pair.1
  IO.println (match order.pair.2 with | .Special => "Special" | _ => "other")
  IO.println (order.note.getD "(none)")
  IO.println ((order.detail.map (·.active)).getD false)
  IO.println ((order.detail.map (·.weight)).getD 0.0)
  IO.println (match order.detail.bind (·.colors.head?) with | some .Red => "Red" | _ => "other")
  IO.println order.units
  IO.println order.«class»
LEAN
} > .leanfran/php/workspace/Oracle.lean
cat >> .leanfran/php/workspace/lakefile.toml <<'TOML'

[[lean_exe]]
name = "oracle-embed"
root = "Oracle"
TOML
(
    cd .leanfran/php/workspace
    lake build oracle-embed > "$out/oracle-build" 2>&1 || { cat "$out/oracle-build"; exit 1; }
    .lake/build/bin/oracle-embed
) > "$out/oracle"
diff -u "$out/oracle" "$out/php"
printf 'C oracle and PHP (ranges and imported model round trip)\n'
cat "$out/php"
assert_status 0 model-constraints php validate.php
grep -Fq 'o.percent: percent ≤ 100' "$out/model-constraints.log"

assert_status 0 fresh php_status --dir "$project"
test ! -s "$out/fresh.log"

cp composer.json leanfran.toml "$out/saved/"
printf '\n[embed.php]\npaths = ["optional"]\n' >> leanfran.toml
assert_status 1 explicit-scan-paths php_status
test "$(grep -c ': removed' "$out/explicit-scan-paths.log")" -eq 4
cp "$out/saved/leanfran.toml" leanfran.toml
printf '\n[embed.php]\npaths = ["src"]\n' >> leanfran.toml
assert_status 1 settings-change php_status
test "$(grep -c ': stale' "$out/settings-change.log")" -eq 4
cp "$out/saved/leanfran.toml" leanfran.toml
printf '\n[check]\nrequire = "proved"\n' >> leanfran.toml
assert_status 1 check-change php_status
test "$(grep -c ': stale' "$out/check-change.log")" -eq 4
cp "$out/saved/leanfran.toml" leanfran.toml
printf '\n[embed.php]\npaths = ["composer.json"]\n' >> leanfran.toml
assert_status 254 scan-path-file php_status
grep -Fxq 'leanfran: leanfran.toml: [embed.php] paths must contain directories in the project: composer.json' "$out/scan-path-file.log"
cp "$out/saved/leanfran.toml" leanfran.toml
php -r '$config = json_decode(file_get_contents("composer.json")); $config->extra = (object) ["leanfran" => (object) ["paths" => ["src"]]]; file_put_contents("composer.json", json_encode($config));'
for command in sync check status; do
    assert_status 254 "old-settings-$command" "$compiler" --lang php "$command"
    grep -Fxq 'leanfran: composer.json: move the leanfran settings to leanfran.toml ([embed.php])' "$out/old-settings-$command.log"
done
cp "$out/saved/composer.json" composer.json
assert_status 0 restored-settings php_status
test "$(sed -n 1p src/Pricing/Functions.php)" = '<?php'
grep -Exq '// Code generated by leanfran --lang php \(generator [0-9]+\) from LeanPhpEmbed\.B[0-9a-f]+\. DO NOT EDIT\.' <(sed -n 2p src/Pricing/Functions.php)

sed -i 's/width r ≤ r.hi/width r ≤ r.lo/' src/Pricing.php
assert_status 254 bad-proof "$compiler" --lang php sync
grep -E '^src/Pricing\.php:18:21: error: \(lean block App\\Pricing, Lean 9:16\).*omega could not prove' "$out/bad-proof.log"
compare_generated
assert_status 255 pricing-after-failed-proof "${call_pricing[@]}"
grep -Fq "LeanBlockStale: leanfran: the Lean block App\Pricing is out of date; run 'leanfran --lang php sync' in " "$out/pricing-after-failed-proof.log"
cp "$OLDPWD/$project_template/src/Pricing.php" src/Pricing.php
assert_status 0 pricing-after-restore "${call_pricing[@]}"
diff -u "$out/pricing.log" "$out/pricing-after-restore.log"

sed -i 's/offset (width r + width r)/)/' src/Basket.php
assert_status 254 bad-syntax "$compiler" --lang php sync
grep -E '^src/Basket\.php:10:40: error: \(lean block App\\Basket, Lean 1:35\).*unexpected token' "$out/bad-syntax.log"
compare_generated
cp "$OLDPWD/$project_template/src/Basket.php" src/Basket.php
php run.php > "$out/after-syntax"
diff -u "$out/php" "$out/after-syntax"

call_basket=(php -r 'require "vendor/autoload.php"; echo App\Basket::twiceWidth(new App\Pricing\Range(lo: 2, hi: 5)), "\n";')
assert_status 0 basket "${call_basket[@]}"
sed -i 's/$/\r/' src/Pricing.php
assert_status 0 carriage-returns "${call_pricing[@]}"
cp "$OLDPWD/$project_template/src/Pricing.php" src/Pricing.php
sed -i 's/r.hi - r.lo/r.hi - r.lo + 0/' src/Pricing.php
assert_status 255 edited-block "${call_pricing[@]}"
grep -Fq "the Lean block App\Pricing is out of date; run 'leanfran --lang php sync'" "$out/edited-block.log"
assert_status 255 edited-dependency "${call_basket[@]}"
grep -Fq "the Lean block App\Basket is out of date; run 'leanfran --lang php sync'" "$out/edited-dependency.log"
assert_status 255 auto-sync-without-compiler env PATH="$temp_path" LEANFRAN_CLI= LEANFRAN_AUTO_SYNC=1 "${call_pricing[@]}"
grep -Fq 'leanfran: LEANFRAN_AUTO_SYNC=1 needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)' "$out/auto-sync-without-compiler.log"
assert_status 255 auto-sync-failed env LEANFRAN_CLI=false LEANFRAN_AUTO_SYNC=1 "${call_pricing[@]}"
grep -Fq "leanfran: \`leanfran --lang php sync --dir $project\` failed (exit " "$out/auto-sync-failed.log"
compare_generated
sed -i 's/r.hi - r.lo + 0/r.hi - r.lo - 1/' src/Pricing.php
auto_sync=(env LEANFRAN_CLI="$compiler" LEANFRAN_AUTO_SYNC=1)
assert_status 0 auto-sync "${auto_sync[@]}" "${call_pricing[@]}"
grep -Fxq "leanfran: regenerated the Lean block App\Pricing of $project; the generated PHP takes effect when the program starts again" "$out/auto-sync.log"
grep -Fxq 3 "$out/auto-sync.log"
assert_status 0 auto-synced "${auto_sync[@]}" "${call_pricing[@]}"
test "$(cat "$out/auto-synced.log")" = 2
cp "$OLDPWD/$project_template/src/Pricing.php" src/Pricing.php
mv src/Basket "$out/Basket"
assert_status 255 missing-trait "${call_basket[@]}"
grep -Fq "the Lean block App\Basket is out of date; run 'leanfran --lang php sync'" "$out/missing-trait.log"
assert_status 0 auto-sync-missing "${auto_sync[@]}" "${call_basket[@]}"
grep -Fxq "$(cat "$out/basket.log")" "$out/auto-sync-missing.log"
compare_generated
assert_status 0 after-auto-sync php_status

sed -i 's/twiceWidth/twiceWidtH/' src/Receipt.php
assert_status 1 source-change php_status
grep -Fxq 'App\Receipt: stale' "$out/source-change.log"
test "$(wc -l < "$out/source-change.log")" -eq 1
cp "$OLDPWD/$project_template/src/Receipt.php" src/Receipt.php

sed -i "s/'Support'/'Init', 'Support'/" src/Basket.php
assert_status 1 import-change php_status
grep -Fxq 'App\Basket: stale' "$out/import-change.log"
grep -Fxq 'App\Receipt: stale' "$out/import-change.log"
test "$(wc -l < "$out/import-change.log")" -eq 2
cp "$OLDPWD/$project_template/src/Basket.php" src/Basket.php

sed -i 's/r.hi - r.lo/r.hi + r.lo/' src/Pricing.php
assert_status 1 dependency-change php_status
for block in Basket Pricing Receipt; do
    grep -Fxq "App\\$block: stale" "$out/dependency-change.log"
done
test "$(wc -l < "$out/dependency-change.log")" -eq 3
cp "$OLDPWD/$project_template/src/Pricing.php" src/Pricing.php

sed -i 's/int<0, 100>/int<0, 99>/' src/OrderInput.php
assert_status 1 model-change php_status
grep -Fxq 'App\Catalog: stale' "$out/model-change.log"
grep -Fxq 'App\Receipt: stale' "$out/model-change.log"
test "$(wc -l < "$out/model-change.log")" -eq 2
cp "$OLDPWD/$project_template/src/OrderInput.php" src/OrderInput.php

sed -i 's/list<Shade>/array<string, Shade>/' src/OrderInput.php
assert_status 254 unsupported-model-type "$compiler" --lang php sync
grep -Fq 'App\OrderInput.colors: unsupported PHPDoc type array<string, Shade>' "$out/unsupported-model-type.log"
compare_generated
cp "$OLDPWD/$project_template/src/OrderInput.php" src/OrderInput.php

sed -i '/^{$/a\    private int $secret;' src/Input/DetailFields.php
assert_status 254 unsupported-model-shape php_status
grep -Fq 'App\Input\Detail.secret: expected a promoted public readonly property' "$out/unsupported-model-shape.log"
cp "$OLDPWD/$project_template/src/Input/DetailFields.php" src/Input/DetailFields.php

sed -i 's/OrderInput::class/UnknownModel::class/' src/Catalog.php
assert_status 254 unknown-model php_status
grep -E '^src/Catalog\.php:[0-9]+:[0-9]+: error: unknown Lean model class App\\UnknownModel' "$out/unknown-model.log"
cp "$OLDPWD/$project_template/src/Catalog.php" src/Catalog.php

php_wrapper LEANFRAN_GENERATOR_VERSION=0
assert_status 255 generator-change env PATH="$out/wrapper:$temp_path" "$compiler" --lang php status
grep -Fq 'leanfran: compiler generator version "0", expected' "$out/generator-change.log"
assert_status 255 generator-mismatch env PATH="$out/wrapper:$PATH" "$compiler" --lang php sync
grep -Fq 'leanfran: compiler generator version "0", expected' "$out/generator-mismatch.log"
php_wrapper LEANFRAN_VERSION=0.0.1
assert_status 255 release-mismatch env PATH="$out/wrapper:$temp_path" "$compiler" --lang php status
grep -Fq 'leanfran: compiler release version "0.0.1", expected' "$out/release-mismatch.log"
php_wrapper LEANFRAN_LEAN_VERSION=0.0.0
assert_status 255 lean-mismatch env PATH="$out/wrapper:$temp_path" "$compiler" --lang php status
grep -Fq 'leanfran: compiler Lean version "0.0.0", expected' "$out/lean-mismatch.log"
compare_generated

printf 'leanprover/lean4:v0.0.0\n' > lean-toolchain
assert_status 255 toolchain-change php_status
grep -Fq 'lean-toolchain selects leanprover/lean4:v0.0.0, but leanfran was built with' "$out/toolchain-change.log"
assert_status 255 toolchain-mismatch "$compiler" --lang php sync
grep -Fq 'lean-toolchain selects leanprover/lean4:v0.0.0, but leanfran was built with' "$out/toolchain-mismatch.log"
rm lean-toolchain

rm src/Pricing/Range.php
assert_status 1 missing-file php_status
grep -Fxq 'App\Pricing: missing src/Pricing/Range.php' "$out/missing-file.log"
cp "$out/saved/Pricing/Range.php" src/Pricing/Range.php

mv src/Receipt.php "$out/Receipt.php"
assert_status 1 removed-block php_status
grep -Fxq 'App\Receipt: removed' "$out/removed-block.log"
mv leanfran.manifest.json "$out/manifest.json"
assert_status 1 removed-without-manifest php_status
grep -Fxq 'src/Receipt/Functions.php: removed' "$out/removed-without-manifest.log"
mv "$out/manifest.json" leanfran.manifest.json
printf 'owned by the project\n' > src/Receipt/keep.txt
assert_status 0 unmanaged-output "$compiler" --lang php sync
test -f src/Receipt/keep.txt
test ! -e src/Receipt/Functions.php
rm src/Receipt/keep.txt
rmdir src/Receipt
compare_generated Pricing Basket Catalog
assert_status 0 check "$compiler" --lang php check
test ! -e src/Receipt
assert_status 0 after-cleanup php_status

sed -i 's/Pricing::class/Unknown::class/' src/Basket.php
assert_status 254 unknown-use php_status
grep -Fq 'Lean block App\Basket uses unknown block App\Unknown' "$out/unknown-use.log"

cp "$OLDPWD/$project_template/src/Basket.php" src/Basket.php
mv "$out/Receipt.php" src/Receipt.php
cp -R "$out/saved/Receipt" src/
compare_generated
