# Sourced by maint/test-csimp.sh in a fresh directory. An `int` has the type Int64 in Lean, and a `BigInt` the type Int.
# The patterns of the shared script have characters outside of ASCII.
export LC_ALL=C.UTF-8
# `make check-verify` passes the kernel file of the CLI.
export LEANFRAN_DART_CLI=${LEANFRAN_DART_CLI:-$root/langs/Dart/bin/leanfran.dart}
mkdir -p lib bin .dart_tool
printf 'name: app\nenvironment:\n  sdk: ^3.14.3\n' >pubspec.yaml
printf '{"configVersion": 2, "packages": [\n  {"name": "leanfran", "rootUri": "file://%s", "packageUri": "lib/", "languageVersion": "3.14"},\n  {"name": "app", "rootUri": "../", "packageUri": "lib/", "languageVersion": "3.14"}\n]}\n' \
    "$root/langs/Dart" >.dart_tool/package_config.json
printf '[embed.dart]\n' >leanfran.toml
# The Lean definition computes sumTo for 2^64 + 10, which `int` does not hold.
base_range='range 55 98 [2, 3] null 1'
moved_range='range 55 1098 [2, 3] null 1'
rows() { case $1 in spec) printf sums ;; use) printf use ;; esac; }
function_rows() { printf 'lib/%s.dart:%sHost' "$1" "$2"; }

functions() {
    local d='' delta=''
    case $1 in
        offset) d=' + 1000' delta=' + 1000' ;;
        late) delta=' + (n > 100 ? 1 : 0)' ;;
    esac
    # The library and the generated one import each other.
    cat >lib/sums.dart <<DART
import 'package:leanfran/leanfran.dart';
import '_lean/sums.dart';

const sums = LeanBlock('sums', r'''
@[noinline] def sumTo (n : Nat) : Int64 :=
  let x := Int64.ofNat n
  (x * (x + 1)) >>> 1
def twice (n : Nat) : Int64 := sumTo n + sumTo n
@[noinline] def firstOr (x : Option Int64) (d : Int64) : Int64 := x.getD d
def firstTwice (x : Option Int64) (d : Int64) : Int64 := firstOr x d + firstOr x d
@[noinline] def norm (p : Int64 × Int64) : Int64 := p.1 + p.2
def normTwice (p : Int64 × Int64) : Int64 := norm p + norm p
@[noinline] def succ (x : Int64) : Int64 := x + 1
def succTwice (x : Int64) : Int64 := succ (succ x)
def calls (x : Int64) : Int64 := succ x + 1
''');

@LeanModel(refines: 'sums.sumTo')
int sumToHost(@leanNat int n) => (n * (n + 1) >> 1)$delta;

@LeanModel(refines: 'sums.firstOr')
int firstOrHost(int? x, int alt) => (x ?? alt)$d;

@LeanModel(refines: 'sums.norm')
int normHost(LeanPair<int, int> p) => p.fst + p.snd$d;

@LeanModel(refines: 'sums.succ')
int succHost(int x) => x + 1$d;
DART
    # The generated tests call this function until the next sync.
    if [[ $1 == offset && -f calling ]]; then calling; fi
    cat >lib/use.dart <<'DART'
import 'package:leanfran/leanfran.dart';

const use = LeanBlock('use', 'def thrice (n : Nat) : Int64 := sumTo n * 3', uses: ['sums']);
DART
    cat >lib/other.dart <<'DART'
import 'package:leanfran/leanfran.dart';

const other = LeanBlock('other', r'''
@[noinline] def label (s : String) : String := "<" ++ s ++ ">"
def labels (s : String) : String := label s ++ label s
@[noinline] def code (x : UInt32) : UInt32 := x ^^^ 3
@[noinline] def tail (xs : List Int64) : List Int64 := xs
def tails (xs : List Int64) : List Int64 := tail xs
@[noinline] def absent (x : Option String) : Option String := x
def absents (x : Option String) : Option String := absent x
''');

@LeanModel(refines: 'other.label')
String labelHost(String s) => '<' + s + '>';

@LeanModel(refines: 'other.tail')
List<int> tailHost(List<int> xs) => xs;

@LeanModel(refines: 'other.absent')
String? absentHost(String? x) => x;
DART
}

proofs() {
    cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanDartModels
open LeanDartModel.lib

theorem LeanDartModel.lib.sums.sumToHost.proof.refines : sums.sumToHost.obligation.refines := by
  intro n; rfl
theorem LeanDartModel.lib.sums.firstOrHost.proof.refines : sums.firstOrHost.obligation.refines := by
  intro x d
  cases x <;> rfl
theorem LeanDartModel.lib.sums.normHost.proof.refines : sums.normHost.obligation.refines := by
  intro p; rfl
theorem LeanDartModel.lib.sums.succHost.proof.refines : sums.succHost.obligation.refines := by
  intro x; rfl
theorem LeanDartModel.lib.other.tailHost.proof.refines : other.tailHost.obligation.refines := by
  intro x; rfl
theorem LeanDartModel.lib.other.absentHost.proof.refines : other.absentHost.obligation.refines := by
  intro x; rfl
theorem LeanDartModel.lib.other.labelHost.proof.refines : other.labelHost.obligation.refines := by
  simp [other.labelHost.obligation.refines, other.labelHost, label, LeanDartLib.Dart.concat]
LEAN
}

calling() {
    touch calling
    printf "\n@LeanModel(refines: 'sums.calls')\nint callsHost(int x) => Sums.succ(x) + 1;\n" >>lib/sums.dart
}

