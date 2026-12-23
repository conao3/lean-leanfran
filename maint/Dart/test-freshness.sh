#!/usr/bin/env bash
# Check the blocks that a block reaches, on the VM, from a kernel file and compiled ahead of time in a directory without
# the sources, and the automatic sync: test-freshness.sh [<path to leanfran>]
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
leanfran=$(realpath "${1:-$root/.lake/build/bin/leanfran}")
work=$(realpath "$(mktemp -d)")
trap 'rm -rf "$work"' EXIT
export HOME=$work/home LEANFRAN_DART_CLI=$root/langs/Dart/bin/leanfran.dart
unset LEANFRAN_AUTO_SYNC LEANFRAN_CLI
fail() {
    printf 'test-freshness.sh: %s\n' "$*" >&2
    exit 1
}

app=$work/app
mkdir -p "$HOME" "$app/lib/shapes" "$app/bin" "$app/.dart_tool"
cd "$work"
printf 'name: app\nenvironment:\n  sdk: ^3.14.3\ndependencies:\n  leanfran:\n    path: %s\n' "$root/langs/Dart" >"$app/pubspec.yaml"
printf '[embed.dart]\n' >"$app/leanfran.toml"
cat >"$app/.dart_tool/package_config.json" <<JSON
{"configVersion": 2, "packages": [
  {"name": "leanfran", "rootUri": "file://$root/langs/Dart", "packageUri": "lib/", "languageVersion": "3.14"},
  {"name": "app", "rootUri": "../", "packageUri": "lib/", "languageVersion": "3.14"}
]}
JSON
# The block a reaches c only through b.
cat >"$app/lib/blocks.dart" <<'DART'
import 'package:leanfran/leanfran.dart';

const top = LeanBlock('a', r'''
def area (s : Size) : Nat := s.width * s.height
def double (s : Size) : Size := { s with width := twice s.width }
''', uses: ['b']);

const base = LeanBlock('c', r'''
def twice (n : Nat) : Nat := n + n
inductive Color where
  | red
  | green
''');
DART
cat >"$app/lib/shapes/size.dart" <<'DART'
import 'package:leanfran/leanfran.dart';

const size = LeanBlock('b', r'''
structure Size where
  width : Nat
  height : Nat

inductive Shape where
  | square (side : Nat)
  | tinted (size : Size) (color : Color)

def side (n : Nat) : Size := ⟨n, twice n⟩
''', uses: ['c']);
DART
cat >"$app/bin/main.dart" <<'DART'
import 'dart:io';

import 'package:app/_lean/a.dart';
import 'package:app/_lean/c.dart';
import 'package:app/shapes/_lean/b.dart';
import 'package:leanfran/leanfran.dart';

/// A check that reads a file or the current directory fails here.
final class _NoFiles extends IOOverrides {
  Never _reject() => throw StateError('the check used the file system');

  @override
  File createFile(String path) => _reject();

  @override
  Directory createDirectory(String path) => _reject();

  @override
  Directory getCurrentDirectory() => _reject();
}

void main(List<String> args) {
  final two = BigInt.two;
  void run() {
    for (final (name, call) in <(String, Object? Function())>[
      ('A.area', () => A.area(Size(width: two, height: two))),
      ('B.side', () => B.side(two)),
      ('Size', () => Size(width: two, height: two)),
      ('Size.fromJson', () => Size.fromJson('{"width":1,"height":2}')),
      ('ShapeSquare', () => ShapeSquare(two)),
      ('Color.fromJson', () => Color.fromJson('"Green"')),
      ('C.twice', () => C.twice(two)),
    ]) {
      // A failed check fails again at the next call.
      for (var i = 0; i < 2; i++) {
        try {
          print('$name: ${call()}');
        } on StaleBlockException catch (e) {
          print('$name: ${e.message}');
        }
      }
    }
  }

  if (args.contains('sync')) return run();
  IOOverrides.runWithIOOverrides(run, _NoFiles());
}
DART
sync() { "$leanfran" --lang dart sync --dir "$1" >"$work/sync.log" 2>&1 || fail "sync: $(<"$work/sync.log")"; }
sync "$app"

imports() { grep "^import '\.\|^import '[a-z_]*\.dart" "$app/lib/$1"; }
diff - <(imports _lean/a.dart) <<'DART' || fail 'the imports of a'
import '../shapes/_lean/b.dart' as $t0;
import '../blocks.dart' as $src0 show base, top;
import '../shapes/size.dart' as $src1 show size;
DART
diff - <(imports shapes/_lean/b.dart) <<'DART' || fail 'the imports of b'
import '../../_lean/c.dart' as $t0;
import '../size.dart' as $src0 show size;
import '../../blocks.dart' as $src1 show base;
DART

