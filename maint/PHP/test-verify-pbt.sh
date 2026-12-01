#!/usr/bin/env bash
set -euo pipefail

cd test-out/verify
app=$PWD
trap 'rm -f "$app/src/Properties.php"' EXIT
cp pbt/Properties.php src/Properties.php
phpunit --cache-directory ../phpunit --bootstrap vendor/autoload.php pbt/PropertiesTest.php

sample=$(realpath ../../samples/verified-clamp)
compiler=$(realpath ../../../../.lake/build/bin/leanfran)
split="$(realpath ..)/split"
rm -rf -- "$split"
mkdir -p "$split/php"
cp -R "$sample/"{composer.json,main.php,src} "$split/php/"
cp -R "$sample/lean" "$split/"
rm -rf "$split/php/src/Calc"
printf '[check]\nrequire = "proved"\n\n[embed.php]\npaths = ["php/src"]\n' > "$split/leanfran.toml"
cd "$split/php"
sed -i 's@"url": "../.."@"url": "../../.."@' composer.json
composer config vendor-dir ../vendor
composer update --no-interaction --no-progress --no-audit
sed -i "s@'/vendor/autoload.php'@'/../vendor/autoload.php'@" main.php
"$compiler" --lang php check
test -f "$split/php/src/Calc/Functions.php"
test -f "$split/leanfran.lock"
test ! -e "$split/php/.leanfran"
"$compiler" --lang php status
grep -Fq '"source": "php/src/Calc.php"' "$split/leanfran.manifest.json"
diff -u "$sample/expected.txt" <(php main.php)

expect_failure() {
    local expected=$1 code=0
    shift
    "$@" > ../failure.log 2>&1 || code=$?
    test "$code" != 0
    cat ../failure.log
    grep -Fq "$expected" ../failure.log
}

cp src/Calc.php ../Calc.php
sed -i 's/ordered (x lo hi : Int) : Bool :=/ordered (x lo hi : Int) : Bool :=  /; s/def ordered/def  ordered/' src/Calc.php
expect_failure "leanfran: the Lean block App\Calc is out of date; run 'leanfran --lang php sync'" php main.php
cp ../Calc.php src/Calc.php
(
    sed -i 's/def ordered/def  ordered/' src/Calc.php
    export LEANFRAN_CLI="$compiler" LEANFRAN_AUTO_SYNC=1
    message='leanfran: the generated PHP of the Lean block App\Calc takes effect when the program starts again'
    expect_failure "$message" php main.php
    diff -u "$sample/expected.txt" <(php main.php)
    sed -i 's/def  ordered/def ordered/' src/Calc.php
    expect_failure "$message" php -r 'require "../vendor/autoload.php"; App\Calc::clampSpec(1, 2, 3); Conao3\Leanfran\Verify::checkClass(App\Calc::class);'
)
mv "$split/leanfran.manifest.json" "$split/saved.json"
expect_failure "leanfran: the Lean block App\Calc is out of date; run 'leanfran --lang php sync'" php main.php
mv src/Calc.php ../Calc.php
expect_failure 'php/src/Calc/Functions.php: removed' "$compiler" --lang php status
mv ../Calc.php src/Calc.php
mv "$split/saved.json" "$split/leanfran.manifest.json"
php -r '$config = json_decode(file_get_contents("composer.json")); $config->extra = (object) ["leanfran" => (object) []]; file_put_contents("composer.json", json_encode($config));'
expect_failure 'leanfran: php/composer.json: move the leanfran settings to leanfran.toml ([embed.php])' "$compiler" --lang php status
