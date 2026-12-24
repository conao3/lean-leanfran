#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export LEANFRAN_SWIFT_CLI="$root/langs/Swift/test-out/leanfran-swift"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
mkdir -p lean/Proofs
echo '[embed.swift]' >leanfran.toml
cat >main.swift <<'SWIFT'
fatalError("the scanner must never run this file")
Leanfran.lean("facts", #"""
def same (x : Int) := x
def allowed (x : Int) := decide (x > 0)
def correct (x r : Int) := x == r
"""#)
public struct Calc {
  static func identity(_ x: Int) -> Int { x }
  static func helper(_ x: Int) -> Int { identity(x) }
  /* leanfran:model refines=facts.same
     requires=facts.allowed ensures=result:facts.correct */
  public static func guarded(_ x: Int) -> Int { helper(x) }
}
// leanfran:model ensures=result:facts.correct
public func post(_ x: Int) -> Int { x }
SWIFT
cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanSwiftModels
namespace LeanSwiftModel
theorem Calc.guarded.proof.refines : Calc.guarded.obligation.refines := by intro x _; rfl
theorem Calc.guarded.proof.result : Calc.guarded.obligation.result := by
  intro x _
  change (x == x) = true
  simp
theorem post.proof.result : post.obligation.result := by
  intro x
  change (x == x) = true
  simp
end LeanSwiftModel
LEAN
cli=("$root/.lake/build/bin/leanfran" --lang swift)
"${cli[@]}" check --require proved
if grep -q 'let host =' _Lean/Facts.swift; then exit 1; fi
sed '/func identity/s/{ x }/{ x + 1 }/' main.swift >main.swift.new
mv main.swift.new main.swift
if "${cli[@]}" status >rows; then exit 1; fi
grep -Fx 'Calc.guarded [refines]: stale' rows
grep -Fx 'post [result]: proved' rows
export LEANFRAN_VERSION=$("$LEANFRAN_SWIFT_CLI" --version)
export LEANFRAN_GENERATOR_VERSION=$("${cli[@]}" --generator-version)
export LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
python3 - <<'PY'
import json, os, pathlib, subprocess
def run(command):
    data = json.dumps(dict(root=os.getcwd(), blocks={})).encode()
    return json.loads(subprocess.check_output([os.environ['LEANFRAN_SWIFT_CLI'], command],input=data))
def hashes(source):
    pathlib.Path('main.swift').write_text(source)
    return [f['hash'] for f in run('scan')['functions']]
source = pathlib.Path('main.swift').read_text().replace('post(_ x: Int) -> Int { x }','post(_ x: Int) -> Int { Calc.helper(x) }')
a = 'ensures=one:facts.correct ensures=two:facts.correct'
b = 'ensures=two:facts.correct ensures=one:facts.correct'
original = hashes(source.replace('ensures=result:facts.correct',a,1))
changed = hashes(source.replace('ensures=result:facts.correct',b,1))
assert original[0]!=changed[0] and original[1]==changed[1]
parts = run('translate')['modules'][0]['parts']
assert parts[0]['functions']==['Calc.guarded','post'],parts
assert hashes(source) != hashes(source.replace('x == r','r == x'))
PY
# Elaborate and run translated control flow and failing expressions independently of proofs.
cat >main.swift <<'SWIFT'
// leanfran:model refines=facts.input
public func traverse(_ xs: [Int], _ i: Int) -> Int {
  guard i >= 0 else { return 0 }
  var total = xs[i]
  for x in xs { total += x }
  return total
}
// leanfran:model refines=facts.input
public func countdown(_ x: Int) -> Int {
  var n = x
  while n > 0 { n -= 1 }
  return n
}
// leanfran:model refines=facts.input
public func pick(_ x: Int?) -> Int {
  switch x ?? 0 {
    case 0: return 1
    case 1: return 2
    default: return 3
  }
}
// leanfran:model refines=facts.input
public func size(_ s: String) -> Int { s.unicodeScalars.count + s.utf8.count }
// leanfran:model refines=facts.input
public func safe(_ x: Int8) -> Bool { x == 0 || 10 / x > 0 }
// leanfran:model refines=facts.input
public func wrapped(_ x: UInt8) -> UInt8 { x &+ 1 }
// leanfran:model refines=facts.input
public func total(_ x: Double, _ y: Double) -> Double { x + y }
SWIFT
cp "$root/langs/Swift/Sources/Leanfran/lean/LeanSwiftLib/Swift.lean" Translated.lean
python3 - >>Translated.lean <<'PY'
import json, os, subprocess
request = json.dumps(dict(root=os.getcwd(),blocks={})).encode()
result = json.loads(subprocess.check_output([os.environ["LEANFRAN_SWIFT_CLI"],"translate"],input=request))
assert not any('error' in row for row in result['functions']),result
for part in result['modules'][0]['parts']:
    print(part['text'].split('.obligation.')[0].rsplit('\ndef ',1)[0])
PY
cat >>Translated.lean <<'LEAN'
open LeanSwiftModel
def ok [BEq α] (v : Swift.M α) (expected : α) : Bool :=
  match v with
  | .ok a => a == expected
  | .error _ => false
#guard ok (traverse #[1, 2] 1) 5
#guard (match traverse #[] 0 with | .error .indexOutOfBounds => true | _ => false)
#guard ok (countdown 3) 0
#guard ok (pick none) 1
#guard ok (pick (some 1)) 2
#guard ok (size "😀") 5
#guard ok (safe 0) true
#guard ok (wrapped 255) 0
#guard ok (total 2 3) 5
LEAN
lean Translated.lean
# Swift compares strings by canonical equivalence and Lean by code points: only the views are compared.
cat >main.swift <<'SWIFT'
// leanfran:model refines=facts.input
public func same(_ a: String, _ b: String) -> Bool { a == b }
// leanfran:model refines=facts.input
public func before(_ a: String, _ b: String) -> Bool { a < b }
// leanfran:model refines=facts.input
public func literal(_ a: String) -> Bool { a != "x" }
// leanfran:model refines=facts.input
public func lists(_ a: [String], _ b: [String]) -> Bool { a == b }
// leanfran:model refines=facts.input
public func item(_ a: [String]) -> Bool { a[0] == a[1] }
// leanfran:model refines=facts.input
public func option(_ a: String?, _ b: String) -> Bool { a == b }
// leanfran:model refines=facts.input
public func bound(_ a: String) -> Bool {
  let b = a
  return b == a
}
// leanfran:model refines=facts.input
public func chosen(_ a: String) -> Int {
  switch a {
    case "x": return 1
    default: return 0
  }
}
// leanfran:model refines=facts.input
public func scalars(_ a: String, _ b: String) -> Bool { a.unicodeScalars == b.unicodeScalars }
// leanfran:model refines=facts.input
public func bytes(_ a: String, _ b: String) -> Bool { a.utf8 == b.utf8 }
// leanfran:model refines=facts.input
public func absent(_ a: String?) -> Bool { a == nil }
// leanfran:model refines=facts.input
public func lengths(_ a: String, _ b: String) -> Bool { a.utf8.count < b.utf8.count }
SWIFT
python3 - <<'PY'
import json, os, subprocess
request = json.dumps(dict(root=os.getcwd(),blocks={})).encode()
result = json.loads(subprocess.check_output([os.environ["LEANFRAN_SWIFT_CLI"],"translate"],input=request))
errors = {row['id']: row['error']['message'] for row in result['functions'] if 'error' in row}
rejected = {'same', 'before', 'literal', 'lists', 'item', 'option', 'bound', 'chosen'}
assert set(errors) == rejected, errors
assert all('unsupported comparison of' in message and 'unicodeScalars or utf8' in message for message in errors.values()), errors
assert 'unsupported comparison of [String]' in errors['lists'], errors
assert 'unsupported comparison of String?' in errors['option'], errors
PY
