#!/usr/bin/env bash
# Check that `scan` runs no code of the project, its output and its errors, and that the build rejects stale blocks.
set -euo pipefail
source "$(dirname "$0")/env.sh"
package=$PWD
export EBIN=$(cd "$ebin" && pwd)
version() { elixir -pa "$EBIN" -e "IO.puts(Leanfran.Version.$1())"; }
LEANFRAN_VERSION=$(version version)
LEANFRAN_GENERATOR_VERSION=$(version generator_version)
LEANFRAN_LEAN_VERSION=$(version lean_version)
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
unset LEANFRAN_AUTO_SYNC LEANFRAN_CLI LEANFRAN_SYNC_MODELS
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
cd "$work"

fail() {
    echo "test-scan.sh: $*" >&2
    cat out err >&2
    exit 1
}
# expect <status> <text of the outputs> <command>...
expect() {
    local expected=$1 text=$2 status=0
    shift 2
    "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
    [[ -z $text ]] || cat out err | grep -Fq -- "$text" || fail "$*: expected '$text'"
}
# scan <directory>: the command runs in the root of the project, as the compiler runs it.
scan() {
    (cd "$1" && printf '{"format":1,"root":"%s","config":{},"require":[{"name":"unused"}]}' "$PWD" |
        elixir -pa "$EBIN" -e ':code.del_path(~c"."); Leanfran.CLI.main(System.argv())' -- scan)
}

# Each of these files stops the VM or writes a file when something evaluates it.
mkdir -p hostile/lib/sub hostile/config
cat >hostile/mix.exs <<'EX'
File.write!("ran", "mix.exs")
System.halt(1)
EX
cp hostile/mix.exs hostile/config/config.exs
cp hostile/mix.exs hostile/.iex.exs
cat >hostile/lib/evil.ex <<'EX'
File.write!("ran", "evil.ex")

defmodule Evil do
  use Leanfran
  @on_load :start
  @value File.write!("ran", "attribute")
  defmacro __using__(_), do: File.write!("ran", "macro")
  def start, do: System.halt(1)
  lean :facts, ~S"""
    -- 猫
    def twice (n : UInt32) : UInt32 := n + n
    """
  System.halt(1)
end

defmodule User do
  use Evil
  Leanfran.lean(:one_line, ~S"import LeanElixirEmbed.lib.facts", as: Line)
end
EX
cat >hostile/lib/sub/models.ex <<'EX'
defmodule Sub do
  use Leanfran
  lean :proofs, ~S"""
  import LeanElixirModels
  import LeanElixirEmbed.lib.one_line
  """
end
EX
# The modules of the current directory are not those of the package.
cat >module.ex <<'EX'
defmodule Leanfran.CLI.Models do
  def scan_module(_, _, _, _), do: File.write!("ran", "models")
end
defmodule Leanfran.CLI.Translate do
  def run(_), do: File.write!("ran", "translate")
end
EX
elixirc -o hostile module.ex
mkdir hostile/lib/_lean
echo 'System.halt(1)' >hostile/lib/_lean/old.ex
(cd hostile && find . -type f -print0 | sort -z | xargs -0 sha256sum) >before
expect 0 '' scan hostile
[[ ! -s err ]] || fail 'scan printed a message'
(cd hostile && find . -type f -print0 | sort -z | xargs -0 sha256sum) >after
cmp before after || fail 'scan changed the project'

python3 - out <<'PY'
import hashlib, json, sys

def block(name, module, target, output, line, column, text, map, uses, **more):
    return {"name": name, "module": f"LeanElixirEmbed.{name}", "path": f"LeanElixirEmbed/{name.replace('.', '/')}.lean",
            "prelude": "", "text": text, "postlude": "", "map": map,
            "origin": {"file": module, "line": line, "column": column}, "uses": uses, "needs_models": False,
            "hash": hashlib.sha256(text.encode()).hexdigest(),
            "job": {"path": target, "block_hash": hashlib.sha256(text.encode()).hexdigest()},
            "output": {"file": output}} | more

blocks = [
    block("lib.facts", "lib/evil.ex", "Evil.Lean.Facts", "lib/_lean/facts.ex", 9, 3,
          "-- 猫\ndef twice (n : UInt32) : UInt32 := n + n\n", [[0, 10, 5], [7, 11, 5], [48, 12, 5]], []),
    block("lib.one_line", "lib/evil.ex", "User.Lean.OneLine", "lib/_lean/one_line.ex", 18, 3,
          "import LeanElixirEmbed.lib.facts", [[0, 18, 31]], ["lib.facts"]),
    block("lib.sub.proofs", "lib/sub/models.ex", "Sub.Lean.Proofs", "lib/sub/_lean/proofs.ex", 3, 3,
          "import LeanElixirModels\nimport LeanElixirEmbed.lib.one_line\n", [[0, 4, 3], [24, 5, 3], [60, 6, 3]],
          ["lib.one_line"], needs_models=True)]
