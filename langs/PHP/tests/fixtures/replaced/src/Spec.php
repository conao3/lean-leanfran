<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Lean;
use Conao3\Leanfran\Model;

#[Lean(<<<'LEAN'
    @[noinline] def cap (n : Int) : Int := min n 10
    @[noinline] def floor (n : Int) : Int := max n 0
    @[noinline] def same (n : Int) : Int := if n = 7 then 7 else n
    @[noinline] def other (n : Int) : Int := if n = 8 then 8 else n
    @[noinline] def named (n : Int) : Int := if n = 9 then 9 else n
    @[noinline] def lost (n : Int) : Int := if n = 5 then 5 else n
    @[noinline] def keepFloat (x : Float) : Float := x
    @[noinline] def ofOption (n : Option Int) : Int := n.getD 3
    @[noinline] def nested (n : Option (Option Int)) : Option Int := n.getD none
    @[noinline] def positiveOr (n : Int) : Int := max n 1
    @[noinline] def boxed (b : LeanPhpModels.App.Box) : Int := b.value
    @[noinline] def firsts (xs : List Int) : List Int := xs.take 1
    @[noinline] def positive (n : Int) : Bool := decide (n > 0)

    structure Small where
      value : Int
      small : cap value = value

    def capTwice (n : Int) : Int := cap (cap n)
    def floorTwice (n : Int) : Int := floor (floor n)
    def sameTwice (n : Int) : Int := same (same n)
    def otherTwice (n : Int) : Int := other (other n)
    def namedTwice (n : Int) : Int := named (named n)
    def lostTwice (n : Int) : Int := lost (lost n)
    def floatTwice (x : Float) : Float := keepFloat (keepFloat x)
    def ofOptionTwice (n : Option Int) : Int := ofOption n + ofOption none
    def nestedTwice (n : Int) : Option Int × Option Int := (nested (some (some n)), nested none)
    def positiveOrTwice (n : Int) : Int := positiveOr (positiveOr n)
    def boxedTwice (n : Int) : Int := boxed ⟨n⟩ + boxed ⟨n⟩
    def smallValue (s : Small) : Int := s.value
    def allPositive (ns : List Int) : Bool := ns.all positive
    def swapped (p : Pt) : Pt × Color := (swap p, opposite .Red)
    def sumCap (n : Int) : Int := cap (sumTo n)
    LEAN, uses: [Calc::class], models: [Box::class])]
final class Spec
{
    use Spec\Functions;

    #[Model(refines: 'cap')]
    private static function cap_private(int $n): int
    {
        return min($n, 10);
    }

    #[Model(refines: 'floor')]
    protected static function floor_protected(int $n): int
    {
        return max($n, 0);
    }

    #[Model(refines: 'same')]
    public static function same(int $n): int
    {
        return $n;
    }

    #[Model(refines: 'positive')]
    public static function is_positive(int $n): bool
    {
        return $n > 0;
    }

    /**
     * @param list<int> $xs
     * @return list<int>
     */
    #[Model(refines: 'firsts')]
    private static function first_list(array $xs): array
    {
        if (count($xs) === 0) {
            return [];
        }
        return [$xs[0]];
    }
}
