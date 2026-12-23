#!/usr/bin/env bash
# Use the files of the Hex package in a new project, without LEANFRAN_ELIXIR_EBIN.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
compiler=$root/.lake/build/bin/leanfran
version=$("$compiler" --version | awk '{print $2}')
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
"$root/maint/Elixir/build-package.sh" "$work/package" >"$work/log" 2>&1 || { cat "$work/log" >&2; exit 1; }
cp -R "$work/package" "$work/old"
sed -i.bak 's/^\(  @version "\)[^"]*/\10.0.1/' "$work/old/mix.exs"
sed -i.bak 's/^\(  def version, do: "\)[^"]*/\10.0.1/' "$work/old/lib/leanfran/version.ex"

unset LEANFRAN_ELIXIR_EBIN LEANFRAN_AUTO_SYNC MIX_ENV MIX_BUILD_PATH MIX_BUILD_ROOT
export LEANFRAN_CLI=$compiler
mkdir -p "$work/app/lib"
cd "$work/app"
printf '[embed.elixir]\n' >leanfran.toml
install() {
    cat >mix.exs <<EX
defmodule App.MixProject do
  use Mix.Project
  def project, do: [app: :app, version: "0.1.0", deps: [{:leanfran, path: "$1"}]]
end
EX
    rm -rf _build
    mix deps.compile leanfran >"$work/log" 2>&1 || { cat "$work/log" >&2; exit 1; }
}
write() {
    cat >lib/range.ex <<EX
defmodule App.Range do
  use Leanfran

  lean :check, ~S"""
  def inside (n : Nat) : Bool := n <= $1
  theorem lower : inside 0 = true := by decide
  """

  def inside(n), do: Check.inside(n)
end
EX
}
fail() {
    echo "test-publish.sh: $*" >&2
    cat "$work/out" "$work/err" >&2
    exit 1
}
# expect <status> <text of the outputs> <command>...
expect() {
    local expected=$1 text=$2 status=0
    shift 2
    "$@" >"$work/out" 2>"$work/err" || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
    [[ -z $text ]] || cat "$work/out" "$work/err" | grep -Fq -- "$text" || fail "$*: expected '$text'"
}
leanfran() { "$compiler" --lang elixir "$@"; }

# The sample verified-clamp without its generated files, in a project that depends on the package.
verified() {
    local sample=$root/langs/Elixir/samples/verified-clamp
    mkdir "$work/verified"
    cp -R "$sample"/{lib,test,lean,leanfran.toml,mix.exs} "$work/verified/"
    cd "$work/verified"
    rm -rf lib/_lean
    sed -i.bak "s|path: \"../..\"|path: \"$work/package\"|" mix.exs
    grep -Fq "$work/package" mix.exs
    MIX_ENV=test mix deps.compile leanfran
    leanfran sync
    if grep -q 'RT.Bridge' lib/_lean/facts.ex; then
        echo 'an unproved replacement' >&2
        return 1
    fi
    leanfran check --require proved
    grep -q 'RT.Bridge.call' lib/_lean/facts.ex
    leanfran status --require proved --output json
    # The test calls Leanfran.Testing.check_models/1.
    mix test --warnings-as-errors
    diff -r "$sample/lib" lib
    diff "$sample/leanfran.lock" leanfran.lock
    diff "$sample/leanfran.manifest.json" leanfran.manifest.json
}
(set -e; verified) >"$work/verified.log" 2>&1 &
verified=$!

write 20
expect 255 "run 'mix deps.get' and 'mix deps.compile leanfran'" leanfran sync
install "$work/package"
expect 0 '1 blocks checked and generated' leanfran sync
expect 0 '' leanfran check --require proved
expect 0 '' leanfran status --require proved
expect 0 '{true, false}' mix run -e 'IO.inspect({App.Range.inside(20), App.Range.inside(21)})'
expect 0 'same' mix run -e '
[%{id: id, module: module, hash: hash}] = App.Range.__leanfran_blocks__()
{^id, ^hash} = module.__leanfran_block__()
IO.puts("same")'

# The compiled package can be in each of the directories that mix and the settings name.
mv _build "$work/build"
expect 255 'no compiled package leanfran' leanfran status
expect 0 '' env LEANFRAN_ELIXIR_EBIN="$work/build/dev/lib/leanfran/ebin" "$compiler" --lang elixir status
expect 0 '' env MIX_BUILD_PATH="$work/build/dev" "$compiler" --lang elixir status
expect 0 '' env MIX_BUILD_ROOT=../build "$compiler" --lang elixir status
mv "$work/build/dev" "$work/build/other"
expect 0 '' env MIX_BUILD_ROOT=../build MIX_ENV=other "$compiler" --lang elixir status
printf '[embed.elixir]\nebin = "../build/other/lib/leanfran/ebin"\n' >leanfran.toml
expect 1 'lib.check: stale' leanfran status
printf '[embed.elixir]\n' >leanfran.toml
mkdir "$work/_build"
mv "$work/build/other" "$work/_build/prod"
expect 0 '' env LC_ALL=C "$compiler" --lang elixir status
[[ ! -s $work/err ]] || fail 'a message about the locale'
mv "$work/_build" "$work/build/kept"

# The formatter of the project takes the settings of the package.
printf '[inputs: ["lib/*.ex"], import_deps: [:leanfran]]\n' >.formatter.exs
expect 0 '' mix format --check-formatted

# The compilation rejects an edited block. Mix compares the times of files in seconds.
sleep 1.1
write 25
expect 1 "leanfran: the Lean block lib.check is out of date; run 'leanfran --lang elixir sync'" mix compile
grep -Fq '(CompileError)' "$work/err" || fail 'the error of an edited block'
write 20

install "$work/old"
for command in sync check status; do
    expect 255 "leanfran 0.0.1 is installed, but this compiler is $version" leanfran $command
done
grep -Fq "{:leanfran, \"$version\"}" "$work/err" || fail 'the dependency of this release'
# The search goes on after a package of another release.
expect 0 '' env LEANFRAN_ELIXIR_EBIN="$PWD/_build/dev/lib/leanfran/ebin" MIX_BUILD_PATH="$work/build/kept/prod" "$compiler" --lang elixir status
wait "$verified" || {
    echo 'test-publish.sh: the package with the sample verified-clamp' >&2
    cat "$work/verified.log" >&2
    exit 1
}
echo 'test-publish.sh: passed'
