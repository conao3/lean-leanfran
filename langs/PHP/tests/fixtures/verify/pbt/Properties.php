<?php

declare(strict_types=1);

namespace App;

use App\Calc\Bounds;
use Conao3\Leanfran\Model;

final class Properties
{
    /** @var list<array<mixed>> */
    public static array $observed = [];

    #[Model(spec: Calc::class, refines: 'clampSpec', requires: 'ordered')]
    public static function offByOne(int $x, int $lo, int $hi): int
    {
        if ($x >= $hi) {
            return $hi - 1;
        }
        return max($x, $lo);
    }

    #[Model(spec: Calc::class, refines: 'clampSpec', requires: 'ordered')]
    public static function late(int $x, int $lo, int $hi): int
    {
        self::$observed[] = [$x, $lo, $hi];
        $late = count(self::$observed) > 20 && $x > $hi;
        return $late ? $hi - 1 : max($lo, min($hi, $x));
    }

    #[Model(spec: Calc::class, refines: 'idSpec', requires: 'impossible')]
    public static function rejected(int $value): int
    {
        throw new \LogicException("Rejected input reached the implementation: $value");
    }

    /**
     * @param list<int> $list
     * @param array{0: int, 1: string} $tuple
     */
    #[Model(spec: Calc::class, refines: 'Recording.sameBounds')]
    public static function record(
        int $i,
        bool $bool,
        string $text,
        float $float,
        ?int $option,
        array $list,
        array $tuple,
        Color $color,
        Box $box,
        Bounds $bounds,
    ): Bounds {
        self::$observed[] = [
            $i,
            $bool,
            $text,
            var_export($float, true),
            $option,
            $list,
            $tuple,
            $color,
            $box->value,
            (string) $bounds->lo,
            (string) $bounds->hi,
        ];
        return new Bounds($bounds->lo, $bounds->hi);
    }

    #[Model(spec: Calc::class, refines: 'addSpec')]
    public static function uncheckedAdd(int $a, int $b): int
    {
        return $a + $b;
    }

    #[Model(spec: Calc::class, refines: 'nextSpec', requires: 'even')]
    public static function refinesWrong(int $x): int
    {
        return $x > 100 ? $x : $x + 1;
    }

    #[Model(spec: Calc::class, requires: 'even', ensures: ['at_least' => 'atLeast'])]
    public static function ensuresWrong(int $x): int
    {
        return $x > 100 ? $x - 1 : $x;
    }

    #[Model(spec: Calc::class, refines: 'nextSpec', requires: 'even')]
    public static function throwsAbove(int $x): int
    {
        return $x > 100 ? throw new \DomainException('too big') : $x + 1;
    }

    #[Model(spec: Calc::class, ensures: ['positive' => 'positive', 'at_least' => 'atLeast'])]
    public static function twoEnsures(int $x): int
    {
        return $x > 100 ? -1 : max(1, $x);
    }

    #[Model(spec: Calc::class, refines: 'unfinished', requires: 'even')]
    public static function specPanics(int $x): int
    {
        return $x + 1;
    }

    #[Model(spec: Calc::class, refines: 'basicBytes')]
    public static function bytes(string $s): int
    {
        return strlen($s);
    }

    #[Model(spec: Calc::class, refines: 'floatId')]
    public static function notANumber(float $x): float
    {
        return is_nan($x) ? 0.0 : $x;
    }

    #[Model(spec: Calc::class, refines: 'floatId')]
    public static function infinite(float $x): float
    {
        return is_infinite($x) ? 0.0 : $x;
    }

    #[Model(spec: Calc::class, refines: 'floatId')]
    public static function negativeZero(float $x): float
    {
        return $x + 0.0;
    }

    #[Model(spec: Calc::class, refines: 'floatId')]
    public static function identity(float $x): float
    {
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'wholeSpec')]
    public static function throughFloat(int $n): int
    {
        return abs($n) < (2 ** 60) ? (int) (float) $n : $n;
    }

    #[Model(spec: Calc::class, refines: 'lowSpec')]
    public static function low(Bounds $bounds): int
    {
        return $bounds->lo;
    }

    #[Model(spec: Calc::class, refines: 'sameValue')]
    public static function sameBoxes(Box $a, Box $b): bool
    {
        return $a === $b;
    }

    /** @param list<int> $xs */
    #[Model(spec: Calc::class, refines: 'pairsSpec')]
    public static function distinct(array $xs): int
    {
        return count(array_unique($xs));
    }

    /** @param list<int> $xs */
    #[Model(spec: Calc::class, refines: 'firstOf')]
    public static function emptyList(array $xs): int
    {
        return $xs[0] ?? 0;
    }

    /**
     * @param list<int> $list
     * @param array{0: int, 1: string} $tuple
     */
    #[Model(spec: Calc::class, refines: 'Recording.sameBounds')]
    public static function wrongRecord(
        int $i,
        bool $bool,
        string $text,
        float $float,
        ?int $option,
        array $list,
        array $tuple,
        Color $color,
        Box $box,
        Bounds $bounds,
    ): Bounds {
        $wrong =
            $bool
            && $text !== ''
            && $float > 2.5
            && $option !== null
            && count($list) > 1
            && $tuple[0] < -7
            && $color === Color::Blue
            && $box->value > 30
            && $bounds->hi > 5;
        return new Bounds($bounds->lo, $wrong ? $bounds->hi + 1 : $bounds->hi);
    }

    #[Model(spec: Calc::class, ensures: ['in_range' => 'inRange'])]
    public static function badPostcondition(int $x, int $lo, int $hi): int
    {
        return 1;
    }

    #[Model(spec: Calc::class, ensures: ['in_range' => 'inRange'])]
    public static function throwing(int $x, int $lo, int $hi): int
    {
        throw new \DomainException('example failure');
    }
}
