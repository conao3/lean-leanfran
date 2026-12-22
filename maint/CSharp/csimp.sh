# Sourced by maint/test-csimp.sh in a fresh directory.
source "$root/maint/block-project.sh"
sed -i.bak 's|<TargetFramework>|<DefineConstants>$(DefineConstants);FAST</DefineConstants>&|' app.csproj
rm app.csproj.bak
cat >Program.cs <<'CS'
using System;
using System.Collections.Generic;
using System.Numerics;
using Leanfran;

Lean.Block("facts", """
    @[noinline] def next (x : Int32) : Int32 := x + 1
    def nextTwice (x : Int32) : Int32 := next (next x)
    @[noinline] def sumTo (n : Nat) : Int32 :=
      let x := Int32.ofNat n
      (x * (x + 1)) >>> 1
    def thrice (n : Nat) : Int32 := sumTo n * 3
    @[noinline] def firstOr (xs : Array Int) (d : Option Int) : Int := (xs[0]?).getD (d.getD 0)
    def firstTwice (xs : Array Int) (d : Option Int) : Int := firstOr xs d + firstOr xs d
    @[noinline] def half (n : Nat) : Nat := n / 2
    def quarter (n : Nat) : Nat := half (half n)
    @[noinline] def label (s : String) : String := s
    def labels (s : String) : String := label s ++ label s
    @[noinline] def nested (x : Option (Array Int32)) : Option (Array Int32) := x
    def nestedTwice (x : Option (Array Int32)) : Option (Array Int32) := nested (nested x)
    """);

var some = LeanOption.Some<LeanInt>(9);
Console.WriteLine($"next {Facts.NextTwice(5)} {Facts.NextTwice(int.MaxValue)} {Facts.Next___leanfran__spec([5])}");
Console.WriteLine($"sumTo {Facts.Thrice(10)} {Facts.Thrice(4294967306)} {Facts.SumTo___leanfran__spec([10])}");
Console.WriteLine($"first {Facts.FirstTwice([7], default)} {Facts.FirstTwice([], some)} {Facts.FirstTwice([], default)}");
Console.WriteLine($"label {Facts.Labels("é😀")}");
Console.WriteLine($"nested {Facts.NestedTwice(LeanOption.Some<IReadOnlyList<int>>([1, 2]))} {Facts.NestedTwice(default)}");
try { Console.WriteLine($"half {Facts.Quarter(9)}"); }
catch (ValidationException e) { Console.WriteLine($"half {e.Message}"); }
CS
cat >Host.cs <<'CS'
using System.Collections.Generic;
using System.Numerics;
using Leanfran;

namespace App;

public static partial class Host
{
    [LeanModel(Refines = "facts.next")]
    public static int Next(int x) => x + 1;

    [LeanModel(Refines = "facts.sumTo")]
    public static int SumTo([LeanNatural] int n) => n * (n + 1) >> 1;

    [LeanModel(Refines = "facts.firstOr")]
    public static BigInteger FirstOr(BigInteger[] xs, LeanOption<BigInteger> d)
    {
        foreach (BigInteger x in xs) return x;
        return d.HasValue ? d.Value : 0;
    }

    [LeanModel(Refines = "facts.half")]
    public static BigInteger Half([LeanNatural] BigInteger n) => n / 2;

    [LeanModel(Refines = "facts.label")]
    public static string Label(string s) => s;

    [LeanModel(Refines = "facts.nested")]
    public static LeanOption<int[]> Nested(LeanOption<int[]> x) => x;
}

#if FAST
public static class Symbols;
#endif
// Host has another part in some builds.
#if SLOW
public static partial class Host { public static int Next(long x) => 0; }
#endif
CS
cat >lean/Proofs/Host.lean <<'LEAN'
import LeanCSharpModels
namespace LeanCSharpModel.App.Host
theorem Next.proof.refines : Next.obligation.refines := by intro x; rfl
theorem SumTo.proof.refines : SumTo.obligation.refines := by
  intro n
  simp only [SumTo, sumTo, CSharp.shr]
  rfl
theorem Half.proof.refines : Half.obligation.refines := by
  intro n
  rfl
