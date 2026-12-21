#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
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
    for y in [0, 1, -1, 3, -3] do
      let a : α := Swift.wrap x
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
LEAN
cat >>main.swift <<'SWIFT'
let s = "é😀"
print(s.unicodeScalars.count)
print(s.utf8.count)
let xs = [1,2,3]
for i in [-1,0,2,3] { print(xs.indices.contains(i) ? String(xs[i]) : "error") }
SWIFT
swiftc main.swift -o model
./model >swift.out
lean --run Main.lean >lean.out || { cat lean.out; exit 1; }
diff -u swift.out lean.out
