#!/usr/bin/env bash
# Check implementation replacements or the theorems of a project for the specified language.
set -euo pipefail

usage='usage: maint/test-theorems.sh <path to leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp]'
leanfran=$(realpath "${1:?$usage}")
lang=${2:-python}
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

if [[ $# == 1 ]]; then
    cat >Replacements.lean <<'EOF'
def other (n : Nat) := n + 1
@[implemented_by other] def spec (n : Nat) := n
theorem exactSpec : spec 1 = 1 := rfl
def shadow (n : Nat) := n
def shadow._unsafe_rec (n : Nat) := n + 2
@[extern "outside"] def foreignFn (n : Nat) := n
@[extern "python:app#fn"] def hostFn (n : Nat) := n
@[extern "py:app#fn"] def pythonFn (n : Nat) := n
def count : Nat → Nat
  | 0 => 0
  | n + 1 => count n + 1
EOF
    lean -o Replacements.olean Replacements.lean
    expect 1 theorems check --modules Replacements --search-path . --output json
    for name in spec shadow foreignFn; do
        grep -Fq "\"name\":\"$name\",\"status\":\"replaced\"" out || fail "$name was not reported"
    done
    [[ $(grep -o '"status"' out | wc -l) == 3 ]] || fail 'unexpected judgements'
    echo 'test-theorems.sh: implementation replacements passed'
    exit 0
fi

. "$root/maint/block-project.sh"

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
$block [cheat]: axioms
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
