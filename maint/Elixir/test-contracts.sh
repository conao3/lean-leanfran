#!/usr/bin/env bash
# The states of the contracts of functions, from a missing proof to a changed private function.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
lang=elixir
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
cd "$work"
source "$root/maint/block-project.sh"
mkdir -p lean/Proofs

fail() {
    printf 'test-contracts.sh: %s\n' "$*" >&2
    cat out err >&2
    exit 1
}

expect() {
    local expected=$1 status=0
    shift
    "$root/.lake/build/bin/leanfran" --lang elixir "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}

rows() {
    diff - <(LC_ALL=C sort out) >&2 || fail "$1"
}

# calc <helper> [line]: the module, with a line after the uses. The compiler does not run it.
calc() {
    cat >lib/calc.ex <<EX
defmodule App.Calc do
  use Leanfran
  use Leanfran.Verify
  ${2:-}

  raise "the check must not run this file"

  lean :facts, ~S"""
  def same (x : Int) : Int := x
  def allowed (x : Int) : Bool := x > 0
  def correct (x r : Int) : Bool := x == r
  """

  model :guarded, params: [x: :int], returns: :int, refines: "same", requires: "allowed", ensures: [result: "correct"]
  def guarded(x), do: helper(x)

  model :post, params: [x: :int], returns: :int, ensures: [result: "correct"]
  def post(x), do: x

  defp helper(x), do: identity(x)
  defp identity(x), do: $1
end
EX
}

calc x
sed -i.bak '/raise "the check/d' lib/calc.ex
expect 1 check --require proved
rows 'the functions without proofs' <<'ROWS'
App.Calc.guarded [refines]: missing
App.Calc.guarded [result]: missing
App.Calc.post [result]: missing
ROWS
cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanElixirModels

namespace LeanElixirModel.App.Calc
theorem guarded.proof.refines : guarded.obligation.refines := by intro x _; rfl
theorem guarded.proof.result : guarded.obligation.result := by
  intro x _
  simp [guarded, helper, identity, correct]
theorem post.proof.result : post.obligation.result := by
  intro x
  simp [post, correct]
end LeanElixirModel.App.Calc
LEAN
expect 1 status
grep -Fxq 'App.Calc.post [result]: stale' out || fail 'the proofs that nothing checked'
expect 0 check --require proved
rows 'the proved functions' <<'ROWS'
App.Calc.guarded [refines]: proved
App.Calc.guarded [result]: proved
App.Calc.post [result]: proved
ROWS
if grep -q 'RT.Bridge' lib/_lean/facts.ex; then fail 'a function with requires replaces its spec'; fi
if grep -q '"csimp"' leanfran.lock; then fail 'the lock replaces the spec of a function with requires'; fi

# Only the private function of one of the functions changes.
sed -i.bak 's/identity(x), do: x$/identity(x), do: x + 1/' lib/calc.ex
expect 1 status --require proved
rows 'a changed private function' <<'ROWS'
App.Calc.guarded [refines]: stale
App.Calc.guarded [result]: stale
App.Calc.post [result]: proved
ROWS
expect 1 check --require proved
grep -Fxq 'App.Calc.guarded [refines]: failed' out || fail 'the proof of a wrong function'
grep -Fxq 'App.Calc.post [result]: proved' out || fail 'the proof of the other function'
sed -i.bak 's/identity(x), do: x + 1$/identity(x), do: x/' lib/calc.ex
expect 0 check --require proved

# A module could change the operators, so only known statements are allowed next to a model.
for line in 'use GenServer' 'import Kernel, except: [+: 2]' 'import App.Operators'; do
    calc x "$line"
    sed -i.bak '/raise "the check/d' lib/calc.ex
    expect 1 check
    [[ $(grep -c ': unextracted$' out) -ge 2 ]] || fail "the states with $line"
    grep -Eq "^lib/calc.ex:[0-9]+:[0-9]+: error: unextracted App.Calc.post: .*${line%% *}" err || fail "the reason for $line"
done
calc x
expect 1 check
grep -Eq 'error: unextracted App.Calc.post: .*raise' err || fail 'a statement that runs code'
echo 'test-contracts.sh: elixir passed'