inputs = json.dumps([[b["module"], b["hash"]] for b in blocks[:2]], separators=(",", ":"))
expected = {"format": 1, "scope": ["lib"], "inputs": "", "proof_inputs": hashlib.sha256(inputs.encode()).hexdigest(),
            "blocks": blocks, "workspace": [], "files": [], "stray": ["lib/_lean/old.ex"], "data": {}}
with open(sys.argv[1], encoding="utf-8") as file:
    found = json.load(file)
found.pop("functions")
assert found == expected, json.dumps(found, indent=1, ensure_ascii=False)
PY

# rejects <line:column> <message> <body of the module>
mkdir -p rejected/lib
rejects() {
    printf 'defmodule A do\n  use Leanfran\n%s\nend\n' "$3" >rejected/lib/a.ex
    expect 254 '' scan rejected
    [[ ! -s out && $(wc -l <err) == 1 ]] || fail 'the output of an error'
    [[ $(cat err) == "lib/a.ex:$1: error: "*"$2"* ]] || fail "expected lib/a.ex:$1: error: $2"
}
rejects 3:12 'literal ~S"""' '  lean :a, """
  def a := 1
  """'
rejects 4:14 'cannot have an interpolation' '  lean :a, """
  -- 猫 def a #{b}
  """'
rejects 3:12 'literal ~S"""' '  lean :a, source()'
rejects 4:3 'duplicate Lean block lib.a' '  lean :a, ~S"a"
  lean :a, ~S"b"'
rejects 3:3 'which a source defines' '  lean :a, ~S"a"
  defmodule Lean.A, do: nil'
rejects 3:22 'unknown Lean block lib.b' '  lean :a, ~S"import LeanElixirEmbed.lib.b"'
rejects 3:22 'lib.a -> lib.a' '  lean :a, ~S"import LeanElixirEmbed.lib.a"'
rejects 3:7 'unexpected reserved word: end' '  foo(['

# A new project that depends on the package. Its compiler writes a module without the check of Lean.
mkdir -p app/lib/sub
cat >app/mix.exs <<EX
defmodule App.MixProject do
  use Mix.Project
  @compilers if System.get_env("PLAIN"), do: [], else: [:leanfran]
  def project, do: [app: :app, version: "0.1.0", compilers: @compilers ++ Mix.compilers(), deps: deps()]
  defp deps, do: [{:leanfran, path: "$package"}]
end
EX
write() {
    cat >app/lib/sub/facts.ex <<EX
defmodule App.Facts do
  use Leanfran
  lean :one, ~S"""
  $1
  """
  Leanfran.lean(:two_words, ~S"two", as: Words)
  def values, do: {One.text(), Words.text()}
end

defmodule App.Plain do
  require Leanfran
  Leanfran.lean(:three, ~S"three")
  def value, do: Three.text()
end
EX
}
cat >'test compiler' <<'PY'
#!/usr/bin/env python3
import json, os, pathlib, subprocess, sys

assert sys.argv[1:5] == ["--lang", "elixir", "sync", "--dir"] and sys.argv[5:] == [os.getcwd()], sys.argv
assert os.environ["LEANFRAN_AUTO_SYNC"] == "0" and os.environ["LEANFRAN_SYNC_MODELS"] == "0"
root = pathlib.Path(sys.argv[5])
with open(root / "calls", "a") as calls:
    calls.write("sync\n")
if (root / "fails").exists():
    sys.exit(7)
scan = subprocess.run(["elixir", "-pa", os.environ["EBIN"], "-e", "Leanfran.CLI.main(System.argv())", "--", "scan"],
                      input=json.dumps({"format": 1, "root": str(root)}), stdout=subprocess.PIPE, text=True, check=True)
for block in json.loads(scan.stdout)["blocks"]:
    file = root / block["output"]["file"]
    file.parent.mkdir(exist_ok=True)
    job = block["job"]
    text = json.dumps(block["text"].strip())
    file.write_text(f"# Code generated by leanfran --lang elixir (generator 1) from {block['module']}. DO NOT EDIT.\n"
                    f"# leanfran block {job['block_hash']} {job['path']}\n"
                    f"defmodule {job['path']} do\n  def text, do: {text}\nend\n")
