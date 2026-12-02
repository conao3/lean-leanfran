#!/usr/bin/env bash
set -euo pipefail

compiler="$(realpath ../../.lake/build/bin/leanfran)"
fixture="$(realpath tests/fixtures/replaced)"
app="$(realpath -m test-out/replaced)"
config="$(realpath phpstan-types.neon)"
rm -rf -- "$app"
mkdir -p "$app"
cp -R "$fixture/." "$app/"
cd "$app"
composer install --no-interaction --no-progress

fail() {
    printf 'test-replaced.sh: %s\n' "$1" >&2
    exit 1
}

values() {
    sed 's/ <- .*//' "$1"
}

"$compiler" --lang php sync
php main.php > before.txt
diff -u <(values expected.txt) before.txt

"$compiler" --lang php check --require proved
diff -u before.txt <(php main.php)
"$compiler" --lang php status | (! grep -v ': proved$')
phpstan analyse --configuration="$config" --level=max --no-progress --memory-limit=512M --autoload-file=vendor/autoload.php \
    src/Calc.php src/Calc/*.php src/Spec.php src/Spec/*.php src/Lost.php src/functions.php


# A proved function has no replacement if Lean coerces its values to other types, or a constructor can reject them.
php -r '$lock = json_decode(file_get_contents("leanfran.lock"));
    foreach ($lock->languages->php->functions as $name => $function) {
        if (($function->csimp ?? []) === []) {
            echo $function->id ?? $name, "\n";
        }
    }' | diff -u <(printf 'App\\Impl\\%s\n' boxed of_int of_option some_positive) -

trace() {
    for name in Calc Spec Impl Lost functions; do
        awk -f trace.awk "$fixture/src/$name.php" > "src/$name.php"
    done
}

restore() {
    cp "$fixture"/src/*.php src/
}

trace
php main.php > traced.txt
diff -u expected.txt traced.txt
for class in Impl Lost Spec; do
    php -r "require 'vendor/autoload.php'; class_exists('App\\\\$class'); ob_start(); require 'main.php'; file_put_contents('order.txt', ob_get_clean());"
    diff -u expected.txt order.txt
done
restore

check='require "vendor/autoload.php";
    use Conao3\Leanfran\Verify;
    foreach ([[App\Calc::class], [App\Spec::class], [App\Lost::class], [App\Impl::class, "other"], "App\\named"] as $f) {
        try {
            is_array($f) && count($f) === 1 ? Verify::checkClass($f[0]) : Verify::checkModel($f);
        } catch (RuntimeException $e) {
            preg_match_all("/^[^ ].* \\[refines\\]: mismatch(?= \\(seed)/m", $e->getMessage(), $rows);
            if ($rows[0] === []) throw $e;
            echo implode("\n", $rows[0]), "\n";
        }
    }'
diff -u /dev/null <(php -r "$check")

# A function that is wrong after the proof: the tests compare it with the Lean bodies, also through another spec.
sed -i 's/return intdiv(\$n \* (\$n + 1), 2);/return intdiv($n * ($n + 1), 2) + ($n > 100 ? 1 : 0);/' src/Calc.php
sed -i '/function same(/,/}/ s/return \$n;/return $n + 1;/; s/return min(/return 1 + min(/' src/Spec.php
sed -i 's/return \$n;/return -$n;/' src/Impl.php src/functions.php src/Lost.php
expected='App\Calc\sum_to [refines]: mismatch
App\Calc\double_sum [refines]: mismatch
App\Spec\cap_private [refines]: mismatch
App\Spec\same [refines]: mismatch
App\Lost\lost [refines]: mismatch
App\Impl\other [refines]: mismatch
App\named [refines]: mismatch'
diff -u <(printf '%s\n' "$expected") <(php -r "$check")
mismatch() {
    php -r 'require "vendor/autoload.php";
        try {
            [$class, $method] = explode("::", $argv[1]);
            Conao3\Leanfran\Verify::checkModel(new ReflectionMethod($class, $method)->getClosure());
        } catch (Conao3\Leanfran\Verify\PropertyFailure $e) {
            echo strtok($e->getMessage(), "("), "\n";
        }' "$1" | grep -Fq "[refines]: mismatch" || fail "$1 is wrong"
}
mismatch 'App\Calc::double_sum'
mismatch 'App\Spec::same'
test "$(php -r 'require "vendor/autoload.php"; echo App\Calc::twice(200), " ", App\Spec::sameTwice(5);')" = '40202 7' ||
    fail 'the generated PHP calls other functions'
code=0
"$compiler" --lang php status > status.txt || code=$?
test "$code" = 1
diff -u - <(grep -v ': proved$' status.txt) <<'ROWS'
App\Calc: stale
App\Spec: stale
App\Calc\double_sum [refines]: stale
App\Calc\sum_to [refines]: stale
App\Impl\of_int [refines]: stale
App\Impl\of_option [refines]: stale
App\Impl\other [refines]: stale
App\Lost\lost [refines]: stale
App\Spec\cap_private [refines]: stale
App\Spec\same [refines]: stale
App\named [refines]: stale
ROWS
restore
trace
"$compiler" --lang php sync
test "$(php main.php | grep -F -- '<-')" = 'Spec::same [7] = 7 <- same' || fail 'sync keeps the replacements of edited functions'
restore
"$compiler" --lang php sync
trace
diff -u expected.txt <(php main.php)

# Without the functions the generated PHP runs the Lean bodies.
mv src/Lost.php Lost.php
sed -i '/#\[Model/,$ d' src/functions.php
diff -u <(sed 's/ <- App.named.*//; s/ <- lost.*//; s/ <- keep_float.*//' expected.txt) <(php main.php)
mv Lost.php src/Lost.php

# An exception of a function reaches the caller.
sed -i 's/if (\$n <= 0) {/if ($n === 5) { throw new \\DomainException("no five"); }\n&/' src/Calc.php
diff -u <(printf 'no five\n110\n') <(php -r 'require "vendor/autoload.php"; eval("namespace App; final class Trace { public static array \$entered = []; }");
    try { App\Calc::twice(5); } catch (DomainException $e) { echo $e->getMessage(), "\n"; }
    echo App\Calc::twice(10), "\n";')
restore
"$compiler" --lang php sync
"$compiler" --lang php status > /dev/null
printf 'Replaced specifications checked on PHP %s.\n' "$(php -r 'echo PHP_VERSION;')"
