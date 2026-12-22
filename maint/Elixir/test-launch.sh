#!/usr/bin/env bash
# Check the command line of the package, started with `elixir -pa <ebin>` as the compiler starts it.
set -euo pipefail
source "$(dirname "$0")/env.sh"
ebin=$(cd "$ebin" && pwd)
version=$(elixir -pa "$ebin" -e 'IO.puts(Leanfran.Version.version())')
lean=$(sed 's/.*:v//' ../../lean-toolchain)
generator=$(../../.lake/build/bin/leanfran --lang elixir --generator-version)
[[ $(../../.lake/build/bin/leanfran --version) == "leanfran $version (Lean $lean)" ]]
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
cd "$work"
export LEANFRAN_VERSION=$version LEANFRAN_GENERATOR_VERSION=$generator LEANFRAN_LEAN_VERSION=$lean
unset LEANFRAN_AUTO_SYNC LEANFRAN_CLI

launch() { elixir -pa "$ebin" -e ':code.del_path(~c"."); Leanfran.CLI.main(System.argv())' -- "$@"; }
# expect <status> <first line of the output> <input> <argument>...; a leading `out:` selects the standard output.
expect() {
    local expected=$1 text=$2 input=$3 status=0 file=err other=out
    shift 3
    if [[ $text == out:* ]]; then text=${text#out:} file=out other=err; fi
    launch "$@" <<<"$input" >out 2>err || status=$?
    # shellcheck disable=SC2053
    if [[ $status != "$expected" || $(head -1 $file) != $text || -s $other ]]; then
        echo "test-launch.sh: $*: expected status $expected and '$text', found $status" >&2
        cat out err >&2
        exit 1
    fi
}

expect 252 'usage: leanfran-elixir <command>' ''
expect 0 'out:usage: leanfran-elixir <command>' '' --help
expect 0 'out:usage: leanfran-elixir <command>' '' -h
expect 0 "out:$version" '' --version
expect 252 "leanfran: unknown command 'frobnicate'" '' frobnicate
for command in sync check status; do
    expect 255 "leanfran: the leanfran compiler that ran this module tool is older than leanfran-elixir $version; *" '' $command
done
for command in scan translate; do
    expect 0 "out:usage: leanfran-elixir $command" '' $command --help
    expect 252 "leanfran: unknown option '--root' for $command" '' $command --root .
    for input in '' '{' '{} {}' '{"root": 1, "root": 1}' $'\xff'; do
        expect 252 "leanfran: the input of $command is not JSON: *" "$input" $command
    done
    for input in '{}' '[]' '1' '{"format": 1, "root": 1}'; do
        expect 252 "leanfran: the input of $command must be an object with the string \"root\"" "$input" $command
    done
    expect 252 'leanfran: expected format 1' "{\"root\": \"$work\"}" $command
    expect 254 'leanfran: not a directory: /nonexistent/猫' '{"format": 1, "root": "/nonexistent/猫"}' $command
    for name in LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION; do
        saved=${!name}
        unset $name
        expect 255 'leanfran: run leanfran --lang elixir sync, check or status in the Elixir project' '' $command
        case $name in
            LEANFRAN_VERSION) label=release ;;
            LEANFRAN_GENERATOR_VERSION) label=generator ;;
            *) label=Lean ;;
        esac
        export $name=0.0.0
        expect 255 "leanfran: compiler $label version \"0.0.0\", expected $saved; upgrade" '' $command --root .
        export $name=$saved
    done
done
printf '[embed.elixir]\npaths = ["missing"]\n' >leanfran.toml
expect 254 'leanfran.toml:1:1: error: expected a directory of the project: missing' \
    "{\"format\": 1, \"root\": \"$work\", \"config\": {\"paths\": [\"missing\"]}}" scan

# Elixir itself warns about this locale.
status=0
LC_ALL=C launch scan <<<'{"format": 1, "root": "/nonexistent/猫"}' 2>err || status=$?
[[ $status == 254 && $(tail -1 err) == 'leanfran: not a directory: /nonexistent/猫' ]] || { cat err >&2; exit 1; }

# Without Leanfran.CLI.Translate, `translate` answers with the fields that the compiler reads.
input=$(printf '{"format": 1, "root": "%s", "workspace": "%s", "scan": {"functions": []}, "blocks": {}}' "$work" "$work")
if [[ $(elixir -pa "$ebin" -e 'IO.puts(Code.ensure_loaded?(Leanfran.CLI.Translate))') == false ]]; then
    launch translate <<<"$input" >out
    [[ $(cat out) == '{"aggregates":[],"errors":[],"format":1,"functions":[],"modules":[]}' ]] || { cat out >&2; exit 1; }
fi

# Modules on the code path extend both commands.
mkdir -p hooks lib
cat >hooks.ex <<'EX'
defmodule Leanfran.CLI.Models do
  def scan_module(info, {:defmodule, _, _}, source, path) do
    [%{id: info.module, line: info.line, column: info.column, blocks: Enum.map(info.blocks, & &1.name),
       lines: length(String.split(source, "\n")), path: path}]
  end
end

defmodule Leanfran.CLI.Translate do
  def run(%{"format" => {:int, "1"}, "scan" => %{"functions" => []}} = input), do: %{"root" => input["root"], modules: []}
end
EX
elixirc -o hooks hooks.ex
printf 'defmodule A do\n  Leanfran.lean(:one, ~S"a")\n  defmodule B, do: nil\nend\n' >lib/a.ex
hooked() { elixir -pa "$ebin" -pa hooks -e 'Leanfran.CLI.main(System.argv())' -- "$1" <<<"$input"; }
hooked scan >out
grep -Fq '"functions":[{"blocks":["lib.one"],"column":1,"id":"A","line":1,"lines":5,"path":"lib/a.ex"},{"blocks":[],"column":3,"id":"A.B","line":3,"lines":5,"path":"lib/a.ex"}]' out ||
    { cat out >&2; exit 1; }
[[ $(hooked translate) == "{\"modules\":[],\"root\":\"$work\"}" ]]

# A pipe with a slow reader gets the whole output of more than 1 MiB before the VM stops.
python3 - "$ebin" <<'PY'
import json, os, pathlib, subprocess, sys, time

root = pathlib.Path("large").resolve()
(root / "lib").mkdir(parents=True)
text = "".join(f"-- 猫🍎 line {i}\n" for i in range(60000))
quotes = '"""'
(root / "lib/a.ex").write_text(f"defmodule A do\n  use Leanfran\n  lean :a, ~S{quotes}\n{text}{quotes}\nend\n", encoding="utf-8")
arguments = ["elixir", "-pa", sys.argv[1], "-e", ':code.del_path(~c"."); Leanfran.CLI.main(System.argv())', "--", "scan"]
child = subprocess.Popen(arguments, stdin=subprocess.PIPE, stdout=subprocess.PIPE)
# The input is larger than the buffer of a pipe as well.
child.stdin.write(json.dumps({"format": 1, "root": str(root), "config": {}, "padding": "猫🍎x" * 250_000}, ensure_ascii=False).encode())
child.stdin.close()
time.sleep(3)
output = b""
while chunk := os.read(child.stdout.fileno(), 65536):
    output += chunk
    time.sleep(0.005)
assert child.wait() == 0
[block] = json.loads(output)["blocks"]
assert len(output) > 1 << 20 and block["text"] == text and len(block["map"]) == 60001
PY
echo 'test-launch.sh: passed'