program() {
    cat >bin/main.dart <<'DART'
import 'package:app/_lean/other.dart';
import 'package:app/_lean/sums.dart';
import 'package:app/_lean/use.dart';
import 'package:leanfran/leanfran.dart';

void main() {
  final n = BigInt.from(10);
  print('sumTo ${Sums.sumTo(n)} ${Sums.twice(n)} ${Use.thrice(n)}');
  print('firstOr ${Sums.firstOr(7, 3)} ${Sums.firstTwice(null, 3)}');
  const pair = LeanPair(1, 2);
  print('norm ${Sums.norm(pair)} ${Sums.normTwice(pair)}');
  print('succ ${Sums.succ(41)} ${Sums.succTwice(40)}');
  final wide = (BigInt.one << 64) + n;
  print(
    'range ${Sums.sumTo(wide)} ${Sums.succ(97)} ${Other.tails([2, 3])} ${Other.absents(null)} ${Other.code(2)}',
  );
  print('label ${Other.label('a')} ${Other.labels('a')}');
}
DART
    dart bin/main.dart
}

models() {
    cat >bin/models.dart <<'DART'
import 'package:app/_lean/leanfran_model_tests.dart';

void main() => LeanfranModelTests.run();
DART
    dart bin/models.dart >model-log || return
    cat model-log >&2
    sed -n 's/ (seed .*//p' model-log
}
typed_models() { models; }

typed_failures='lib/types.dart:wrappedHost [refines]: mismatch
lib/types.dart:unwrappedHost [refines]: the spec failed
lib/types.dart:nestedHost [refines]: the spec failed'

typed() {
    local d='' count=n
    case $1 in
        offset) d=' + BigInt.from(1000)' count+=$d ;;
        negative) count='BigInt.from(-1)' ;;
    esac
    cat >lib/types.dart <<DART
import 'package:leanfran/leanfran.dart';

const types = LeanBlock('types', r'''
namespace typed
$typed
end typed
''');

@LeanModel(refines: 'types.typed.whole')
BigInt wholeHost(@leanNat BigInt x) => x$d;

@LeanModel(refines: 'types.typed.wrapped')
BigInt wrappedHost(BigInt x) => x$d;

@LeanModel(refines: 'types.typed.unwrapped')
BigInt unwrappedHost(BigInt x) => x$d;

@LeanModel(refines: 'types.typed.optional')
BigInt? optionalHost(BigInt x) => x$d;

@LeanModel(refines: 'types.typed.nested')
bool nestedHost(BigInt? x) => x != null;

@LeanModel(refines: 'types.typed.counted')
@leanNat
BigInt countedHost(List<BigInt> xs) {
  var n = BigInt.zero;
  for (final x in xs) {
    n = n + BigInt.one;
  }
  return $count;
}

@LeanModel(refines: 'types.typed.small')
BigInt smallHost(BigInt x) => x + BigInt.one$d;
DART
}

typed_proofs() {
    cat >lean/Proofs/Types.lean <<'LEAN'
import LeanDartModels
open LeanDartModel.lib
theorem LeanDartModel.lib.types.wholeHost.proof.refines : types.wholeHost.obligation.refines := by
  intro x; simp [types.wholeHost, typed.whole]
theorem LeanDartModel.lib.types.wrappedHost.proof.refines : types.wrappedHost.obligation.refines := by
  intro x; rfl
theorem LeanDartModel.lib.types.unwrappedHost.proof.refines : types.unwrappedHost.obligation.refines := by
  intro x; rfl
theorem LeanDartModel.lib.types.optionalHost.proof.refines : types.optionalHost.obligation.refines := by
  intro x; rfl
theorem LeanDartModel.lib.types.nestedHost.proof.refines : types.nestedHost.obligation.refines := by
  intro x; cases x <;> rfl
theorem LeanDartModel.lib.types.countedHost.proof.refines : types.countedHost.obligation.refines := by
  have length (xs : List Int) (n : Int) : xs.foldl (fun n _ => n + 1) n = n + xs.length := by
    induction xs generalizing n with
    | nil => simp
    | cons x xs ih => simp [ih]; omega
  intro xs
  simp only [types.countedHost, typed.counted, LeanDartLib.Dart.bigAdd, LeanDartLib.Dart.forList_eq_foldl, length]
  simp
theorem LeanDartModel.lib.types.smallHost.proof.refines : types.smallHost.obligation.refines := by
  intro x; rfl
LEAN
}

typed_program() {
    cat >bin/typed.dart <<'DART'
import 'package:app/_lean/types.dart';

void main() {
  final x = BigInt.from(5);
  print('whole ${Types.typedWhole(x)}');
  print('wrapped ${Types.typedWrappedOf(x)}');
  print('unwrapped ${Types.typedUnwrappedOf(x)}');
  print('optional ${Types.typedOptional(x)}');
  print('nested ${Types.typedNestedOf(false)}');
  print('counted ${Types.typedCounted([x, x])}');
  print('small ${Types.typedSmall(x)}');
}
DART
    dart bin/typed.dart
}

wrong_functions() {
    cat >lib/wrong.dart <<DART
import 'package:leanfran/leanfran.dart';

const wrong = LeanBlock('wrong', r'''
$wrong
''');

@LeanModel(refines: 'wrong.text')
bool textHost(BigInt x) => true;

@LeanModel(refines: 'wrong.words')
BigInt wordsHost(BigInt x) => x;

@LeanModel(refines: 'wrong.two')
BigInt twoHost(BigInt x) => x;

@LeanEnsure('holds', 'wrong.holds')
BigInt heldHost(BigInt x) => x;

@LeanModel(refines: 'wrong.fine', requires: 'wrong.allowed')
BigInt askedHost(BigInt x) => x;

@LeanModel(refines: 'wrong.fine')
BigInt fineHost(BigInt x) => x;
DART
}

wrong_rows() {
    local name
    for name in "$@"; do printf 'lib/wrong.dart:%sHost\n' "$name"; done
}
