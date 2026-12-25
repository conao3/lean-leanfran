#!/usr/bin/env bash
# Check which changes make a proof stale, the calls and the checks of the functions that replace their specs, the functions
# that do not replace one, and the random tests of types that they do not know: test-contracts.sh <leanfran>
set -euo pipefail
leanfran=$(realpath "${1:?usage: maint/Dart/test-contracts.sh <path to leanfran>}")
root=$(cd "$(dirname "$0")/../.." && pwd)
package=$root/langs/Dart
# `make check-verify` passes the kernel file of the CLI.
export LEANFRAN_DART_CLI=${LEANFRAN_DART_CLI:-$package/bin/leanfran.dart}
unset LEANFRAN_AUTO_SYNC LEANFRAN_RUNS LEANFRAN_SEED
work=$(realpath "$(mktemp -d)")
trap 'rm -rf "$work"' EXIT
export HOME=$work/home
mkdir "$HOME"

fail() {
    printf 'test-contracts.sh: %s\n' "$*" >&2
    cat out err >&2
    exit 1
}

# expect <status> <leanfran arguments...>
expect() {
    local expected=$1 status=0
    shift
    "$leanfran" --lang dart "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}

# project <name>: a new project with the package app, as the current directory.
project() {
    mkdir -p "$work/$1"/{lib,bin,lean/Proofs,.dart_tool}
    cd "$work/$1"
    printf 'name: app\nenvironment:\n  sdk: ^3.14.3\n' >pubspec.yaml
    printf '{"configVersion": 2, "packages": [\n  {"name": "leanfran", "rootUri": "file://%s", "packageUri": "lib/", "languageVersion": "3.14"},\n  {"name": "app", "rootUri": "../", "packageUri": "lib/", "languageVersion": "3.14"}\n]}\n' \
        "$package" >.dart_tool/package_config.json
    printf '[embed.dart]\npaths = ["lib", "bin"]\n' >leanfran.toml
}

# prints <expected lines>: the output of bin/main.dart.
prints() {
    dart --enable-asserts bin/main.dart >out 2>err || fail 'the program failed'
    diff -u - out <<<"$1" || fail "the output of the program, $2"
}

# edit <sed expression> <file>
edit() {
    cp "$2" before
    sed "$1" before >"$2"
    ! cmp -s before "$2" || fail "no change by $1"
}

stale_proofs() {
    project stale
    cat >lib/calc.dart <<'DART'
import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
@[noinline] def next (x : Int64) : Int64 := x + 1
def nextTwice (x : Int64) : Int64 := next (next x)
def allowed (x : Int64) : Bool := x > 0
def correct (x r : Int64) : Bool := x == r
@[noinline] def low (n : Nat) : Int64 := Int64.ofNat n + 1
def lowTwice (n : Nat) : Int64 := low n + low n
''');

int helper(int x) => x;

@LeanModel(refines: 'facts.next', requires: 'facts.allowed')
@LeanEnsure('result', 'facts.correct')
int guarded(int x) => helper(x);

@LeanModel(refines: 'facts.next')
int next(int x) => x + 1;

@LeanModel(refines: 'facts.low')
int low(@leanNat int n) => n + 1;
DART
    cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanDartModels
namespace LeanDartModel.lib.calc
theorem guarded.proof.result : guarded.obligation.result := by
  intro x _
  simp [guarded, helper, _root_.correct]
theorem next.proof.refines : next.obligation.refines := by intro x; rfl
theorem low.proof.refines : low.obligation.refines := by intro n; rfl
end LeanDartModel.lib.calc
LEAN
    cat >bin/main.dart <<'DART'
import 'package:app/_lean/facts.dart';

void main() {
  print(Facts.nextTwice(1));
  final limit = BigInt.one << 63;
  for (final n in [BigInt.two, limit - BigInt.one, limit, (limit << 1) + BigInt.two]) {
    print('${Facts.low(n)} ${Facts.lowTwice(n)}');
  }
}
DART
    # No generated file exists before the first check, which translates the functions.
    expect 0 check
    local rows='lib/calc.dart:guarded [refines]: missing
lib/calc.dart:guarded [result]: proved
lib/calc.dart:low [refines]: proved
lib/calc.dart:next [refines]: proved'
    diff -u - out <<<"$rows" || fail 'the rows of the first check'
    local facade=lib/_lean/facts.dart
    grep -Eq '^import .package:app/calc.dart. as \$m0;$' $facade || fail 'no import of the functions'
    [[ $(grep -Eo '\$m0\.[a-z]+' $facade | sort -u | xargs) == '$m0.low $m0.next' ]] || fail 'the functions that replace their specs'
    grep -Fq 'if (x0 is! $c.int) return ' $facade || fail 'no range of a @leanNat int'
    head -n 1 lib/_lean/leanfran_model_tests.dart | grep -Fq 'from LeanDartModel.Project.' || fail 'the header of the random tests'
    local base='3
3 6
-9223372036854775808 0
-9223372036854775807 2
3 6'
    prints "$base" 'after a check'
    expect 0 status
    mkdir ../original
    cp -R lib ../original

    # restored <change>: the state after it, and that the earlier sources have their proofs.
    restored() {
        expect 1 status
        grep -Eq '^lib/calc.dart.*\]: stale$' out || fail "the state after $1"
        rm -r lib
        cp -R ../original/lib .
        expect 0 status
    }
    edit 's/^int helper(int x) => x;/int helper(int x) => x + 0;/' lib/calc.dart
    expect 1 status
    [[ $(grep -c 'guarded \[.*: stale$' out) == 2 && $(grep -c ': proved$' out) == 2 ]] || fail 'the rows of the callers of a helper'
    restored 'a change of a helper'
    edit "s/, requires: 'facts.allowed'//" lib/calc.dart
    restored 'a change of a contract'
    edit 's/@leanNat int n/int n/' lib/calc.dart
    restored 'a change of a parameter'
    edit 's/x == r/r == x/' lib/calc.dart
    restored 'a change of a Lean definition'
    edit 's/$/\r/' lib/calc.dart
    expect 0 status
    rm -r lib
    cp -R ../original/lib .

    # The generated code calls the function of the project until the next sync. The Lean definition computes the results for
    # the numbers that `int` does not hold.
    edit 's/=> n + 1;/=> n + 1001;/; s/=> x + 1;/=> 1 + x;/' lib/calc.dart
    prints '3
1003 2006
-9223372036854774808 2000
-9223372036854775807 2
3 6' 'with another function'
    expect 1 status
    grep -Fxq 'facts: stale' out || fail 'the block of a changed function'
    expect 0 sync
    prints "$base" 'after a sync with another function'
    expect 1 status
    if grep -Fxq 'facts: stale' out; then fail 'the block after a sync'; fi
    edit 's/=> n + 1001;/=> n + 1;/' lib/calc.dart
    sed 's/next.obligation.refines := by intro x; rfl/next.obligation.refines := by\n  intro x; simp [next, _root_.next, Int64.add_comm]/' \
        lean/Proofs/Calc.lean >proofs
    mv proofs lean/Proofs/Calc.lean
    expect 0 check
    prints "$base" 'after a check of the changed function'
    grep -Fq '$m0.next(' $facade || fail 'the changed function does not replace its spec'
    expect 0 status
}

# What a proof depends on apart from the text of the function: the helpers of its own file and not those of another one with
# the same names, what decides the meaning of the names in the file, and the language version of the package.
closed_world() {
    project closed
    local file
    for file in one two; do
        local step=1
        [[ $file == one ]] || step=2
        cat >lib/$file.dart <<DART
import 'package:leanfran/leanfran.dart';

const ${file}s = LeanBlock('${file}s', '''
@[noinline] def $file (x : Int64) : Int64 := x + $step
def ${file}Twice (x : Int64) : Int64 := $file ($file x)
''');

int helper(int x) => x + $step;

@LeanModel(refines: '${file}s.$file')
int $file(int x) => helper(x);
DART
    done
    cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanDartModels
theorem LeanDartModel.lib.one.one.proof.refines : LeanDartModel.lib.one.one.obligation.refines := by intro x; rfl
theorem LeanDartModel.lib.two.two.proof.refines : LeanDartModel.lib.two.two.obligation.refines := by intro x; rfl
LEAN
    cat >bin/main.dart <<'DART'
import 'package:app/_lean/ones.dart';
import 'package:app/_lean/twos.dart';

void main() => print('${Ones.oneTwice(1)} ${Twos.twoTwice(1)}');
DART
    printf 'class BigInt {}\n' >lib/shadow.dart
    expect 0 check --require proved
    prints '3 5' 'after a check'
    grep -Fq '$m0.one(' lib/_lean/ones.dart || fail 'the function does not replace its spec'
    expect 0 status --require proved
    mkdir ../first
    cp -R . ../first

    # drops <change> <stale function...>: the state after a change, and that the next sync runs the Lean bodies again.
    drops() {
        local change=$1 name
        shift
        expect 1 status --require proved
        for name in "$@"; do
            grep -Fxq "lib/$name.dart:$name [refines]: stale" out || fail "the state of $name after $change"
        done
        [[ $(grep -c '\]: proved$' out) == $((2 - $#)) ]] || fail "the other functions after $change"
        "$leanfran" --lang dart sync >out 2>err || fail "a sync after $change"
        for name in "$@"; do
            if grep -Fq "\$m0.$name(" "lib/_lean/${name}s.dart"; then fail "$name replaces its spec after $change"; fi
        done
        prints '3 5' "after $change"
    }
    # again: the project with its proofs.
    again() {
        cd ..
        rm -r closed
        cp -R first closed
        cd closed
        expect 0 status --require proved
    }

    edit 's/=> x + 1;/=> x + 2;/' lib/one.dart
    edit 's/^int helper(int x) => x + 2;/int helper(int x) => x + 1;/' lib/two.dart
    prints '5 3' 'with the helpers of the other files, before a sync'
    drops 'an exchange of two helpers' one two
    expect 1 check
    if grep -q '\]: proved$' out; then fail 'a proof of a function with the helper of another file'; fi
    prints '3 5' 'after a check of functions that differ from their specs'
    again
    local change
    for change in "import 'shadow.dart';" "import 'package:other/other.dart' as other;" '// @dart=3.5' 'class BigInt {}'; do
        case $change in
            class*) printf '\n%s\n' "$change" >>lib/one.dart ;;
            //*) edit "1s|^|$change\n|" lib/one.dart ;;
            *) edit "1s|\$|\n$change|" lib/one.dart ;;
        esac
        # A project with this import does not compile.
        if [[ $change == *other* ]]; then
            mkdir -p other/lib
            touch other/lib/other.dart
            edit 's|^  {"name": "app"|  {"name": "other", "rootUri": "../other/", "packageUri": "lib/", "languageVersion": "3.14"},\n&|' \
                .dart_tool/package_config.json
        fi
        drops "$change" one
        expect 1 check
        grep -Eq '^lib/one.dart:one .*unextracted' out || fail "the model after $change"
        again
    done
    edit 's/\^3.14.3/^3.14.0/' pubspec.yaml
    drops 'a change of the SDK constraint' one two
    expect 0 check --require proved
    grep -Fq '$m0.one(' lib/_lean/ones.dart || fail 'no replacement after a check with another SDK constraint'
}

# `LeanUnit` has a model, but compiled Lean code drops such arguments, so no function with one replaces its spec.
units() {
    project units
    cat >lib/calc.dart <<'DART'
import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
@[noinline] def first (_ : Unit) (x : Int64) : Int64 := x + 1
@[noinline] def last (p : Int64 × Unit) : Unit := p.2
@[noinline] def next (x : Int64) : Int64 := x + 1
def uses (x : Int64) : Int64 × Unit := (next (first () x), last (x, ()))
def same (x r : Unit) : Bool := x == r
''');

@LeanModel(refines: 'facts.first')
int first(LeanUnit u, int x) => x + 1;

@LeanModel(refines: 'facts.last')
LeanUnit last(LeanPair<int, LeanUnit> p) => p.snd;

@LeanModel(refines: 'facts.next')
int next(int x) => x + 1;

@LeanEnsure('same', 'facts.same')
LeanUnit same(LeanUnit x) => x == LeanUnit.unit ? LeanUnit.unit : x;
DART
    cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanDartModels
namespace LeanDartModel.lib.calc
theorem first.proof.refines : first.obligation.refines := by intro _ x; rfl
theorem last.proof.refines : last.obligation.refines := by intro p; rfl
theorem next.proof.refines : next.obligation.refines := by intro x; rfl
theorem same.proof.same : same.obligation.same := by intro x; rfl
end LeanDartModel.lib.calc
LEAN
    cat >bin/main.dart <<'DART'
import 'package:app/_lean/facts.dart';
import 'package:app/_lean/leanfran_model_tests.dart';

void main() => print('${Facts.uses(1)} ${LeanfranModelTests.run()}');
DART
    expect 0 check --require proved
    prints 'LeanPair(3, LeanUnit.unit) true' 'with LeanUnit'
    [[ $(grep -Eo '\$m0\.[a-z]+' lib/_lean/facts.dart | sort -u) == '$m0.next' ]] || fail 'the functions that replace their specs'
}