PY
chmod +x 'test compiler'
export LEANFRAN_CLI="$work/test compiler"
project() { (cd app && "$@"); }
compile() { project mix compile --warnings-as-errors; }
run() { project mix run -e 'IO.inspect({App.Facts.values(), App.Plain.value()})'; }
stale() { expect 1 "leanfran: the Lean block $1 is out of date; run 'leanfran --lang elixir sync'" compile; }
calls() { [[ $(wc -l <app/calls) == "$1" ]] || fail "expected $1 calls of the compiler"; }

write one
stale lib.sub.one
grep -Fq 'lib/sub/facts.ex:3: leanfran:' err || fail 'the position of a stale block'
[[ ! -e app/calls ]] || fail 'the compiler ran without LEANFRAN_AUTO_SYNC=1'
LEANFRAN_AUTO_SYNC=1 expect 0 '{{"one", "two"}, "three"}' run
calls 1
expect 0 '{{"one", "two"}, "three"}' run
expect 0 '' compile
calls 1
expect 0 '[%{module: App.Facts.Lean.One, id: "lib.sub.one", hash: "' project mix run -e '
[one, two] = App.Facts.__leanfran_blocks__()
%{id: "lib.sub.two_words", module: App.Facts.Lean.TwoWords} = two
%{module: module, id: id, hash: hash} = one
IO.puts("[%{module: #{inspect(module)}, id: #{inspect(id)}, hash: #{inspect(hash)}")
[%{id: "lib.sub.three"}] = App.Plain.__leanfran_blocks__()'

write 'one 猫'
stale lib.sub.one
LEANFRAN_AUTO_SYNC=1 expect 0 '{{"one 猫", "two"}, "three"}' run
# Mix compares the times of files in seconds.
wait_second() { sleep 1.1; }
# The build follows the generated files: a change or a deletion compiles the source again.
generated=app/lib/sub/_lean/three.ex
cp "$generated" saved.ex
wait_second
sed 's/^# leanfran block ..../# leanfran block 0000/' saved.ex >"$generated"
stale lib.sub.three
sed 's/App.Plain.Lean/App.Other.Lean/' saved.ex >"$generated"
stale lib.sub.three
wait_second
sed 's/$/\r/' saved.ex >"$generated"
expect 0 '"three"' run
rm "$generated"
stale lib.sub.three
cp saved.ex "$generated"
expect 0 '"three"' run

# The compiled program needs no sources.
build=$(project mix run -e 'IO.puts(Mix.Project.compile_path())')
mv app/lib moved
expect 0 '{"one 猫", "two"}' elixir -pa "$build" -e 'IO.inspect(App.Facts.values())'
mv moved app/lib

# A failed sync stops the build before the sources are compiled.
wait_second
write 'two'
touch app/fails
LEANFRAN_AUTO_SYNC=1 expect 1 "leanfran: leanfran --lang elixir sync --dir $work/app failed (exit 7)" compile
if grep -Fq 'out of date' err; then fail 'the sources were compiled after a failed sync'; fi
rm app/fails
LEANFRAN_CLI=$work/missing LEANFRAN_AUTO_SYNC=1 expect 1 "sync --dir $work/app failed (exit 127)" compile
PLAIN=1 LEANFRAN_AUTO_SYNC=1 expect 1 'compilers: [:leanfran] ++ Mix.compilers()' compile

# The macro rejects what `scan` rejects.
rejects_macro() {
    printf 'defmodule App.Bad do\n  use Leanfran\n  %s\nend\n' "$2" >app/lib/bad.ex
    expect 1 "$1" compile
    grep -Fq 'lib/bad.ex:3: ' err || fail 'the position of an error of the macro'
}
LEANFRAN_AUTO_SYNC=1 expect 0 '' compile
rejects_macro 'directly in the body of a defmodule' 'def f, do: lean(:a, ~S"a")'
rejects_macro 'literal ~S"""' 'lean :a, "a"'
rejects_macro 'cannot have an interpolation' 'lean :a, "a #{1}"'
rejects_macro 'cannot have an escaped quote' 'lean :a, ~S"a \" b"'
rm app/lib/bad.ex
printf 'defmodule App.Script do\n  use Leanfran\n  lean :a, ~S"a"\nend\n' >app/script.exs
expect 1 'script.exs:3: a Lean block must be in a .ex file' project mix run script.exs
echo 'test-scan.sh: passed'
