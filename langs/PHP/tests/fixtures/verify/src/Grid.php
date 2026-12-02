<?php

declare(strict_types=1);

namespace App;

use App\Kinds\Limited;
use App\Kinds\Shade;
use App\Kinds\Wide;
use App\Kinds\Words;
use Conao3\Leanfran\Model;

/** The operations that tests/Verify/operations.php compares with their models. */
final class Grid
{
    #[Model(spec: Kinds::class)]
    public static function intAdd(int $a, int $b): int
    {
        return $a + $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intSub(int $a, int $b): int
    {
        return $a - $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intMul(int $a, int $b): int
    {
        return $a * $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intNeg(int $a): int
    {
        return -$a;
    }

    #[Model(spec: Kinds::class)]
    public static function intAbs(int $a): int
    {
        return abs($a);
    }

    #[Model(spec: Kinds::class)]
    public static function intDiv(int $a, int $b): int
    {
        return intdiv($a, $b);
    }

    #[Model(spec: Kinds::class)]
    public static function intMod(int $a, int $b): int
    {
        return $a % $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intMin(int $a, int $b): int
    {
        return min($a, $b);
    }

    #[Model(spec: Kinds::class)]
    public static function intMax(int $a, int $b): int
    {
        return \max($a, $b);
    }

    #[Model(spec: Kinds::class)]
    public static function intEqual(int $a, int $b): bool
    {
        return $a === $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intUnequal(int $a, int $b): bool
    {
        return $a !== $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intLess(int $a, int $b): bool
    {
        return $a < $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intAtMost(int $a, int $b): bool
    {
        return $a <= $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intGreater(int $a, int $b): bool
    {
        return $a > $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intAtLeast(int $a, int $b): bool
    {
        return $a >= $b;
    }

    #[Model(spec: Kinds::class)]
    public static function intSteps(int $a): int
    {
        $a++;
        --$a;
        $a += 2;
        $a -= 1;
        $a *= 3;
        return $a;
    }

    #[Model(spec: Kinds::class)]
    public static function intLimits(int $a): int
    {
        return match ($a) {
            PHP_INT_MIN => \PHP_INT_MAX,
            0x7FFF_FFFF, 0b10 => 0o17,
            default => -1,
        };
    }

    #[Model(spec: Kinds::class)]
    public static function widenReturn(int $a): float
    {
        return $a;
    }

    #[Model(spec: Kinds::class)]
    public static function widenBranches(int $a, float $b): float
    {
        return (
            $a < 0
                ? $a
                : match ($a) {
                    0 => $b,
                    default => $a,
                }
        );
    }

    #[Model(spec: Kinds::class)]
    public static function widenArgument(int $a): float
    {
        return self::floatNeg($a);
    }

    #[Model(spec: Kinds::class)]
    public static function widenProperty(int $a): float
    {
        return new Real($a, [], null)->x;
    }

    #[Model(spec: Kinds::class)]
    public static function floatAdd(float $a, float $b): float
    {
        return $a + $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatSub(float $a, float $b): float
    {
        $a -= $b;
        return $a;
    }

    #[Model(spec: Kinds::class)]
    public static function floatMul(float $a, float $b): float
    {
        return $a * $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatDiv(float $a, float $b): float
    {
        return $a / $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatNeg(float $a): float
    {
        return -$a;
    }

    #[Model(spec: Kinds::class)]
    public static function floatAbs(float $a): float
    {
        return abs($a);
    }

    #[Model(spec: Kinds::class)]
    public static function floatEqual(float $a, float $b): bool
    {
        return $a === $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatUnequal(float $a, float $b): bool
    {
        return $a !== $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatLess(float $a, float $b): bool
    {
        return $a < $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatAtMost(float $a, float $b): bool
    {
        return $a <= $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatGreater(float $a, float $b): bool
    {
        return $a > $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatAtLeast(float $a, float $b): bool
    {
        return $a >= $b;
    }

    #[Model(spec: Kinds::class)]
    public static function floatMatch(float $a): float
    {
        return match ($a) {
            0.0 => -0.0,
            5e-324, .5 => 1_0.25e-3,
            1.7976931348623157e308 => -9223372036854775808,
            default => 18446744073709551615,
        };
    }

    #[Model(spec: Kinds::class)]
    public static function boolLogic(bool $a, bool $b): bool
    {
        return !($a && $b) || $a === $b && $b;
    }

    #[Model(spec: Kinds::class)]
    public static function boolOrder(bool $a, bool $b): int
    {
        return ($a < $b ? 1 : 0) + ($a <= $b ? 2 : 0) + ($a > $b ? 4 : 0) + ($a >= $b ? 8 : 0) + ($a !== $b ? 16 : 0);
    }

    #[Model(spec: Kinds::class)]
    public static function boolElse(bool $a, bool $b): bool
    {
        return $a ?: $b;
    }

    #[Model(spec: Kinds::class)]
    public static function shortCircuit(int $a, int $b): bool
    {
        return $a !== 0 && intdiv($b, $a) === 1 || $b === 1 || ($b % $a) === 2;
    }

    #[Model(spec: Kinds::class)]
    public static function lazyBranches(int $a, int $b): int
    {
        return (
            $a === 0
                ? $b
                : match (true) {
                    $b === 0 => intdiv(1, $b),
                    intdiv($a, $b) === 1 => 1,
                    ($b % $a) === 1 => intdiv($b, $a),
                }
        );
    }

    #[Model(spec: Kinds::class)]
    public static function firstError(int $a, int $b): int
    {
        [$x, $y] = [intdiv(1, $a), PHP_INT_MIN % $b];
        return $x + intdiv(PHP_INT_MIN, $b) + ($y < 0 ? throw new \DomainException('negative', 3, null) : $y);
    }

    /** @param list<int> $xs */
    #[Model(spec: Kinds::class)]
    public static function listIndex(array $xs, int $i): int
    {
        return $xs[$i];
    }

    /** @param list<int> $xs */
    #[Model(spec: Kinds::class)]
    public static function listCount(array $xs): int
    {
        return count($xs);
    }

    /** @param list<int> $xs */
    #[Model(spec: Kinds::class)]
    public static function listKeys(array $xs): int
    {
        $at = -1;
        foreach ($xs as $i => $x) {
            $at = $i;
        }
        $x = 7;
        foreach ($xs as $x => $x) {
            continue;
        }
        return ($at * 10) + $x;
    }

    /**
     * @param list<int> $xs
     * @return list<int>
     */
    #[Model(spec: Kinds::class)]
    public static function listAppend(array $xs): array
    {
        $ys = [0 => 3, 1 => -1, 2 => 4];
        foreach ($xs as $x) {
            if ($x === 0) {
                break;
            }
            $ys[] = $x;
            $xs = $ys;
        }
        $ys[] = count($xs);
        return $ys;
    }

    /** @param list<list<float>> $rows */
    #[Model(spec: Kinds::class)]
    public static function listNested(array $rows): float
    {
        $sum = 0.0;
        foreach ($rows as $i => $row) {
            foreach ($row as $x) {
                if ($x === -1.0) {
                    continue;
                }
                $sum += $x;
            }
            if ($i > 1) {
                return $sum;
            }
        }
        return $sum;
    }

    /**
     * @param array{0: int, 1: int} $p
     * @return list<int>
     */
    #[Model(spec: Kinds::class)]
    public static function pairs(array $p): array
    {
        [$a, $b] = $p;
        [$a, $b] = [$b, $a];
        [$c, $c] = [$a, $b];
        return [$a, $b, $c, $p[0], $p[1], count($p)];
    }

    #[Model(spec: Kinds::class)]
    public static function nullable(?int $a): ?int
    {
        $b = $a;
        if ($a !== null) {
            $b = null;
        }
        return $b === null ? 5 : $b;
    }

    #[Model(spec: Kinds::class)]
    public static function loops(int $n): int
    {
        $sum = 0;
        for ($i = 0, $j = 10; $sum < 100, $i < $n; $i++, $j--) {
            if (($i % 3) === 0) {
                continue;
            }
            while ($j > 8) {
                $j -= 2;
                if ($j === 7) {
                    break;
                }
            }
            $sum += $i * $j;
        }
        return $sum + $i;
    }

    #[Model(spec: Kinds::class)]
    public static function shade(Shade $a, Shade $b): int
    {
        return (
            ($a === $b ? 1 : 0)
            + ($a !== Shade::Red ? 2 : 0)
            + match ($b) {
                Shade::Red => 10,
                Shade::Red_2 => 20,
                Shade::Blue => 30,
            }
        );
    }

    #[Model(spec: Kinds::class)]
    public static function words(Words $w): int
    {
        return $w->this_;
    }

    #[Model(spec: Kinds::class)]
    public static function wideLess(Wide $w, int $a): bool
    {
        return $w->n < $a && $w->size >= $a || $w->n > $w->size;
    }

    #[Model(spec: Kinds::class)]
    public static function wideValue(Wide $w): int
    {
        return $w->n;
    }

    #[Model(spec: Kinds::class)]
    public static function wideClamp(Wide $w, int $a): int
    {
        return min(max($w->n, $a), min($w->size, 1000));
    }

    #[Model(spec: Kinds::class)]
    public static function wideSize(Wide $w): int
    {
        return -$w->size + abs($w->n) + min($w->size, 3);
    }

    #[Model(spec: Kinds::class)]
    public static function wideSum(Wide $w): int
    {
        $sum = 0;
        foreach ($w->items as $item) {
            $sum += $item;
        }
        return $w->maybe === null && $w->part === null ? $sum : $sum - 1;
    }

    #[Model(spec: Kinds::class)]
    public static function wideKept(Wide $w): bool
    {
        $n = $w->n;
        $size = $w->size;
        $copy = new Wide($n, $size, $w->items, $w->maybe, $w->real, $w->part);
        return $copy->n <= $copy->size;
    }

    #[Model(spec: Kinds::class)]
    public static function limited(int $a): int
    {
        return new Limited($a)->value;
    }

    #[Model(spec: Kinds::class)]
    public static function model(Real $r, int $i): float
    {
        return $r->n === null ? $r->x : $r->items[$i];
    }

    #[Model(spec: Kinds::class)]
    public static function texts(string $a, string $b): int
    {
        $a .= $b;
        return match ($a . $b) {
            '', "a\0" => strlen($a),
            $b => 100,
            default => $a === $b ? 200 : strlen($b . 'é'),
        };
    }
}
