#!/usr/bin/env bash
# Run status on a committed sample of Python, TypeScript, PHP, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig and C++: test-status.sh <leanfran>
# JOBS sets the number of languages at a time (4 by default). The script prepares the packages of Python, TypeScript
# and PHP that the samples use. LEANFRAN_HOSTS_BUILT=1 leaves that to the caller, as when another script reads the
# packages at the same time.
set -euo pipefail
usage='usage: maint/test-status.sh <path to leanfran>'
compiler=$(realpath "${1:?$usage}")
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

export LEANFRAN_SWIFT_CLI="$root/langs/Swift/test-out/leanfran-swift"
export LEANFRAN_RUBY_LIB="$root/langs/Ruby/lib"
export LEANFRAN_JAVA_CLASSPATH="$root/langs/Java/test-out/leanfran-java.jar"
export LEANFRAN_CSHARP_CLI="$root/langs/CSharp/test-out/cli/Leanfran.Cli.dll"
elixir_build=${MIX_BUILD_ROOT:-_build}
[[ $elixir_build == /* ]] || elixir_build="$root/langs/Elixir/$elixir_build"
export LEANFRAN_ELIXIR_EBIN="$elixir_build/dev/lib/leanfran/ebin"
export LEANFRAN_KOTLIN_CLASSPATH="$root/langs/Kotlin/test-out/leanfran-kotlin.jar:$root/langs/Kotlin/test-out/leanfran-java.jar"
export LEANFRAN_DART_CLI="$root/langs/Dart/bin/leanfran.dart"
export LEANFRAN_ZIG_CLI="$root/langs/Zig/test-out/leanfran-zig"

# The checks of a language run in a process of run-parallel.sh, which has a variable `work` of its own.
# begin <language>: stop at the first failure, and keep the temporary files of the language apart.
begin() {
    set -euo pipefail
    TMPDIR=$status_tmp/$1
    export TMPDIR
    mkdir "$TMPDIR"
    prepare=true
    if [[ ${LEANFRAN_HOSTS_BUILT:-} == 1 ]]; then prepare=false; fi
}
# sample <directory in langs/>: the current directory is the sample.
sample() { cd "$root/langs/$1"; }
fresh() {
    local printed
    "$@"
    printed=$("$@" --output json)
    [[ $printed == '{"blocks":[],"functions":[],"theorems":[]}' ]] || { echo "test-status.sh: $*: $printed" >&2; return 1; }
}
# proved <language> <functions>: status --require proved prints exactly these functions.
proved() {
    "$compiler" --lang "$1" status --require proved --output json |
        grep -Fx "{\"blocks\":[],\"functions\":[$2],\"theorems\":[]}"
}

status_python() {
    begin python
    local -a run=(uv run --project ../..)
    if ! $prepare; then run=(uv run --no-sync --project ../..); fi
    sample Python/samples/roman-numerals
    fresh "${run[@]}" "$compiler" --lang python status
}
status_typescript() {
    begin typescript
    if $prepare; then
        sample TypeScript
        pnpm install --frozen-lockfile
        node node_modules/vite-plus/bin/vp pack
    fi
    sample TypeScript/samples/word-count
    fresh "$compiler" --lang typescript status
}
status_php() {
    begin php
    sample PHP/samples/embed-range
    if $prepare; then COMPOSER_DISABLE_NETWORK=1 composer install --no-interaction; fi
    fresh "$compiler" --lang php status
}
status_swift() {
    begin swift
    sample Swift/samples/embed-range
    fresh "$compiler" --lang swift status
    sample Swift/samples/verified-clamp
    proved swift '{"id":"Pricing.clamp","label":"refines","replaces":"clamp","status":"proved"}'
}
status_ruby() {
    begin ruby
    sample Ruby/samples/embed-range
    fresh "$compiler" --lang ruby status
    sample Ruby/samples/verified-clamp
    proved ruby '{"id":"Pricing.clamp","label":"refines","replaces":"facts.clamp","status":"proved"}'
}
status_java() {
    begin java
    sample Java/samples/embed-range
    fresh "$compiler" --lang java status
    sample Java/samples/verified-clamp
    proved java '{"id":"app.Calc#clamp","label":"refines","replaces":"facts.clamp","status":"proved"}'
}
status_csharp() {
    begin csharp
    sample CSharp/samples/embed-range
    fresh "$compiler" --lang csharp status
    sample CSharp/samples/verified-clamp
    proved csharp '{"id":"Shop.Pricing.Clamp","label":"refines","replaces":"clamp","status":"proved"},{"id":"Shop.Pricing.SumTo","label":"refines","replaces":"sumTo","status":"proved"}'
}
status_elixir() {
    begin elixir
    sample Elixir/samples/embed-range
    fresh "$compiler" --lang elixir status
    sample Elixir/samples/verified-clamp
    proved elixir '{"id":"Pricing.clamp","label":"refines","replaces":"facts.clamp","status":"proved"},{"id":"Pricing.sum_to","label":"refines","status":"proved"}'
}
status_kotlin() {
    begin kotlin
    sample Kotlin/samples/embed-range
    fresh "$compiler" --lang kotlin status
    sample Kotlin/samples/verified-clamp
    proved kotlin '{"id":"shop.clamp","label":"refines","replaces":"clamp","status":"proved"},{"id":"shop.limit","label":"inside","status":"proved"},{"id":"shop.sumTo","label":"refines","replaces":"sumTo","status":"proved"}'
}
status_dart() {
    begin dart
    sample Dart/samples/embed-range
    fresh "$compiler" --lang dart status
    sample Dart/samples/verified-clamp
    proved dart '{"id":"lib/pricing.dart:clamp","label":"refines","replaces":"clamp","status":"proved"},{"id":"lib/pricing.dart:limit","label":"inside","status":"proved"},{"id":"lib/pricing.dart:sumTo","label":"refines","replaces":"sumTo","status":"proved"}'
}
status_zig() {
    begin zig
    sample Zig/samples/embed-range
    fresh "$compiler" --lang zig status --require proved
    sample Zig/samples/verified-clamp
    proved zig '{"id":"src/main.zig#clamp","label":"refines","replaces":"clamp","status":"proved"}'
}
status_cpp() {
    begin cpp
    sample Cpp/samples/verified-clamp
    proved cpp '{"id":"pricing::clamp","label":"refines","replaces":"clamp","status":"proved"}'
}

languages=(python typescript php swift ruby java csharp elixir kotlin dart zig cpp)
status_tmp=$work
export compiler root status_tmp
export -f begin sample fresh proved
# shellcheck disable=SC2163
export -f "${languages[@]/#/status_}"
"$root/maint/run-parallel.sh" --jobs "${JOBS:-4}" "${languages[@]/#/status_}"
echo "test-status.sh: status of the Python, TypeScript, PHP, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig and C++ samples passed"
