#!/usr/bin/env bash
set -euo pipefail

cli=../../.lake/build/bin/leanfran
dir=test-out/public/stale
mkdir -p "$dir"
printf '<?php\n' > "$dir/UserFile.php"
gen() {
    "$cli" --lang php module generate --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --module-name LeanPhpTest.Public \
        --php-namespace 'App\Lean\Stale' --output-dir "$dir" "$@"
}
gen --roots LeanPhpTest.Public.total > "$dir/first.json"
test -f "$dir/DiscountPercent.php"
php -r '
[$summary] = json_decode(stream_get_contents(STDIN), true, flags: JSON_THROW_ON_ERROR);
$names = array_column($summary["functions"], "name", "lean");
$same = array_keys($summary) === ["data", "externs", "files", "functions", "module", "skipped"]
    && $names["LeanPhpTest.Public.total"] === "l_LeanPhpTest_Public_total"
    && $summary["data"] === [
        "class" => "App\\Lean\\Stale\\Public_",
        "public" => [["lean" => "LeanPhpTest.Public.total", "name" => "total"]],
    ];
exit($same ? 0 : 1);
' < "$dir/first.json"
grep -Fxq '// Files: Discount.php, DiscountNone.php, DiscountPercent.php, DiscountFixed.php, DiscountLimited.php, Public_.php, Internal/LeanLeanPhpTest_Public.php' "$dir/Internal/LeanLeanPhpTest_Public.php"
for file in One:LeanPhpTest.Public:One Two:LeanPhpTest.PublicNames:Two Internal/Three:LeanPhpTest.Public:Three; do
    IFS=: read -r path module class <<< "$file"
    "$cli" --lang php module generate --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --module-name "$module" \
        --class "App\\Lean\\Stale\\$class" --output-file "$dir/$path.php" > /dev/null
    cp "$dir/$path.php" "$dir/$class.saved"
done
gen --roots LeanPhpTest.Public.rangeWidth --output text > "$dir/second.txt"
grep -Eqx "LeanPhpTest\.Public: [0-9]+ functions, [0-9]+ externs, 0 skipped -> $dir" "$dir/second.txt"
test ! -e "$dir/DiscountPercent.php"
test -f "$dir/Range.php"
test -f "$dir/UserFile.php"
cmp "$dir/UserFile.php" <(printf '<?php\n')
for path in One Two Internal/Three; do
    cmp "$dir/$path.php" "$dir/${path##*/}.saved"
    rm "$dir/$path.php" "$dir/${path##*/}.saved"
done

set +e
gen --facade UserFile --roots LeanPhpTest.Public.total > "$dir/collision.json" 2> "$dir/collision.log"
status=$?
set -e
test "$status" -eq 255
grep -F 'refusing to overwrite a non-generated file' "$dir/collision.json"
test ! -s "$dir/collision.log"
test -f "$dir/Range.php"
cmp "$dir/UserFile.php" <(printf '<?php\n')

set +e
"$cli" --lang php module generate --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --module-name LeanPhpTest.PublicNames \
    --php-namespace 'App\Lean\Clashing' --facade Name_2 --output-dir "$dir" \
    > "$dir/name-collision.json" 2> "$dir/name-collision.log"
status=$?
set -e
test "$status" -eq 254
grep -Fi 'PHP name collision: name_2' "$dir/name-collision.json"
test ! -s "$dir/name-collision.log"
test -f "$dir/Range.php"
