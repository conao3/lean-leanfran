#!/usr/bin/env bash
# Check when the generated code of a Lean block is out of date, in a new project: test-freshness.sh <leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>
set -euo pipefail

usage='usage: maint/test-freshness.sh <path to leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>'
leanfran=$(realpath "${1:?$usage}")
lang=${2:?$usage}
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
package=$(mktemp -d)
trap 'chmod -R u+w "$work" "$package"; rm -rf "$work" "$package"' EXIT
cd "$work"
run=()
export LEANFRAN_CLI=$leanfran
unset LEANFRAN_AUTO_SYNC

fail() {
    printf 'test-freshness.sh: %s: %s\n' "$lang" "$*" >&2
    cat out err >&2
    exit 1
}

expect() {
    local expected=$1 status=0
    shift
    ${run[@]+"${run[@]}"} "$leanfran" --lang "$lang" "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}

. "$root/maint/block-project.sh"

text='def twice (n : UInt32) : UInt32 := n + n
def unwritten (n : UInt32) : UInt32 := n'

runs() {
    call 0 >out 2>err || fail "the program failed, $1"
    [[ $(head -1 out) == "${2:-6}" ]] || fail "twice 3, $1"
}

# A copy of the package with another generator version, in files where a sed script changes it: other <language> <script> <file>...
other() {
    local dir=$root/langs/$1 script=$2 file
    shift 2
    (cd "$dir" && git ls-files -z -- . ':!samples' ':!tests' ':!testdata' ':!test' | tar --null -T - -cf - | tar -xf - -C "$package")
    for file in "$@"; do
        if [[ ! -e $package/$file ]]; then
            mkdir -p "$(dirname "$package/$file")"
            cp -R "$dir/${file%%/*}" "$package/"
        fi
        sed -i.bak "$script" "$package/$file"
        if cmp -s "$package/$file" "$package/$file.bak"; then fail "$file has no generator version"; fi
        rm "$package/$file.bak"
    done
}
case $lang in
    rust)
        other Rust 's/\(GENERATOR_VERSION: &str = "\)[0-9]*/\1none/' crates/leanfran-build/src/lib.rs
        sed -i.bak '/"tests\//d; /"samples\//d' "$package/Cargo.toml"
        ;;
    python) other Python 's/^\(GENERATOR_VERSION = "\)[0-9]*/\1none/' src/leanfran/embed.py ;;
    typescript)
        other TypeScript 's/\(GENERATOR_VERSION = "\)[0-9]*/\1none/; s/\(generator: "\)[0-9]*/\1none/' \
            "$(cd "$root/langs/TypeScript" && echo dist/embed-*.js)"
        ;;
    clojure) other Clojure '/^(def generator-version/,/^$/ s/^  "[0-9]*")/  "none")/' src/leanfran/core.clj ;;
    php)
        other PHP "s/\\(GENERATOR_VERSION = '\\)[0-9]*/\\1none/" src/Lean.php
        cp -R "$root/langs/PHP/vendor" "$package/"
        ;;
    go) other Go 's/\(GeneratorVersion = \)[0-9]*/\10/' leanfran.go ;;
    swift) other Swift 's/generator = "[0-9]*"/generator = "none"/' Sources/Leanfran/Version.swift ;;
    csharp) other CSharp 's/\(GeneratorVersion = "\)[0-9]*/\1none/' src/Leanfran/LeanfranVersion.cs ;;
    ruby) other Ruby "s/GENERATOR_VERSION = '[0-9]*/GENERATOR_VERSION = 'none/" lib/leanfran/version.rb ;;
    elixir) other Elixir 's/\(def generator_version, do: \)[0-9]*/\10/' lib/leanfran/version.ex ;;
    zig) other Zig 's/generator_version: u32 = [0-9]*/generator_version: u32 = 0/' src/version.zig ;;
    java)
        other Java 's/\(GENERATOR_VERSION = "\)[0-9]*/\1none/' src/main/java/io/github/conao3/leanfran/Lean.java
        mkdir -p "$package/test-out/classes"
        find "$package/src/main/java" -name '*.java' > "$package/test-out/sources"
        javac --release 21 -encoding UTF-8 -Xlint:all -Werror -d "$package/test-out/classes" @"$package/test-out/sources"
        jar --create --file "$package/test-out/leanfran-java.jar" -C "$package/test-out/classes" .
        ;;
    kotlin)
        other Kotlin 's/\(GENERATOR_VERSION: String = "\)[0-9]*/\1none/' src/main/kotlin/io/github/conao3/leanfran/kotlin/Lean.kt
        mkdir -p "$package/test-out"
        cp "$root/langs/Kotlin/test-out/leanfran-java.jar" "$package/test-out/"
        kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -module-name leanfran-kotlin \
            -cp "$package/test-out/leanfran-java.jar" -d "$package/test-out/leanfran-kotlin.jar" "$package/src/main/kotlin"
        ;;
    dart) other Dart "s/\(String generatorVersion = '\)[0-9]*/\1none/" lib/src/version.dart ;;
    c|cpp) ;;
esac

write "$text"
expect 0 sync
runs 'after a sync'
expect 0 status
cp leanfran.manifest.json manifest.json

# The generated code of another version of the compiler is the code of its block: a user of a dependency cannot sync it.
sed -i.bak 's|\("compiler": "\)[^/"]*/[^"]*|\1none/none|' leanfran.manifest.json
rm leanfran.manifest.json.bak
if cmp -s manifest.json leanfran.manifest.json; then fail 'the manifest has no version'; fi
if [[ $lang != c && $lang != cpp ]]; then depend "$package"; fi
runs 'with the generated code of another version'
depend "$root/langs/$(ls "$root/langs" | grep -ix "$lang")"
expect 1 status
[[ $(cat out) == "$block: stale" ]] || fail 'the rows of status with another version'
expect 1 status --output json
tr -d ' \n' <out | grep -Fq "\"status\":\"stale\"" || fail 'status --output json with another version'
if grep -Fq '"changed"' out; then fail 'another version is a change of the block'; fi
expect 0 sync
cmp leanfran.manifest.json manifest.json || fail 'the manifest after a sync'

write "${text/n + n/unknown}"
if call 0 >out 2>err; then fail 'the program runs the code of another block'; fi
cat out err | grep -Fq "leanfran: the Lean block $block is out of date; run 'leanfran --lang $lang sync'" ||
    fail 'the message of an edited block'
expect 1 status --output json
grep -Fq '"changed"' out || fail 'an edited block has not changed'
if LEANFRAN_AUTO_SYNC=1 call 0 >out 2>err; then fail 'an invalid block can be auto-synced'; fi
grep -F "leanfran --lang $lang sync --dir " out err | grep -Fq 'failed (exit ' ||
    fail 'the message of a failed automatic sync'
cmp leanfran.manifest.json manifest.json || fail 'a failed sync changed the manifest'

write "${text/n + n/n * 3}"
LEANFRAN_AUTO_SYNC=1 call 0 >out 2>err || fail 'automatic sync of a valid block'
case $lang in
    typescript|php|go|java|swift|csharp|kotlin|dart) first=6 ;;
    *) first=9 ;;
esac
[[ $(head -1 out) == "$first" ]] || fail 'unexpected result during automatic sync'
case $lang in
    go|java|swift)
        grep -Fq 'takes effect when the program is built again' err ||
            fail 'a compiled program does not say that an automatic sync needs another build'
        ;;
esac
runs 'after an automatic sync' 9
expect 0 status
echo "test-freshness.sh: $lang passed"
