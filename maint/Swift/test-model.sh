#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
leanfran=$(realpath "${1:-$root/.lake/build/bin/leanfran}")
export LEANFRAN_SWIFT_CLI="${LEANFRAN_SWIFT_CLI:-$root/langs/Swift/test-out/leanfran-swift}"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
cp "$root/langs/Swift/Sources/Leanfran/lean/LeanSwiftLib/Swift.lean" Main.lean
cat >>Main.lean <<'LEAN'

def showResult [Swift.Fixed α] (v : Swift.M α) : String :=
  match v with
  | .ok n => toString (Swift.Fixed.read n)
  | .error _ => "error"

def exercise (α : Type) [f : Swift.Fixed α] : IO Unit := do
  for x in [f.lo, f.lo + f.size - 1, 0, 7, -7] do
    let a : α := Swift.wrap x
    IO.println (showResult (Swift.neg a))
    for y in [0, 1, -1, 3, -3] do
      let b : α := Swift.wrap y
      for op in [Swift.add, Swift.sub, Swift.mul, Swift.div, Swift.rem] do
        IO.println (showResult (op a b))
      for op in [Swift.wadd, Swift.wsub, Swift.wmul] do
        IO.println (f.read (op a b))

def main : IO Unit := do
  exercise Int
  exercise Nat
LEAN
cat >main.swift <<'SWIFT'
func exercise<T: FixedWidthInteger>(_ type: T.Type) {
  for a in [T.min, T.max, 0, 7, T(truncatingIfNeeded: -7)] {
    let (negV, negOv) = T(0).subtractingReportingOverflow(a)
    print(negOv ? "error" : String(negV))
    for b in [T(0), 1, T(truncatingIfNeeded: -1), 3, T(truncatingIfNeeded: -3)] {
      for (v, overflow) in [a.addingReportingOverflow(b), a.subtractingReportingOverflow(b),
                            a.multipliedReportingOverflow(by:b), a.dividedReportingOverflow(by:b),
                            a.remainderReportingOverflow(dividingBy:b)] {
        print(overflow ? "error" : String(v))
      }
      for v in [a &+ b, a &- b, a &* b] { print(v) }
    }
  }
}
exercise(Int.self)
exercise(UInt.self)
SWIFT
for width in 8 16 32 64; do
    for type in Int UInt; do
        echo "  exercise $type$width" >>Main.lean
        echo "exercise($type$width.self)" >>main.swift
    done
