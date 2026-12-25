#!/usr/bin/env bash
# Run sync, check and status in one project with every language, for all languages at once and for one language at a time
# in two orders, and compare the manifests, the locks and the rows of the three runs.
# JOBS sets the number of runs at a time (3 by default).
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

# Each run has a project of its own in $work/<run>: the functions below run in the processes of run-parallel.sh.
expect() {
    local expected=$1 status=0
    shift
    uv run --no-sync --project "$root/langs/Python" "$leanfran" "$@" || status=$?
    if [[ $status != "$expected" ]]; then
        printf 'test-all-languages.sh: %s: expected exit %s, got %s\n' "$*" "$expected" "$status" >&2
        exit 1
    fi
}

# begin <run>: the new project of the run is the current directory, and $out is the directory of its outputs.
begin() {
    set -euo pipefail
    out="$work/$1"
    mkdir "$out"
    cp -a "$work/source" "$out/project"
    cd "$out/project"
}

# check_together <run>: every command runs once for all languages.
check_together() {
    begin "$1"
    local command
    expect 0 sync
    expect 0 check >"$out/check"
    expect 0 status >"$out/status"
    expect 1 status --require proved >"$out/required"
    for command in check status required; do
        LC_ALL=C sort "$out/$command" | diff -u "$work/rows" -
    done
    expect 0 status --output json >"$out/status.json"
}

# check_order <run> <language>...: every command runs for one language at a time, in the given order.
check_order() {
    begin "$1"
    shift
    local lang
    for lang; do expect 0 --lang "$lang" sync; done
    for lang; do expect 0 --lang "$lang" check; done >"$out/check"
    for lang; do expect 0 --lang "$lang" status; done >"$out/status"
    LC_ALL=C sort "$out/check" | diff -u "$work/rows" -
    LC_ALL=C sort "$out/status" | diff -u "$work/rows" -
    expect 0 status --output json >"$out/status.json"
}

export root leanfran work
export -f expect begin check_together check_order
"$root/maint/run-parallel.sh" --jobs "${JOBS:-3}" \
    'check_together together' \
    "check_order forward ${languages[*]}" \
    "check_order reverse ${reverse[*]}"

files=(leanfran.manifest.json leanfran.lock)
cd "$work/together/project"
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
' "$work/together/status.json" "${files[@]}" "${languages[@]}"
for run in forward reverse; do
    for file in "${files[@]}"; do diff -u "$file" "$work/$run/project/$file"; done
    diff -u "$work/together/status.json" "$work/$run/status.json"
done
printf 'test-all-languages.sh: %s languages passed in one root\n' "${#languages[@]}"
