<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Lean;
use Conao3\Leanfran\Model;

#[Lean(<<<'LEAN'
    def clampSpec (x lo hi : Int) : Int := max lo (min hi x)
    def ordered (_x lo hi : Int) : Bool := lo ≤ hi
    def inRange (_x lo hi : Int) (r : Int) : Bool := lo ≤ r && r ≤ hi

    def addSpec (a b : Int) : Int := a + b
    def addFits (a b : Int) : Bool := -9223372036854775808 ≤ a + b && a + b ≤ 9223372036854775807
    def idSpec (a : Int) : Int := a
    def nextSpec (a : Int) : Int := a + 1
    def nextFits (a : Int) : Bool := -9223372036854775808 ≤ a + 1 && a + 1 ≤ 9223372036854775807
    structure Bounds where
      lo : Int
      hi : Int
      valid : lo ≤ hi

    def boundsLo (b : Bounds) : Int := b.lo
    def even (x : Int) : Bool := x % 2 == 0
    def atLeast (x r : Int) : Bool := r ≥ x
    def positive (_x r : Int) : Bool := r > 0
    def unfinished (x : Int) : Int := if x > 100 then panic! "too big" else x + 1
    def firstOf (xs : List Int) : Int := xs[0]!
    def basicBytes (s : String) : Int :=
      (s.toList.map fun c => if c.toNat < 0x80 then (1 : Int) else if c.toNat < 0x800 then 2 else 3).sum
    def impossible (_ : Int) : Bool := false
    def five (_ : Int) : Int := 5
    def isOne (_ r : Int) : Bool := r == 1
    def isFilled (xs : List Int) (_ : Int) : Bool := !xs.isEmpty
    def fits (a b : Int) : Bool := b ≠ 0 && -100 ≤ a && a ≤ 100
    def quotient (_a _b r : Int) : Bool := -101 ≤ r && r ≤ 101
    def floatId (x : Float) : Float := x
    def wholeSpec (n : Int) : Int := n
    def lowSpec (b : Bounds) : Int := b.lo
    def sameValue (a b : LeanPhpModels.App.Box) : Bool := a.value == b.value
    def pairsSpec (xs : List Int) : Int := xs.length
    def Recording.sameBounds (_ : Int) (_ : Bool) (_ : String) (_ : Float) (_ : Option Int)
        (_ : List Int) (_ : Int × String) (_ : LeanPhpModels.App.Color)
        (_ : LeanPhpModels.App.Box) (bounds : Bounds) : Bounds := bounds
    LEAN, models: [Box::class, Color::class])]
final class Calc
{
    use Calc\Functions;

    #[Model(refines: 'clampSpec', requires: 'ordered', ensures: ['in_range' => 'inRange'])]
    public static function clamp(int $x, int $lo, int $hi): int
    {
        if ($x < $lo) {
            return $lo;
        }
        if ($x > $hi) {
            return $hi;
        }
        return $x;
    }

    #[Model(requires: 'fits', ensures: ['near' => 'quotient'])]
    public static function divide(int $a, int $b): int
    {
        return intdiv($a, $b) + 1;
    }

    #[Model(refines: 'addSpec', requires: 'addFits')]
    public static function add(int $a, int $b): int
    {
        return $a + $b;
    }
}