# The arguments and the results of the functions that replace their specs.
boundaries() {
    project boundaries
    cat >lib/calc.dart <<'DART'
import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
@[noinline] def grow (n : Nat) : Nat := n + 1
def growTwice (n : Nat) : Nat := grow (grow n)
@[noinline] def text (s : String) (n : Nat) (t : String) : String := if Int64.ofNat n == 0 then s else s ++ t
def textTwice (s : String) (n : Nat) (t : String) : String := text (text s n t) n s
@[noinline] def swap (p : (Option Int64) × (List Bool)) : (List Bool) × (Option Int64) := (p.2, p.1)
def swapTwice (p : (Option Int64) × (List Bool)) : (Option Int64) × (List Bool) :=
  let q := swap p
  (q.2, q.1)
@[noinline] def flag (b : Bool) : Bool := !b
def flags (bs : List Bool) : List Bool := bs.map flag
''');

@LeanModel(refines: 'facts.grow')
@leanNat
BigInt grow(@leanNat BigInt n) => n + BigInt.one;

@LeanModel(refines: 'facts.text')
String text(String s, @leanNat int n, String t) => n == 0 ? s : s + t;

@LeanModel(refines: 'facts.swap')
LeanPair<List<bool>, int?> swap(LeanPair<int?, List<bool>> p) => LeanPair(p.snd, p.fst);

@LeanModel(refines: 'facts.flag')
bool flag(bool b) => !b;
DART
    cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanDartModels
namespace LeanDartModel.lib.calc
theorem grow.proof.refines : grow.obligation.refines := by intro n; rfl
theorem text.proof.refines : text.obligation.refines := by
  intro s n t
  simp only [text, _root_.text]
theorem swap.proof.refines : swap.obligation.refines := by intro p; rfl
theorem flag.proof.refines : flag.obligation.refines := by intro b; rfl
end LeanDartModel.lib.calc
LEAN
    cat >bin/main.dart <<'DART'
import 'package:app/_lean/facts.dart';
import 'package:leanfran/leanfran.dart';

void show(Object? Function() call) {
  try {
    print(call());
  } on ValidationException catch (e) {
    print('rejected ${e.path}');
  } on StateError catch (e) {
    print(e.message);
  }
}

void main() {
  final wide = BigInt.one << 64;
  // The calls repeat, since a wrong count of references shows at a later use of a value.
  for (var i = 0; i < 2; i++) {
    show(() => Facts.growTwice(wide));
    show(() => Facts.textTwice('a', BigInt.one, 'b'));
    show(() => Facts.textTwice('a', wide, 'b'));
    show(() => Facts.textTwice('a', wide + BigInt.one, 'b'));
    show(() => Facts.swapTwice(const LeanPair(null, [true])));
    show(() => Facts.swapTwice(const LeanPair(-1, [])).fst);
    show(() => Facts.flags([true, false]));
  }
}
DART
    expect 0 check --require proved
    [[ $(grep -c '"extern": "dart:package:app/calc.dart#' leanfran.lock) == 4 ]] || fail 'the functions that replace their specs'
    local once
    once='18446744073709551618
aba
a
aba
LeanPair(null, [true])
-1
[false, true]'
    prints "$once
$once" 'after a check'
    # A closure and a wide argument reach the bridge, and what the function returns is checked.
    edit "s/=> n + BigInt.one;/=> -n;/; s/n == 0 ? s : s + t;/n == 0 ? s : '\\\\uD800';/; s/=> !b;/=> throw StateError('bad flag');/" lib/calc.dart
    once='rejected $result
rejected $result
a
aba
LeanPair(null, [true])
-1
bad flag'
    prints "$once
$once" 'with functions that return invalid values'
}

# The libraries that generated code cannot import, and the paths of the others.
libraries() {
    project libraries
    local name
    for name in inner outer; do
        local dir=lib
        [[ $name == inner ]] || dir=bin
        mkdir -p "$dir/a b"
        cat >"$dir/a b/$name.dart" <<DART
import 'package:leanfran/leanfran.dart';

const $name = LeanBlock('$name', '@[noinline] def $name (x : Int64) : Int64 := x + 1');
DART
    done
    cat >lib/calc.dart <<'DART'
import 'package:leanfran/leanfran.dart';

@LeanModel(refines: 'outer.outer')
int outer(int x) => x + 1;
DART
    cat >bin/calc.dart <<'DART'
import 'package:leanfran/leanfran.dart';

@LeanModel(refines: 'inner.inner')
int inner(int x) => x + 1;

@LeanModel(refines: 'outer.outer')
int beside(int x) => x + 1;
DART
    cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanDartModels
theorem LeanDartModel.lib.calc.outer.proof.refines : LeanDartModel.lib.calc.outer.obligation.refines := by intro x; rfl
theorem LeanDartModel.bin.calc.inner.proof.refines : LeanDartModel.bin.calc.inner.obligation.refines := by intro x; rfl
LEAN
    cat >bin/main.dart <<'DART'
import 'package:app/_lean/leanfran_model_tests.dart' as inside;

import '../lib/a b/_lean/inner.dart';
import '_lean/leanfran_model_tests.dart';
import 'a b/_lean/outer.dart';

void main() {
  print('${Inner.inner(1)} ${Outer.outer(1)}');
  print(LeanfranModelTests.run());
  print(inside.LeanfranModelTests.run());
}
DART
    expect 0 check
    if grep -Fq '$m0' "lib/a b/_lean/inner.dart"; then fail 'an import of bin in lib'; fi
    grep -Fq "import 'package:app/calc.dart' as \$m0;" "bin/a b/_lean/outer.dart" || fail 'an import of lib in bin'
    prints '2 2
true
lib/calc.dart:outer [refines]: the spec failed (seed 1, run 0)
  input: x=0
  error: the Lean block outer is not in lib
false' 'with libraries outside of lib'
    # The function of a library outside of lib, by its relative path.
    cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanDartModels
theorem LeanDartModel.bin.calc.beside.proof.refines : LeanDartModel.bin.calc.beside.obligation.refines := by intro x; rfl
LEAN
    expect 0 check
    grep -Fq "import '../../calc.dart' as \$m0;" "bin/a b/_lean/outer.dart" || fail 'a relative import'
    edit 's/int beside(int x) => x + 1/int beside(int x) => x + 2/' bin/calc.dart
    dart bin/main.dart >out 2>err || fail 'the program failed'
    [[ $(head -n 1 out) == '2 3' ]] || fail 'the call of a relative import'
}

# Types without a translation, and functions that the tests cannot call.
random_tests() {
    project random
    cat >lib/values.dart <<'DART'
import 'dart:io';

import 'package:leanfran/leanfran.dart' as lf;
import 'package:leanfran/leanfran.dart' show LeanEnsure, LeanModel, leanNat;

import '_lean/facts.dart';

const facts = lf.LeanBlock('facts', r'''
structure Range where
  first : UInt32
  last : UInt32
def width (r : Range) : UInt32 := r.last - r.first
def many (a : List (Option Int64)) (b : (String × Int)) (c : Option (List Bool)) (d : Nat) : Bool := true
def twice (n : Nat) : Nat := n * 2
def small (n : Nat) : Bool := n < 1000
def never (_ : Nat) : Bool := false
def effect (x : Int64) : IO Int64 := pure x
def succ (x : Int64) : Int64 := x + 1
def positive (x r : Int64) : Bool := r > 0 || x < 0
def same (x r : Nat) : Bool := x == r
''');

@LeanModel(refines: 'facts.many')
bool many(List<int?> a, lf.LeanPair<String, BigInt> b, List<bool>? c, @leanNat int d) {
  File('many').writeAsStringSync('$a ${b.fst.runes} ${b.snd} $c $d\n', mode: FileMode.append);
  return true;
}

@LeanModel(refines: 'facts.twice', requires: 'facts.small')
@leanNat
BigInt twice(@leanNat BigInt n) => n * BigInt.two;

@LeanModel(refines: 'facts.twice', requires: 'facts.never')
@leanNat
BigInt discarded(@leanNat BigInt n) => n;

@LeanModel(refines: 'facts.succ')
int calls(int x) => Facts.succ(x);

@LeanEnsure('positive', 'facts.positive')
int zero(int x) => 0;

@LeanEnsure('same', 'facts.same')
@leanNat
BigInt negative(@leanNat BigInt n) => n - BigInt.one;

@LeanModel(refines: 'facts.effect')
int effects(int x) => x;

@LeanModel(refines: 'facts.absent')
int absent(int x) => x;

@LeanModel(refines: 'facts.succ')
int arity(int x, int y) => x;

@LeanModel(refines: 'facts.width')
int width(Range r) => r.last - r.first;

@LeanModel(refines: 'facts.succ')
int optional([int x = 0]) => x + 1;

@LeanModel(refines: 'facts.succ')
int strange(int Function(int) f) => f(1);

@LeanModel(refines: 'facts.succ')
int natural(@leanNat int? x) => 1;

@LeanEnsure('Bad', 'facts.positive')
int label(int x) => x;
DART
    cat >lib/hidden.dart <<'DART'
import 'package:leanfran/leanfran.dart';

@LeanModel(refines: 'facts.succ')
int _hidden(int x) => x + 1;

void use() => _hidden(1);
DART
    cat >bin/main.dart <<'DART'
import 'package:app/_lean/leanfran_model_tests.dart';

void main() => print(LeanfranModelTests.run());
DART
    expect 0 sync
    dart --suppress-analytics analyze --fatal-infos lib/_lean >out 2>err || fail 'the analysis of the generated code'
    local expected
    expected=$(cat <<'ROWS'
lib/hidden.dart:_hidden [model]: the random tests do not support a private function
lib/values.dart:discarded [requires]: too many discarded inputs (seed 1, run 0)
lib/values.dart:zero [positive]: positive does not hold (seed 1, run 0)
  input: x=0
  got: 0
lib/values.dart:negative [same]: same does not hold (seed 1, run 0)
  input: n=0
  got: -1
lib/values.dart:effects [refines]: the spec failed (seed 1, run 0)
  input: x=0
  error: effect has effects
lib/values.dart:absent [refines]: the spec failed (seed 1, run 0)
  input: x=0
  error: absent is not a public function of the Lean block facts
lib/values.dart:arity [refines]: the spec failed (seed 1, run 0)
  input: x=0, y=0
  error: succ takes 1 arguments, not 2
lib/values.dart:width [model]: the random tests do not support the type Range
lib/values.dart:optional [model]: the random tests do not support the optional or named parameter x
lib/values.dart:strange [model]: the random tests do not support the type int Function ( int )
lib/values.dart:natural [model]: the random tests do not support @leanNat int ?
lib/values.dart:label [model]: invalid or repeated label 'Bad'
false
ROWS
)
    prints "$expected" 'with random inputs'
    [[ $(wc -l <many) == 200 && $(sort -u many | wc -l) -gt 150 ]] || fail 'the inputs of many'
    prints "$expected" 'in a second run'
    if LEANFRAN_SEED=x dart bin/main.dart >out 2>err; then fail 'an invalid seed'; fi
    grep -Fq 'LEANFRAN_SEED is not a valid number: x' err || fail 'the message for an invalid seed'

    # A private function can have a proof, but no generated code calls it.
    cat >lean/Proofs/Values.lean <<'LEAN'
import LeanDartModels
theorem LeanDartModel.lib.hidden._hidden.proof.refines : LeanDartModel.lib.hidden._hidden.obligation.refines := by intro x; rfl
LEAN
    expect 1 check
    grep -Fxq 'lib/hidden.dart:_hidden [refines]: proved' out || fail 'the proof of a private function'
    if grep -Fq '#_hidden' leanfran.lock; then fail 'a private function replaces its spec'; fi

    printf "import 'package:leanfran/leanfran.dart';\n\nconst tests = LeanBlock('leanfran_model_tests', 'def one : Nat := 1');\n" >lib/tests.dart
    expect 254 sync
    grep -Fq 'rename the Lean block leanfran_model_tests' err || fail 'a block with the name of the random tests'

    # The public class of a block has the name of the block, so its other names cannot be the same. No option changes it.
    cat >lib/tests.dart <<'DART'
import 'package:leanfran/leanfran.dart';

const size = LeanBlock('size', r'''
structure Size where
  width : Nat
def span (s : Size) := s.width
''');
DART
    expect 254 sync
    grep -Fq 'the Dart name Size belongs to both the facade and Size; rename the Lean block or the Lean type' err ||
        fail 'a type with the name of its block'
    if grep -Eq -- "--facade|'as'" err; then fail 'advice that a block cannot follow'; fi
}

# The committed sample has every proof.
sample() {
    mkdir "$work/sample"
    cd "$work/sample"
    expect 0 status --dir "$package/samples/verified-clamp" --require proved --output json
    python3 - <<'PY'
import json
result = json.load(open("out"))
rows = {(f["id"], f["label"]): f["status"] for f in result["functions"]}
file = "lib/pricing.dart:"
assert rows == {(file + "clamp", "refines"): "proved", (file + "limit", "inside"): "proved", (file + "sumTo", "refines"): "proved"}, result
PY
}

pids=()
parts=(stale_proofs closed_world units boundaries libraries random_tests sample)
for part in "${parts[@]}"; do
    ("$part") >"$work/$part.log" 2>&1 &
    pids+=("$!:$part")
done
status=0
for item in "${pids[@]}"; do
    if ! wait "${item%%:*}"; then
        printf '%s failed\n' "${item#*:}" >&2
        cat "$work/${item#*:}.log" >&2
        status=1
    fi
done
[[ $status == 0 ]] || exit 1
echo 'test-contracts.sh: stale proofs, the inputs of the proofs, LeanUnit, boundaries, libraries, random tests and the sample passed'