stale() { printf "leanfran: the Lean block %s is out of date; run 'leanfran --lang dart sync'\n" "$1"; }
# expected <block that a, b and c report, or nothing>
expected() {
    local rows=(
        "A.area|4|$1" "B.side|Size(width: 2, height: 4)|$2" "Size|Size(width: 2, height: 2)|$2"
        "Size.fromJson|Size(width: 1, height: 2)|$2" "ShapeSquare|ShapeSquare(side: 2)|$2"
        "Color.fromJson|Color.green|$3" "C.twice|4|$3"
    ) row name value block
    for row in "${rows[@]}"; do
        IFS='|' read -r name value block <<<"$row"
        if [[ -n $block ]]; then value=$(stale "$block"); fi
        printf '%s: %s\n%s: %s\n' "$name" "$value" "$name" "$value"
    done
}
expected '' '' '' >fresh.expected
expected a '' '' >top.expected
expected b b '' >size.expected
expected c c c >base.expected

# Each variant has an edit without a sync. Programs that were compiled run after the sources are gone.
mkdir moved
variant() {
    local name=$1 dir=$work/sources/$1
    mkdir -p "$dir"
    cp -R "$app/." "$dir"
    case $name in
        top) sed -i 's/^def area/-- edited\n&/' "$dir/lib/blocks.dart" ;;
        size) sed -i 's/^def side/-- edited\n&/' "$dir/lib/shapes/size.dart" ;;
        base) sed -i 's/^def twice/-- edited\n&/' "$dir/lib/blocks.dart" ;;
    esac
    (cd "$dir" && dart bin/main.dart) >"$work/$name.jit"
    if [[ $name == size || $name == top ]]; then return; fi
    # With the option, dart does not run pub.
    local options=(--packages=.dart_tool/package_config.json bin/main.dart -o "$work/moved/$name")
    (cd "$dir" && dart --suppress-analytics compile kernel "${options[@]}.dill" >/dev/null &&
        dart --suppress-analytics compile exe "${options[@]}.exe" >/dev/null)
}
pids=()
for name in fresh top size base; do
    variant "$name" 2>"$name.err" &
    pids+=("$!")
done
(cd "$app" && dart --suppress-analytics analyze --fatal-infos) >analysis &
analysis=$!
for pid in "${pids[@]}"; do wait "$pid" || fail "a program failed: $(cat ./*.err)"; done
wait "$analysis" || fail "the analyzer: $(<analysis)"
rm -r sources
for name in fresh base; do
    (cd moved && "./$name.exe") >"$name.aot"
    (cd moved && dart "$name.dill") >"$name.kernel"
    # The automatic sync needs a project above the current directory.
    (cd moved && LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI=false "./$name.exe" sync) >"$name.outside"
done
for output in {fresh,top,size,base}.jit {fresh,base}.{aot,kernel,outside}; do
    diff "${output%.*}.expected" "$output" || fail "the output of $output"
done

# A compiler that only writes down how it was called.
cat >compiler <<'SH'
#!/usr/bin/env bash
printf '%s|%s|%s\n' "$*" "$LEANFRAN_AUTO_SYNC" "$LEANFRAN_SYNC_MODELS" >>"$COMPILER_LOG"
echo 'to stdout'
echo 'to stderr' >&2
exit "$COMPILER_EXIT"
SH
chmod +x compiler
export COMPILER_LOG=$work/calls LEANFRAN_CLI=$work/compiler
# auto <exit code> <current directory>: one run of the program calls the compiler once, also for several stale blocks.
auto() {
    rm -f calls
    (cd "$2" && COMPILER_EXIT=$1 LEANFRAN_AUTO_SYNC=1 "$work/moved/base.exe" sync) >auto.out
    [[ $(<calls) == "--lang dart sync --dir $3|0|0" ]] || fail "the calls of the compiler: $(<calls)"
}
mkdir -p "$app/packages/inner/lib" only/lib
touch "$app/packages/inner/pubspec.yaml" only/pubspec.yaml
auto 0 "$app/packages/inner/lib" "$app"
diff fresh.expected auto.out || fail 'the program after an automatic sync'
auto 0 only/lib "$work/only"
auto 3 "$app" "$app"
[[ $(grep -Fc "leanfran --lang dart sync --dir $app failed (exit 3)" auto.out) == 14 ]] || fail "a failed sync: $(<auto.out)"
[[ $(sed -n '2,3p' auto.out) == $'to stderr\nto stdout' ]] || fail "the output of a failed sync: $(<auto.out)"

# The compiler generates the blocks for the next run.
sed -i 's/n + n/n + n + n/' "$app/lib/blocks.dart"
(cd "$app/bin" && LEANFRAN_CLI=$leanfran LEANFRAN_AUTO_SYNC=1 dart main.dart sync) >auto.out 2>auto.err ||
    fail "the automatic sync: $(cat auto.out auto.err)"
diff fresh.expected auto.out || fail 'the program during an automatic sync'
(cd "$app" && dart bin/main.dart) >auto.out
grep -Fxq 'C.twice: 6' auto.out && grep -Fxq 'B.side: Size(width: 2, height: 6)' auto.out || fail 'the program after a sync'
echo 'test-freshness.sh: passed'
