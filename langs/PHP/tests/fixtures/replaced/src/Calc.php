<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Lean;
use Conao3\Leanfran\Model;

#[Lean(<<<'LEAN'
    @[noinline] def sumTo (n : Int) : Int := if n ≤ 0 then 0 else if n ≤ 1000 then n * (n + 1) / 2 else 500500
    def twice (n : Int) : Int := sumTo n + sumTo n
    @[noinline] def double (n : Int) : Int := sumTo n + sumTo n
    def quadruple (n : Int) : Int := double n + double n
    def sums (ns : List Int) : List Int := ns.map sumTo
    @[noinline] def firstOr (xs : List Int) (d : Int) : Int := xs.headD d
    def firstTwice (xs : List Int) (d : Int) : Int := firstOr xs d + firstOr xs d

    structure Pt where
      x : Int
      y : Int

    @[noinline] def swap (p : Pt) : Pt := { x := p.y, y := p.x }
    def rotate (p : Pt) : Pt × Pt := (swap p, swap (swap p))
    inductive Color where
      | Red
      | Blue

    @[noinline] def opposite (c : Color) : Color := match c with | .Red => .Blue | .Blue => .Red
    def oppositeTwice (c : Color) : Color := opposite (opposite c)
    @[noinline] def flip (p : Int × String) : String × Int := (p.2, p.1)
    def flipTwice (p : Int × String) : Int × String := let q := flip p; (q.2, q.1 ++ (flip p).1)
    @[noinline] def greet (s : String) : String := "hi " ++ s
    def greetTwice (s : String) : String := greet (greet s)
    @[noinline] def same (x : Option Int) : Option Int := x
    def sameTwice (x : Option Int) : Option Int := same (same x)
    @[noinline] def size (xs : List Int) : Nat := xs.length
    def sizeTwice (xs : List Int) : Nat := size xs + size xs
    @[noinline] def negate (b : Bool) : Bool := !b
    def negateTwice (b : Bool) : Bool := negate (negate b)
    @[noinline] def answer : Int := 42
    def answerTwice : Int := answer + answer
    LEAN)]
final class Calc
{
    use Calc\Functions;

    #[Model(refines: 'sumTo')]
    public static function sum_to(int $n): int
    {
        if ($n <= 0) {
            return 0;
        }
        if ($n <= 1000) {
            return intdiv($n * ($n + 1), 2);
        }
        return 500500;
    }

    #[Model(refines: 'double')]
    public static function double_sum(int $n): int
    {
        $sum = self::sum_to($n);
        if ($sum <= 500500 && $sum >= 0) {
            return $sum + $sum;
        }
        return 0;
    }

    /** @param list<int> $xs */
    #[Model(refines: 'firstOr')]
    public static function first_or(array $xs, int $d): int
    {
        if (count($xs) === 0) {
            return $d;
        }
        return $xs[0];
    }

    #[Model(refines: 'swap')]
    public static function swap_pt(Calc\Pt $p): Calc\Pt
    {
        return new Calc\Pt($p->y, $p->x);
    }

    #[Model(refines: 'opposite')]
    public static function other_color(Calc\Color $c): Calc\Color
    {
        return match ($c) {
            Calc\Color::Red => Calc\Color::Blue,
            Calc\Color::Blue => Calc\Color::Red,
        };
    }

    /**
     * @param array{0: int, 1: string} $p
     * @return array{0: string, 1: int}
     */
    #[Model(refines: 'flip')]
    public static function flip_pair(array $p): array
    {
        return [$p[1], $p[0]];
    }

    #[Model(refines: 'greet')]
    public static function greet_s(string $s): string
    {
        return 'hi ' . $s;
    }

    #[Model(refines: 'same')]
    public static function same_option(?int $x): ?int
    {
        return $x;
    }

    /** @param list<int> $xs */
    #[Model(refines: 'size')]
    public static function size_of(array $xs): int
    {
        return count($xs);
    }

    #[Model(refines: 'negate')]
    public static function negated(bool $b): bool
    {
        return !$b;
    }

    #[Model(refines: 'answer')]
    public static function the_answer(): int
    {
        return 42;
    }
}
