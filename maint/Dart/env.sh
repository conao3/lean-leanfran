# Settings of the Dart scripts. Source it from a script in this directory. The scripts need `make -C langs/Dart oracle`.
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
package=$root/langs/Dart
cli=$root/.lake/build/bin/leanfran
# The subcommands of dart write settings below the home directory.
export HOME=$package/test-out/home PUB_CACHE=$package/test-out/pub-cache
mkdir -p "$HOME" "$PUB_CACHE"
packages=$package/.dart_tool/package_config.json

# dart_generate <module> <directory> <options>: writes <directory>/<module>.dart and <directory>/<module>.json, and
# <directory>/<module>_names.dart, a copy of the library with the internal entry of each definition under the name of
# the definition. The tests of the runtime need the entries, which the library itself keeps private.
dart_generate() {
    local module=$1 directory=$2
    shift 2
    (cd "$package" && lake env "$cli" --lang dart module generate --module-name "LeanDartTest.$module" \
        --output-file "$directory/$module.dart" "$@") >"$directory/$module.json"
    python3 - "$module" "$directory" <<'PY'
import json
import sys
from pathlib import Path

module, directory = sys.argv[1], Path(sys.argv[2])
[summary] = json.loads((directory / f"{module}.json").read_text("utf-8"))
source = (directory / f"{module}.dart").read_text("utf-8")
entries = []
for function in summary["functions"]:
    prefix, _, name = function["lean"].rpartition(".")
    member = function["name"]
    if prefix != f"LeanDartTest.{module}" or not name.isidentifier():
        continue
    # A prefix keeps the names of Lean apart from the words of Dart.
    if f" {member} = " in source:
        entries.append(f"$c.Object? l_{name}() {{ return _Ir.{member}; }}")
    elif f" {member}(" in source:
        entries.append(f"const l_{name} = _Ir.{member};")
(directory / f"{module}_names.dart").write_text(source + "\n" + "\n".join(entries) + "\n", "utf-8")
PY
}

# dart_both <program> <arguments>: runs a program with the assertions of the runtime on the VM, and compiled ahead of
# time, in directories of their own at the same time. The outputs are <program>.jit and <program>.aot.
dart_both() {
    local program=${1%.dart} jit aot status=0
    shift
    mkdir -p "$program.jit.d" "$program.aot.d"
    (cd "$program.jit.d" && dart --enable-asserts --packages="$packages" "$program.dart" "$@") >"$program.jit" &
    jit=$!
    (
        dart --suppress-analytics compile exe --packages="$packages" "$program.dart" -o "$program.exe" >"$program.log" ||
            { cat "$program.log" >&2; exit 1; }
        cd "$program.aot.d" && "$program.exe" "$@"
    ) >"$program.aot" &
    aot=$!
    wait "$jit" || { echo "$program: the program failed on the Dart VM" >&2; status=1; }
    wait "$aot" || { echo "$program: the compiled program failed" >&2; status=1; }
    return "$status"
}

# dart_library <Lean file> <output>: compiles a Lean file without imports, and writes the generated library with the
# summary beside it.
dart_library() {
    local source=$1 output=$2 module
    module=$(basename "$source" .lean)
    mkdir "$output.lean"
    # Lean reads only files below its working directory.
    (cd "$(dirname "$source")" && lean -o "$output.lean/$module.olean" -i "$output.lean/$module.ilean" "$module.lean")
    "$cli" --lang dart module generate --module-name "$module" --search-path "$output.lean" --output-file "$output" \
        >"${output%.dart}.json"
}
