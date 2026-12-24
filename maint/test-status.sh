#!/usr/bin/env bash
# Run status on a committed sample of Python, TypeScript, PHP, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig and C++: test-status.sh <leanfran>
set -euo pipefail
compiler=$(realpath "$1")
root=$(cd "$(dirname "$0")/.." && pwd)
fresh() {
    local printed
    "$@"
    printed=$("$@" --output json)
    [[ $printed == '{"blocks":[],"functions":[],"theorems":[]}' ]] || { echo "test-status.sh: $*: $printed" >&2; return 1; }
}
(cd "$root/langs/Python/samples/roman-numerals" && fresh uv run --project ../.. "$compiler" --lang python status)
(cd "$root/langs/TypeScript" && pnpm install --frozen-lockfile && node node_modules/vite-plus/bin/vp pack)
(cd "$root/langs/TypeScript/samples/word-count" && fresh "$compiler" --lang typescript status)
(cd "$root/langs/PHP/samples/embed-range" && COMPOSER_DISABLE_NETWORK=1 composer install --no-interaction &&
    fresh "$compiler" --lang php status)
export LEANFRAN_SWIFT_CLI="$root/langs/Swift/test-out/leanfran-swift"
(cd "$root/langs/Swift/samples/embed-range" && fresh "$compiler" --lang swift status)
(cd "$root/langs/Swift/samples/verified-clamp" &&
    "$compiler" --lang swift status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"Pricing.clamp","label":"refines","status":"proved"}],"theorems":[]}')
export LEANFRAN_RUBY_LIB="$root/langs/Ruby/lib"
(cd "$root/langs/Ruby/samples/embed-range" && fresh "$compiler" --lang ruby status)
(cd "$root/langs/Ruby/samples/verified-clamp" &&
    "$compiler" --lang ruby status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"Pricing.clamp","label":"refines","status":"proved"}],"theorems":[]}')
export LEANFRAN_JAVA_CLASSPATH="$root/langs/Java/test-out/leanfran-java.jar"
(cd "$root/langs/Java/samples/embed-range" && fresh "$compiler" --lang java status)
(cd "$root/langs/Java/samples/verified-clamp" &&
    "$compiler" --lang java status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"app.Calc#clamp","label":"refines","status":"proved"}],"theorems":[]}')
export LEANFRAN_CSHARP_CLI="$root/langs/CSharp/test-out/cli/Leanfran.Cli.dll"
(cd "$root/langs/CSharp/samples/embed-range" && fresh "$compiler" --lang csharp status)
(cd "$root/langs/CSharp/samples/verified-clamp" &&
    "$compiler" --lang csharp status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"Shop.Pricing.Clamp","label":"refines","status":"proved"},{"id":"Shop.Pricing.SumTo","label":"refines","status":"proved"}],"theorems":[]}')
elixir_build=${MIX_BUILD_ROOT:-_build}
[[ $elixir_build == /* ]] || elixir_build="$root/langs/Elixir/$elixir_build"
export LEANFRAN_ELIXIR_EBIN="$elixir_build/dev/lib/leanfran/ebin"
(cd "$root/langs/Elixir/samples/embed-range" && fresh "$compiler" --lang elixir status)
(cd "$root/langs/Elixir/samples/verified-clamp" &&
    "$compiler" --lang elixir status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"Pricing.clamp","label":"refines","status":"proved"},{"id":"Pricing.sum_to","label":"refines","status":"proved"}],"theorems":[]}')
export LEANFRAN_KOTLIN_CLASSPATH="$root/langs/Kotlin/test-out/leanfran-kotlin.jar:$root/langs/Kotlin/test-out/leanfran-java.jar"
(cd "$root/langs/Kotlin/samples/embed-range" && fresh "$compiler" --lang kotlin status)
(cd "$root/langs/Kotlin/samples/verified-clamp" &&
    "$compiler" --lang kotlin status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"shop.clamp","label":"refines","status":"proved"},{"id":"shop.limit","label":"inside","status":"proved"},{"id":"shop.sumTo","label":"refines","status":"proved"}],"theorems":[]}')
export LEANFRAN_DART_CLI="$root/langs/Dart/bin/leanfran.dart"
(cd "$root/langs/Dart/samples/embed-range" && fresh "$compiler" --lang dart status)
(cd "$root/langs/Dart/samples/verified-clamp" &&
    "$compiler" --lang dart status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"lib/pricing.dart:clamp","label":"refines","status":"proved"},{"id":"lib/pricing.dart:limit","label":"inside","status":"proved"},{"id":"lib/pricing.dart:sumTo","label":"refines","status":"proved"}],"theorems":[]}')
export LEANFRAN_ZIG_CLI="$root/langs/Zig/test-out/leanfran-zig"
(cd "$root/langs/Zig/samples/embed-range" && fresh "$compiler" --lang zig status --require proved)
(cd "$root/langs/Zig/samples/verified-clamp" &&
    "$compiler" --lang zig status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"src/main.zig#clamp","label":"refines","status":"proved"}],"theorems":[]}')
(cd "$root/langs/Cpp/samples/verified-clamp" &&
    "$compiler" --lang cpp status --require proved --output json |
        grep -Fx '{"blocks":[],"functions":[{"id":"pricing::clamp","label":"refines","status":"proved"}],"theorems":[]}')
echo "test-status.sh: status of the Python, TypeScript, PHP, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig and C++ samples passed"
