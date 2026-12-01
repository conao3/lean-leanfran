#!/usr/bin/env bash
# Check a Lean block with unproved theorems in a new project: test-theorems.sh <leanfran> <rust|python|typescript|clojure|php|go|c>
set -euo pipefail

usage='usage: maint/test-theorems.sh <path to leanfran> <rust|python|typescript|clojure|php|go|c>'
leanfran=$(realpath "${1:?$usage}")
lang=${2:?$usage}
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
cd "$work"
run=()

fail() {
    printf 'test-theorems.sh: %s: %s\n' "$lang" "$*" >&2
    cat out err >&2
    exit 1
}

expect() {
    local expected=$1 status=0
    shift
    ${run[@]+"${run[@]}"} "$leanfran" --lang "$lang" "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}

rows() {
    [[ $(cat out) == "$1" ]] || fail "$2 printed other rows than: $1"
}

printf '[embed.%s]\n' "$lang" >leanfran.toml
case $lang in
    rust)
        (cd "$root/langs/Rust" && cargo build -q -p cargo-leanfran)
        export PATH="$root/langs/Rust/target/debug:$PATH"
        printf '[package]\nname = "app"\nversion = "0.1.0"\nedition = "2021"\n\n[dependencies]\nleanfran = { path = "%s/langs/Rust/crates/leanfran", default-features = false }\n\n[build-dependencies]\nleanfran-build = { path = "%s/langs/Rust/crates/leanfran-build" }\n' \
            "$root" "$root" >Cargo.toml
        printf 'fn main() {\n    leanfran_build::Builder::new().compile().unwrap();\n}\n' >build.rs
        mkdir src
        printf 'mod facts;\n\nfn main() {\n    println!("{}", facts::facts::twice(3));\n    let n = std::env::args().nth(1).unwrap().parse().unwrap();\n    facts::facts::unwritten(n);\n}\n' >src/main.rs
        file=src/facts.rs block=app::facts::facts
        before=$'leanfran::lean! {\n    pub mod facts;\n    r#"' after=$'\n"#\n}'
        ;;
    python)
        printf '[project]\nname = "app"\nversion = "0"\n' >pyproject.toml
        mkdir -p src/app
        touch src/app/__init__.py
        printf 'paths = ["src/app"]\n' >>leanfran.toml
        file=src/app/facts.py block=app.facts:facts
        before=$'from leanfran import lean\n\nfacts = lean(\n    "facts",\n    """' after=$'\n""",\n)'
        run=(uv run --no-sync --project "$root/langs/Python")
        ;;
    typescript)
        printf '{"name": "app", "type": "module", "dependencies": {"leanfran": "*"}}\n' >package.json
        mkdir -p src node_modules
        ln -s "$root/langs/TypeScript" node_modules/leanfran
        file=src/facts.ts block=src/facts.ts:facts
        before=$'import { lean, type LeanBlock } from "leanfran"\n\nexport const block: LeanBlock = lean(\n  "facts",\n  String.raw`' after=$'\n`,\n)'
        ;;
    clojure)
        printf '{:paths ["src"] :deps {io.github.conao3/leanfran {:local/root "%s"}}}\n' "$root/langs/Clojure" >deps.edn
        mkdir -p src/app
        file=src/app/facts.clj block=app.facts/facts
        before=$'(ns app.facts\n  (:require [leanfran.core :as lean]))\n\n(lean/deflean facts\n  "' after=$'")'
        ;;
    php)
        printf '{"name": "app/app", "autoload": {"psr-4": {"App\\\\": "src/"}}}\n' >composer.json
        mkdir -p src vendor/conao3
        ln -s "$root/langs/PHP" vendor/conao3/leanfran
        ln -s "$root/langs/PHP/vendor/autoload.php" vendor/autoload.php
        file=src/Facts.php block='App\Facts'
        before=$'<?php\n\ndeclare(strict_types=1);\n\nnamespace App;\n\nuse Conao3\\Leanfran\\Lean;\n\n#[Lean(<<<\'LEAN\'' after=$'\nLEAN)]\nfinal class Facts\n{\n    use Facts\\Functions;\n}'
        ;;
    go)
        printf 'module example.com/facts\n\ngo 1.26\n\nrequire github.com/conao3/leanfran-go v0.15.0\n\nreplace github.com/conao3/leanfran-go => %s\n\ntool github.com/conao3/leanfran-go/cmd/leanfran-go\n' \
            "$root/langs/Go" >go.mod
        file=facts.go block=example.com/facts
        before=$'package facts\n\nimport "github.com/conao3/leanfran-go"\n\nvar _ = leanfran.Lean(`' after=$'\n`)'
        ;;
    c)
        mkdir src
        printf 'sources = ["src/**/*.c"]\n' >>leanfran.toml
        file=src/facts.c block=facts
        before='/* leanfran:lean facts' after=$'\n*/'
        ;;
    *)
        echo "$usage" >&2
        exit 252
        ;;
esac

write() {
    { printf '%s\n' "$before"; printf '%s' "$1"; printf '%s\n' "$after"; } >"$file"
}