done
cat >>Main.lean <<'LEAN'
  let s := "é😀"
  IO.println (Swift.count (Swift.scalars s))
  IO.println (Swift.count (Swift.utf8 s))
  for i in [-1, 0, 2, 3] do
    IO.println (showResult (Swift.get (#[1, 2, 3] : Array Int) i))
  for d in [(0.0 : Float), -0.0, 1.5, -1.5] do
    match Swift.neg d with
    | .ok r => IO.println r.toBits
    | .error _ => IO.println "error"
  for fl in [(0.0 : Float32), -0.0, 1.5, -1.5] do
    match Swift.neg fl with
    | .ok r => IO.println r.toBits
    | .error _ => IO.println "error"
LEAN
cat >>main.swift <<'SWIFT'
let s = "é😀"
print(s.unicodeScalars.count)
print(s.utf8.count)
let xs = [1,2,3]
for i in [-1,0,2,3] { print(xs.indices.contains(i) ? String(xs[i]) : "error") }
for d: Double in [0.0, -0.0, 1.5, -1.5] { print((-d).bitPattern) }
for fl: Float in [0.0, -0.0, 1.5, -1.5] { print((-fl).bitPattern) }
SWIFT
swiftc main.swift -o model
./model >swift.out
lean --run Main.lean >lean.out || { cat lean.out; exit 1; }
diff -u swift.out lean.out

mkdir -p "$work/verify/lean/Proofs"
cd "$work/verify"
echo '[embed.swift]' >leanfran.toml
cat >main.swift <<'SWIFT'
import Leanfran

Leanfran.lean("facts", #"""
@[noinline] def coalAnd (a : Option Bool) (c : Bool) : Bool := (a.getD true) && c
@[noinline] def coalEq (a : Option Int) : Bool := (a.getD 0) == 1
@[noinline] def coalChain (a b : Option Int) (c : Int) : Int := a.getD (b.getD c)
@[noinline] def negDouble (x : Float) : Float := -x
@[noinline] def negZero (flag : Bool) : Float := if flag then -(0.0 : Float) else -(0.0 : Float)
def runCoalAnd (a : Option Bool) (c : Bool) : Bool := coalAnd a c
def runCoalEq (a : Option Int) : Bool := coalEq a
def runCoalChain (a b : Option Int) (c : Int) : Int := coalChain a b c
def runNegDouble (x : Float) : UInt64 := (negDouble x).toBits
def runNegZero (flag : Bool) : UInt64 := (negZero flag).toBits
"""#)

public enum ModelOps {
  // leanfran:model refines=facts.coalAnd
  public static func coalAnd(_ a: Bool?, _ c: Bool) -> Bool {
    a ?? true && c
  }

  // leanfran:model refines=facts.coalEq
  public static func coalEq(_ a: Int?) -> Bool {
    a ?? 0 == 1
  }

  // leanfran:model refines=facts.coalChain
  public static func coalChain(_ a: Int?, _ b: Int?, _ c: Int) -> Int {
    a ?? b ?? c
  }

  // leanfran:model refines=facts.negDouble
  public static func negDouble(_ x: Double) -> Double {
    -x
  }

  // leanfran:model refines=facts.negZero
  public static func negZero(_ flag: Bool) -> Double {
    flag ? -0.0 : -0.0
  }
}

let signBit: UInt64 = 0x8000_0000_0000_0000
let zero = 0.0
precondition(ModelOps.negDouble(zero).bitPattern == signBit)
precondition(ModelOps.negZero(true).bitPattern == signBit)
let specNegDouble = try Facts._spec_negDouble(zero)
let specNegZero = try Facts._spec_negZero(true)
let runNegDouble = try Facts.runNegDouble(zero)
let runNegZero = try Facts.runNegZero(true)
let ca1 = try Facts.runCoalAnd(true, false)
let ca2 = try Facts.runCoalAnd(nil, true)
let ce1 = try Facts.runCoalEq(nil)
let ce2 = try Facts.runCoalEq(1)
let cc1 = try Facts.runCoalChain(nil, 2, 3)
let cc2 = try Facts.runCoalChain(nil, nil, 3)
precondition(specNegDouble.bitPattern == signBit)
precondition(specNegZero.bitPattern == signBit)
precondition(runNegDouble == signBit)
precondition(runNegZero == signBit)
precondition(ca1 == false && ca2 == true)
precondition(ce1 == false && ce2 == true)
precondition(cc1 == 2 && cc2 == 3)
SWIFT
cat >lean/Proofs/ModelOps.lean <<'LEAN'
import LeanSwiftModels

namespace LeanSwiftModel

theorem ModelOps.coalAnd.proof.refines : ModelOps.coalAnd.obligation.refines := by
  intro a c; rcases a with _ | ⟨_ | _⟩ <;> cases c <;> rfl

theorem ModelOps.coalEq.proof.refines : ModelOps.coalEq.obligation.refines := by
  intro a; cases a <;> rfl

theorem ModelOps.coalChain.proof.refines : ModelOps.coalChain.obligation.refines := by
  intro a b c; cases a <;> cases b <;> rfl

theorem ModelOps.negDouble.proof.refines : ModelOps.negDouble.obligation.refines := by
  intro x; rfl

theorem ModelOps.negZero.proof.refines : ModelOps.negZero.obligation.refines := by
  intro flag; cases flag <;> rfl

end LeanSwiftModel
LEAN
"$leanfran" --lang swift check --require proved
swift_lib="$root/langs/Swift/test-out/block"
mkdir -p "$swift_lib"
if [[ ! -f $swift_lib/libLeanfran.a ]] || find "$root/langs/Swift/Sources/Leanfran" -newer "$swift_lib/libLeanfran.a" -print -quit | grep -q .; then
  swiftc -swift-version 6 -emit-library -static -emit-module -module-name Leanfran \
    -emit-module-path "$swift_lib/Leanfran.swiftmodule" "$root"/langs/Swift/Sources/Leanfran/{,RT/}*.swift \
    -o "$swift_lib/libLeanfran.a"
fi
swiftc -swift-version 6 -warnings-as-errors -I "$swift_lib" -L "$swift_lib" -lLeanfran \
  "$PWD/main.swift" "$PWD/_Lean/Facts.swift" -o verify-app
./verify-app
