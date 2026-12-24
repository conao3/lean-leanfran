#!/usr/bin/env bash
set -euo pipefail

usage='usage: maint/test-all-languages.sh <path to leanfran> (in the integration or default Nix shell, with the language packages built)'
leanfran=$(realpath "${1:?$usage}")
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT

languages=(rust python typescript clojure php go c java ruby swift csharp elixir kotlin dart zig cpp)
reverse=(cpp zig dart kotlin elixir csharp swift ruby java c go php clojure typescript python rust)
export LEANFRAN_CLI=$leanfran
export LEANFRAN_RUBY_LIB="$root/langs/Ruby/lib"
export LEANFRAN_SWIFT_CLI="$root/langs/Swift/test-out/leanfran-swift"
export LEANFRAN_ZIG_CLI="$root/langs/Zig/test-out/leanfran-zig"
export LEANFRAN_CSHARP_CLI="$root/langs/CSharp/test-out/cli/Leanfran.Cli.dll"
export LEANFRAN_JAVA_CLASSPATH="$root/langs/Java/test-out/leanfran-java.jar"
export LEANFRAN_KOTLIN_CLASSPATH="$root/langs/Kotlin/test-out/leanfran-kotlin.jar:$root/langs/Kotlin/test-out/leanfran-java.jar"
export LEANFRAN_DART_CLI="$root/langs/Dart/bin/leanfran.dart"
elixir_build=${MIX_BUILD_ROOT:-_build}
[[ $elixir_build == /* ]] || elixir_build="$root/langs/Elixir/$elixir_build"
export LEANFRAN_ELIXIR_EBIN="$elixir_build/dev/lib/leanfran/ebin"
export PATH="$root/langs/Rust/target/debug:$PATH"
export PYTHONPATH="$root/langs/Python/src:src"
unset LEANFRAN_AUTO_SYNC

text='def twice (n : UInt32) : UInt32 := n + n
theorem twice_two : twice 2 = 4 := by decide
theorem unfinished : twice 3 = 6 := sorry
axiom cheat : 1 = 2
theorem assumed : twice 1 = 3 := absurd cheat (by decide)'

mkdir "$work/source"
cd "$work/source"
for lang in "${languages[@]}"; do
    (
        if [[ $lang == go ]]; then
            mkdir go-project
            cd go-project
        fi
        . "$root/maint/block-project.sh"
        write "$text"
        printf '%s [assumed]: axioms\n%s [cheat]: axioms\n%s [unfinished]: sorry\n' "$block" "$block" "$block"
        if [[ $lang == go ]]; then printf 'paths = ["go-project"]\n' >>leanfran.toml; fi
        mv leanfran.toml "$work/$lang.toml"
    ) >>"$work/rows"
done
for lang in "${languages[@]}"; do
    cat "$work/$lang.toml"
    printf '\n'
done >leanfran.toml
LC_ALL=C sort -o "$work/rows" "$work/rows"

expect() {
    local expected=$1 status=0
    shift
    uv run --no-sync --project "$root/langs/Python" "$leanfran" "$@" || status=$?
    if [[ $status != "$expected" ]]; then
        printf 'test-all-languages.sh: %s: expected exit %s, got %s\n' "$*" "$expected" "$status" >&2
        exit 1
    fi
}

cp -a "$work/source" "$work/project"
cd "$work/project"
expect 0 sync
expect 0 check >"$work/check"
expect 0 status >"$work/status"
expect 1 status --require proved >"$work/required"
for command in check status required; do
    LC_ALL=C sort "$work/$command" | diff -u "$work/rows" -
done
expect 0 status --output json >"$work/status.json"

files=(leanfran.manifest.json leanfran.lock)
node --input-type=module -e '
    import assert from "node:assert/strict";
    import { readFileSync } from "node:fs";
    const [statusPath, manifestPath, lockPath, ...languages] = process.argv.slice(1);
    const read = (path) => JSON.parse(readFileSync(path, "utf8"));
    const status = read(statusPath);
    const manifest = read(manifestPath).languages;
    const lock = read(lockPath).languages;
    for (const data of [status, manifest, lock]) {
        assert.deepEqual(Object.keys(data).sort(), languages.toSorted());
    }
    for (const lang of languages) {
        assert.equal(manifest[lang].blocks.length, 1, lang);
        assert.deepEqual(status[lang].blocks, [], lang);
        assert.deepEqual(status[lang].functions, [], lang);
        assert.equal(lock[lang].theorems.length, 3, lang);
    }
' "$work/status.json" "${files[@]}" "${languages[@]}"
cp "${files[@]}" "$work/"

check_order() {
    cd "$work"
    chmod -R u+w project
    rm -rf project
    cp -a source project
    cd project
    local lang file
    for lang; do expect 0 --lang "$lang" sync; done
    for lang; do expect 0 --lang "$lang" check; done >"$work/check-ordered"
    for lang; do expect 0 --lang "$lang" status; done >"$work/status-ordered"
    LC_ALL=C sort "$work/check-ordered" | diff -u "$work/rows" -
    LC_ALL=C sort "$work/status-ordered" | diff -u "$work/rows" -
    for file in "${files[@]}"; do diff -u "$work/$file" "$file"; done
    expect 0 status --output json | diff -u "$work/status.json" -
}

check_order "${languages[@]}"
check_order "${reverse[@]}"
printf 'test-all-languages.sh: %s languages passed in one root\n' "${#languages[@]}"
