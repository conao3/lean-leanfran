#!/usr/bin/env bash
# Show that the rules of the closed subset are necessary: each change of a file changes the results of a
# function on the Dart VM without a change of its expression, and `translate` gives the changed one no model.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
package=$root/langs/Dart
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export HOME=$work/home
project=$work/project
mkdir -p "$HOME" "$project/lib" "$project/bin" "$project/.dart_tool" "$work/leanfran/lib"

# The annotations alone, so that the test does not need the runtime.
printf "export 'file://%s/lib/src/block.dart';\n" "$package" >"$work/leanfran/lib/leanfran.dart"
printf 'name: app\n' >"$project/pubspec.yaml"
printf '{"configVersion":2,"packages":[{"name":"leanfran","rootUri":"file://%s","packageUri":"lib/"},{"name":"app","rootUri":"file://%s","packageUri":"lib/"}]}\n' \
    "$work/leanfran" "$project" >"$project/.dart_tool/package_config.json"
cat >"$project/lib/spec.dart" <<'DART'
import 'package:leanfran/leanfran.dart';
const spec = LeanBlock('spec', 'def any {α : Type} (_ : Int64) (_ : α) : Bool := true');
DART

# Another class with the names of BigInt that the functions use.
fake='class BigInt { static int from(int x) => x * 10; static const int one = 10; static const int two = 0; }'
import="import 'package:leanfran/leanfran.dart';"
mark="@LeanEnsure('any', 'spec.any')"
big='bool f(int x) => BigInt.from(x) + BigInt.one == BigInt.two;'
printf '%s\n' "$fake" >"$project/lib/shadow.dart"
printf "export 'package:leanfran/leanfran.dart';\n%s\n" "$fake" >"$project/lib/both.dart"
printf 'int from(int x) => x * 10;\nconst int one = 10, two = 0;\n' >"$project/lib/functions.dart"

names=()
declare -A reasons
# example <name> <reason of the error> <file before the change> <changed file>
example() {
    names+=("$1")
    reasons[$1]=$2
    printf '%s\n' "$3" >"$project/lib/${1}_plain.dart"
    printf '%s\n' "$4" >"$project/lib/${1}_changed.dart"
    local kind
    for kind in plain changed; do
        printf "import 'package:app/%s_%s.dart' as m;\nvoid main() => print([for (var x = -2; x < 3; x++) m.f(x)]);\n" \
            "$1" "$kind" >"$project/bin/${1}_$kind.dart"
    done
}

example local 'the function declares BigInt' "$import
$mark
bool f(int x) { return BigInt.from(x) + BigInt.one == BigInt.two; }" "$import
class Fake { int from(int x) => x * 10; final int one = 10; final int two = 0; }
$mark
bool f(int x) { final BigInt = Fake(); return BigInt.from(x) + BigInt.one == BigInt.two; }"
example import 'the file imports shadow.dart' "$import
$mark
$big" "$import
import 'shadow.dart';
$mark
$big"
example prefix 'the file imports functions.dart' "$import
$mark
$big" "$import
import 'functions.dart' as BigInt;
$mark
$big"
example conditional 'the file has a conditional import' "$import
$mark
$big" "import 'package:leanfran/leanfran.dart' if (dart.library.io) 'both.dart';
$mark
$big"
example part 'the file has a part' "$import
$mark
$big" "$import
part 'piece.dart';
$mark
$big"
printf "part of 'part_changed.dart';\n%s\n" "$fake" >"$project/lib/piece.dart"
example version 'the file selects a language version' "$import
$mark
int f(int x) => x + 1_000;" "// @dart=3.0
$import
$mark
int f(int x) => x + 1_000;"
example class 'the file declares BigInt' "$import
$mark
$big" "$import
$fake
$mark
$big"
example typedef 'the file declares BigInt' "$import
${fake/BigInt/Fake}
$mark
$big" "$import
${fake/BigInt/Fake}
typedef BigInt = Fake;
$mark
$big"
example extension 'the file declares BigInt' "$import
$mark
$big" "$import
extension BigInt on Object { static int from(int x) => x * 10; static const int one = 10, two = 0; }
$mark
$big"

version() { sed -n "s/^const String $1 = '\(.*\)';/\1/p" "$package/lib/src/version.dart"; }
LEANFRAN_VERSION=$(version leanfranVersion)
LEANFRAN_GENERATOR_VERSION=$(version generatorVersion)
LEANFRAN_LEAN_VERSION=$(version leanVersion)
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
printf '{"format":1,"root":"%s","config":{},"require":[]}' "$project" |
    dart "$package/bin/leanfran.dart" scan >"$work/scan.json"