theorem Label.proof.refines : Label.obligation.refines := by intro s; rfl
theorem Nested.proof.refines : Nested.obligation.refines := by intro x; rfl
end LeanCSharpModel.App.Host
LEAN
artifacts="$PWD/.artifacts"
run() {
    dotnet build app.csproj -c Release --artifacts-path "$artifacts" --disable-build-servers -v quiet "$@" >out 2>err || fail 'the build'
    dotnet "$artifacts/bin/app/release/app.dll" >rows 2>err || fail 'the program'
}
same() {
    diff -u - rows >&2 || fail "$1"
}
lean_rows='next 7 -2147483647 6
sumTo 165 165 55
first 14 18 0
label é😀é😀
nested Some([1, 2]) None
half 2'
expect 0 sync
if grep -q 'global::App.Host' _Lean/Facts.g.cs; then fail 'an unproved replacement'; fi
expect 1 check --require proved
grep -Fxq 'App.Host.FirstOr [refines]: missing' out || fail 'the function without a proof'
if grep -q 'global::App.Host.FirstOr' _Lean/Facts.g.cs; then fail 'a replacement without a proof'; fi
cat >>lean/Proofs/Host.lean <<'LEAN'
theorem LeanCSharpModel.App.Host.FirstOr.proof.refines : LeanCSharpModel.App.Host.FirstOr.obligation.refines := by
  intro xs d
  rcases xs with ⟨xs⟩
  cases xs <;> cases d <;>
    simp [LeanCSharpModel.App.Host.FirstOr, firstOr, CSharp.value, CSharp.Fixed.read, pure, Except.pure, bind, Except.bind]
LEAN
expect 0 check --require proved
for name in Next SumTo FirstOr Half Label Nested; do
    grep -Fq "method = global::App.Host.$name;" _Lean/Facts.g.cs || fail "no replacement by $name"
done
run
same 'the replaced functions' <<<"$lean_rows"

# Only the methods change after the generation. The callers get the new results, and the Lean definitions compute the
# numbers outside of the type of a parameter. The conversion of a negative number to a Nat fails.
sed -i.bak 's/x + 1;/x + 1001;/; s/n \* (n + 1) >> 1;/(n * (n + 1) >> 1) + 1000;/; s/return x;/return x + 1000;/; s|=> n / 2;|=> -n;|' Host.cs
run
same 'the changed methods' <<'ROWS'
next 2007 -2147481647 6
sumTo 3165 165 55
first 2014 18 0
label é😀é😀
nested Some([1, 2]) None
half expected a natural number
ROWS

# A build with other settings than those of the proof uses the Lean definitions.
for setting in -p:CheckForOverflowUnderflow=true '-p:DefineConstants="FAST;SLOW"' '-p:DefineConstants=NONE'; do
    # The build does not compile again when only a setting changes.
    rm -rf "$artifacts/obj/app"
    run "$setting"
    same "the build with $setting" <<<"$lean_rows"
done
rm -rf "$artifacts/obj/app"
mv Host.cs.bak Host.cs
expect 0 status --require proved

# A sync after a change drops the replacement.
sed -i.bak 's/x + 1;/1 + x;/' Host.cs
expect 1 status
grep -Fxq 'App.Host.Next [refines]: stale' out || fail 'the changed method'
expect 0 sync
if grep -q 'global::App.Host.Next' _Lean/Facts.g.cs; then fail 'a stale replacement'; fi
grep -Fq 'method = global::App.Host.Half;' _Lean/Facts.g.cs || fail 'the replacement by an unchanged method'
run
same 'the program without the replacement' <<<"$lean_rows"
mv Host.cs.bak Host.cs

# An overload in another part of the class makes the method ambiguous: its proof holds again, but nothing calls it.
printf 'namespace App;\n\npublic static partial class Host\n{\n    public static int Next(short x) => 0;\n}\n' >Other.cs
expect 1 status
grep -Fxq 'App.Host.Next [refines]: stale' out || fail 'the method with a new overload'
expect 0 check --require proved
if grep -q 'global::App.Host.Next' _Lean/Facts.g.cs; then fail 'a replacement by an overloaded method'; fi
run
same 'the program with an overload' <<<"$lean_rows"
echo 'test-csimp.sh: csharp passed'
exit 0