proved='def twice (n : UInt32) : UInt32 := n + n
theorem twice_two : twice 2 = 4 := by decide'
unproved="$proved"'
theorem unfinished : twice 3 = 6 := sorry
axiom cheat : 1 = 2
theorem assumed : twice 1 = 3 := absurd cheat (by decide)
def first (xs : Array UInt32) : UInt32 := xs[0]'"'"'sorry
private theorem rests : twice 3 = 6 := unfinished
def unwritten (n : UInt32) : UInt32 := if n = 0 then 1 else sorry
example : twice 4 = 8 := sorry'
expected="$block [assumed]: axioms
$block [first]: sorry
$block [rests]: sorry
$block [unfinished]: sorry
$block [unwritten]: sorry"

others() { sed -n '/^    "[a-z]*": {$/,/^    }/p' "$1" | awk -v own="    \"$lang\": {" '/^    "/ { keep = $0 != own } keep' | sed 's/^    },$/    }/'; }
cp "$root/langs/Go/samples/verified-clamp/leanfran.lock" leanfran.lock
if [[ $lang == go ]]; then cp "$root/langs/PHP/samples/verified-clamp/leanfran.lock" leanfran.lock; fi
others leanfran.lock >others
[[ -s others ]] || fail 'the lock has no other language'

write "$proved"
expect 0 sync
expect 0 status
expect 1 status --require proved
rows "$block [theorems]: stale" 'status --require proved before a check'
expect 0 check --require proved
rows '' 'check --require proved of proved theorems'
grep -Fq '"theorems": []' leanfran.lock || fail 'the lock of proved theorems'
expect 0 status --require proved

write "$unproved"
expect 0 sync
for text in 'theorem unfinished' 'def first' 'def unwritten' 'example'; do
    line=$(grep -n "$text" "$file" | cut -d: -f1)
    grep -F "warning: (lean block $block, Lean " err | grep -Eq "^$file:$line:[0-9]+: .*\) declaration uses .sorry.$" ||
        fail "sync did not print the warning of line $line"
done
[[ $(grep -c 'declaration uses .sorry.$' err) == 4 ]] || fail 'sync printed other warnings'
expect 1 status --require proved
rows "$block [theorems]: stale" 'status --require proved after a sync'
for command in check status; do
    expect 0 "$command"
    rows "$expected" "$command"
    expect 1 "$command" --require proved
    rows "$expected" "$command --require proved"
done
source_line=$(grep -n 'theorem unfinished' "$file" | cut -d: -f1)
tr -d ' \n' <leanfran.lock | grep -Fq "\"name\":\"unfinished\",\"status\":\"sorry\",\"axioms\":[\"sorryAx\"],\"file\":\"$file\",\"line\":$source_line}" ||
    fail 'the lock has no row of the theorem unfinished'
call() {
    case $lang in
        rust) CARGO_TARGET_DIR="$root/langs/Rust/test-out/fixtures/target" cargo run -q -- "$1" ;;
        python) PYTHONPATH=src "${run[@]}" python -c "from app.facts import facts; print(facts.twice(3)); facts.unwritten($1)" ;;
        typescript) node --input-type=module -e "import * as facts from './src/_lean/facts.ts'; console.log(facts.twice(3)); facts.unwritten($1)" ;;
        clojure) clojure -M -e "(require 'app.facts) (println (app.facts/twice 3)) (app.facts/unwritten $1)" ;;
        php)
            php -r "require 'vendor/autoload.php'; foreach (glob('src/Facts/{,Internal/}*.php', GLOB_BRACE) as \$f) require \$f;
                require 'src/Facts.php'; echo App\\Facts::twice(3), PHP_EOL; App\\Facts::unwritten($1);"
            ;;
        go)
            mkdir -p cmd
            printf 'package main\n\nimport (\n\t"fmt"\n\n\t"example.com/facts"\n)\n\nfunc main() {\n\tfmt.Println(facts.Twice(3))\n\tfacts.Unwritten(%s)\n}\n' "$1" >cmd/main.go
            go run ./cmd
            ;;
        c)
            printf '#include "facts.h"\n#include <stdio.h>\n\nint main(void) {\n    uint32_t r;\n    lf_error e = {0};\n    if (leanfran_init(&e) != LF_OK || facts_twice(3, &r, &e) != LF_OK) return 2;\n    printf("%%u\\n", r);\n    fflush(stdout);\n    return facts_unwritten(%s, &r, &e) != LF_OK;\n}\n' "$1" >main.c
            out=$(find . -name leanfran.pc -exec dirname {} \; | head -1)
            eval 'cc -std=c11 main.c -o main '"$(PKG_CONFIG_PATH=$out pkg-config --cflags --libs leanfran)"
            ./main
            ;;
    esac
}
call 0 >out 2>err || fail 'the generated code failed'
[[ $(head -1 out) == 6 ]] || fail 'twice 3'
if call 1 >out 2>err; then fail 'a sorry that runs did not stop the program'; fi
[[ $(head -1 out) == 6 ]] || fail 'the program stopped before the sorry'
grep -Fq "executed 'sorry'" err || fail 'the program did not report the sorry'
printf '\n[check]\nrequire = "proved"\n' >>leanfran.toml
expect 1 check
rows "$expected" 'check with [check] require'
expect 1 status
others leanfran.lock | cmp - others || fail 'the section of another language changed'
echo "test-theorems.sh: $lang passed"
