# Sourced by maint/test-csimp.sh in a fresh directory.
source "$root/maint/block-project.sh"
sample="$root/langs/Swift/samples/verified-clamp"
cp "$sample/Sources/Example/main.swift" .
cp "$sample/lean/Proofs/Pricing.lean" lean/Proofs/
expect 0 sync
if grep -q 'Pricing.clamp' _Lean/Facts.swift; then fail 'unproved replacement'; fi
expect 0 check --require proved
grep -Fq 'let host = Pricing.clamp' _Lean/Facts.swift || fail 'missing proved replacement'
# Alter only the host after generation. Its caller changes, its original and out-of-range inputs do not.
sed '/    return x$/s/return x/return x + 42/; /let value = try/,$d' main.swift >main.swift.new
mv main.swift.new main.swift
cat >>main.swift <<'SWIFT'
let replaced = try Facts.twice(5)
let original = try Facts._spec_twice(5)
let huge = try Facts.twice(LeanInt("9223372036854775808")!)
precondition(replaced == 94 && original == 10 && huge == 200)
SWIFT
lib=$swift_lib
swiftc -swift-version 6 -I "$lib" -L "$lib" -lLeanfran "$PWD/main.swift" "$PWD/_Lean/Facts.swift" -o app
./app
expect 1 status
grep -Fxq 'Pricing.clamp [refines]: stale' out || fail 'changed Swift host'
expect 0 sync
if grep -q 'Pricing.clamp' _Lean/Facts.swift; then fail 'stale replacement'; fi
# A top-level function can share a name with its generated method.
cat >main.swift <<'SWIFT'
import Leanfran
Leanfran.lean("facts", #"""
def same (xs : Array Int) := xs
"""#)
// leanfran:model refines=facts.same
public func same(_ xs: [Int]) -> [Int] { xs }
let result = try Facts.same([3])
let large = LeanInt("9223372036854775808")!
let fallback = try Facts.same([large])
precondition(result == [3] && fallback == [large])
SWIFT
cat >lean/Proofs/Pricing.lean <<'LEAN'
import LeanSwiftModels
theorem LeanSwiftModel.same.proof.refines : LeanSwiftModel.same.obligation.refines := by intro xs; rfl
LEAN
expect 0 check --require proved
grep -Fq '= same' _Lean/Facts.swift || fail 'missing top-level replacement'
swiftc -swift-version 6 -warnings-as-errors -I "$lib" -L "$lib" -lLeanfran "$PWD/main.swift" "$PWD/_Lean/Facts.swift" -o app
./app
echo 'test-csimp.sh: swift passed'
exit 0