printf '{"format":1,"root":"%s","config":{},"blocks":{},"scan":%s}' "$project" "$(cat "$work/scan.json")" |
    dart "$package/bin/leanfran.dart" translate >"$work/translation.json"

# The hash of a function changes with its file, so that a proof for the file before the change is stale.
cp -R "$project" "$work/later"
for name in "${names[@]}"; do cp "$project/lib/${name}_changed.dart" "$work/later/lib/${name}_plain.dart"; done
printf 'name: app\nenvironment:\n  sdk: ^3.14.3\n' >"$work/later/pubspec.yaml"
printf '{"format":1,"root":"%s","config":{},"require":[]}' "$work/later" |
    dart "$package/bin/leanfran.dart" scan >"$work/later.json"
python3 - "$work/scan.json" "$work/later.json" "${names[@]}" <<'PY'
import json
import sys

before, after = (json.load(open(path, encoding="utf-8")) for path in sys.argv[1:3])
if before["proof_inputs"] == after["proof_inputs"]:
    sys.exit("test-closed.sh: the SDK constraint of the package is not an input of the proofs")
hashes = [{f["id"]: f["hash"] for f in scan["functions"]} for scan in (before, after)]
for name in sys.argv[3:]:
    row = f"lib/{name}_plain.dart:f"
    if hashes[0][row] == hashes[1][row]:
        sys.exit(f"test-closed.sh: {name}: the function has the same hash after the change")
PY

# One line for a function: its id, a tab, and the message of its error or nothing. A model without a
# part, or a part without a model, is an error of its own.
cat >"$work/errors.dart" <<DART
import 'dart:io';
import 'file://$package/lib/src/json/parser.dart';
DART
cat >>"$work/errors.dart" <<'DART'

typedef Json = Map<String, Object?>;

void main(List<String> args) {
  final translation = parseJson(File(args[0]).readAsStringSync())! as Json;
  final models = {
    for (final module in (translation['modules']! as List).cast<Json>())
      for (final part in (module['parts']! as List).cast<Json>()) ...part['functions']! as List,
  };
  for (final row in (translation['functions']! as List).cast<Json>()) {
    final error = (row['error'] as Json?)?['message'];
    final isWrong = models.contains(row['id']) == (error != null);
    print('${row['id']}\t${isWrong ? 'wrong parts' : error ?? ''}');
  }
}
DART
dart "$work/errors.dart" "$work/translation.json" >"$work/errors.txt"

run() {
    # A program that does not compile has a result, too.
    dart --packages="$project/.dart_tool/package_config.json" "$project/bin/$1.dart" >"$work/$1.txt" 2>"$work/$1.err" ||
        printf 'exit %s: %s\n' "$?" "$(grep -m 1 -o 'Error: .*' "$work/$1.err")" >"$work/$1.txt"
}
# At most four programs at a time.
for name in "${names[@]}"; do
    for kind in plain changed; do
        while (($(jobs -rp | wc -l) >= 4)); do wait -n; done
        run "${name}_$kind" &
    done
done
wait

failed=0
fail() {
    echo "test-closed.sh: $1" >&2
    failed=1
}
error_of() { awk -F '\t' -v id="lib/$1.dart:f" '$1 == id { print "=" $2 }' "$work/errors.txt"; }
for name in "${names[@]}"; do
    plain=$(cat "$work/${name}_plain.txt")
    changed=$(cat "$work/${name}_changed.txt")
    error=$(error_of "${name}_changed")
    [[ $plain == \[* ]] || fail "$name: the function does not run: $(cat "$work/${name}_plain.err")"
    [[ -n $changed && $plain != "$changed" ]] || fail "$name: the change has no effect: $changed"
    [[ $(error_of "${name}_plain") == "=" ]] || fail "$name: no model before the change: $(error_of "${name}_plain")"
    [[ $error == "=${reasons[$name]}"* ]] || fail "$name: expected the error '${reasons[$name]}', found '${error#=}'"
    printf 'test-closed.sh: %s: %s -> %s; unextracted: %s\n' "$name" "$plain" "$changed" "${error#=}"
done
((failed == 0)) || exit 1
echo "test-closed.sh: ${#names[@]} changes change the result and have no model and no earlier proof"
