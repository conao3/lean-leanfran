<?php

declare(strict_types=1);

namespace App;

use App\Calc\Bounds;
use Conao3\Leanfran\Model;

final class Negative
{
    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function missing(int $x): int
    {
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function plain(int $x): int
    {
        $plain = new Plain($x);
        return $plain->value;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function mismatch(int $x): int
    {
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function withAxiom(int $x): int
    {
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function withSorry(int $x): int
    {
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'addSpec')]
    public static function unsafeAdd(int $a, int $b): int
    {
        return $a + $b;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function division(int $x): float
    {
        return $x / 2;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function looseEqual(int $x): bool
    {
        return $x == 2;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function looseNotEqual(int $x): bool
    {
        return $x != 2;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function spaceship(int $x): int
    {
        return $x <=> 2;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function reference(int &$x): int
    {
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function referenceAssign(int $x): int
    {
        $y = &$x;
        return $y;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function globalVariable(int $x): int
    {
        global $x;
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function staticVariable(int $x): int
    {
        static $stored = 0;
        return $stored + $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function setProperty(Box $x): int
    {
        $x->value = 2;
        return $x->value;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function dynamicCall(string $call): int
    {
        return $call();
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function interpolation(string $x): string
    {
        return "value $x";
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function stringIndex(string $x): string
    {
        return $x[0];
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function coalesce(?int $x): int
    {
        return $x ?? 2;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function variadic(int ...$x): int
    {
        return 0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function generator(int $x): \Generator
    {
        yield $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function output(int $x): int
    {
        echo $x;
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function input(int $x): int
    {
        return strlen((string) fread(STDIN, $x));
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function invalidUtf8(int $x): string
    {
        return "\xff";
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function sameObject(Box $x, Box $y): bool
    {
        return $x === $y;
    }

    /** @param list<int> $x
     * @param list<int> $y
     */
    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function sameList(array $x, array $y): bool
    {
        return $x === $y;
    }

    /** @param array{0: int, 1: string} $x
     * @param array{0: int, 1: string} $y
     */
    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function sameTuple(array $x, array $y): bool
    {
        return $x !== $y;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function missingArgumentType($x): int
    {
        return 0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function missingResultType(int $x)
    {
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function mixedArgument(mixed $x): int
    {
        return 0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function untypedArray(array $x): int
    {
        return 0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function unionArgument(int|string $x): int
    {
        return 0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function widenAssign(int $x): bool
    {
        $y = 0.5;
        $y = $x;
        return $y === 1.0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function widenTernary(int $x): bool
    {
        $y = $x > 0 ? 1.5 : $x;
        return $y === 1.0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function widenMatch(int $x): bool
    {
        $y = match ($x) {
            0 => 1.5,
            default => $x,
        };
        return $y === 1.0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function widenList(int $x): int
    {
        $xs = [1.5, 2.5, $x];
        return count($xs);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function widenAppend(int $x): int
    {
        $xs = [1.5];
        $xs[] = $x;
        return count($xs);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function widenGenerated(Bounds $b): float
    {
        return $b->lo;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function minFloats(float $x, float $y): float
    {
        return min($x, $y);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function maxFloats(float $x, float $y): float
    {
        return max($x, $y);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function hexFloat(int $x): float
    {
        return 0x1_0000_0000_0000_0001;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function octalFloat(int $x): float
    {
        return 0o1777777777777777777777;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function implicitNull(int $x = null): int
    {
        return 1;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function nullBranches(int $x): bool
    {
        return ($x > 0 ? null : null) === null;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function nullArms(int $x): bool
    {
        return match ($x) { default => null } === null;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function destructor(int $x): int
    {
        return new Noisy($x)->value;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function checkedConstructor(int $x): int
    {
        return new Checked($x)->value;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function privateMethod(int $x): int
    {
        return Helper::hidden($x);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function localConstant(int $x): int
    {
        return Shadow\value($x);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function localFunction(int $x): int
    {
        return Shadow\smallest($x);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function loadedFunction(int $x): int
    {
        return Shadow\length($x);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function flattened(Kinds\Longer $w): int
    {
        return $w->toWords->this_;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function rootName(int $_root_): int
    {
        return $_root_;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function spread(int $x): int
    {
        return intdiv(...[$x, 2]);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function named(int $x): int
    {
        return intdiv(num2: 2, num1: $x);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function bitwise(int $x): int
    {
        return $x << 64;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function power(int $x): int
    {
        return $x ** (-1);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function castInt(float $x): int
    {
        return (int) $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function truthy(int $x): int
    {
        return $x ? 1 : 2;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function negated(string $x): bool
    {
        return !$x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function mixedCompare(int $x): bool
    {
        return $x < 1.5;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function mixedIdentity(int $x): bool
    {
        return $x === 1.0;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function keyed(int $x): int
    {
        $xs = [1 => $x, 0 => 2, 2 => 3];
        return $xs[0];
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function setElement(int $x): int
    {
        $xs = [1, 2, 3];
        $xs[0] = $x;
        return $xs[0];
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function foreachReference(int $x): int
    {
        $xs = [1, 2, 3];
        foreach ($xs as &$y) {
            $y = $x;
        }
        return $xs[0];
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function closure(int $x): int
    {
        $f = fn(): int => $x;
        return $f();
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function caught(int $x): int
    {
        try {
            return intdiv(1, $x);
        } catch (\DivisionByZeroError) {
            return 0;
        }
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function asserted(int $x): int
    {
        assert($x > 0);
        return $x;
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function recursive(int $x): int
    {
        return $x <= 0 ? 0 : self::recursive($x - 1);
    }

    #[Model(spec: Calc::class, refines: 'idSpec')]
    public static function sorted(int $x): int
    {
        $xs = [$x, 2];
        sort($xs);
        return $xs[0];
    }

    #[Model(spec: Calc::class, ensures: ['one' => 'isOne'])]
    public static function afterOverflow(int $x): int
    {
        $y = $x + 1;
        return $y > $x ? 1 : 0;
    }

    /** @param list<int> $xs */
    #[Model(spec: Calc::class, ensures: ['filled' => 'isFilled'])]
    public static function afterUndefined(array $xs): int
    {
        return $xs[0] + 1;
    }

    #[Model(spec: Calc::class, refines: 'five')]
    public static function endless(int $x): int
    {
        while (true) {
            $x = 1;
        }
        return 5;
    }
}

namespace App\Shadow;

use App\Calc;
use Conao3\Leanfran\Model;

const PHP_INT_MAX = 3;

#[Model(spec: Calc::class)]
function value(int $x): int
{
    return PHP_INT_MAX;
}

#[Model(spec: Calc::class)]
function smallest(int $x): int
{
    return min($x, 2);
}

#[Model(spec: Calc::class)]
function length(int $x): int
{
    return count([$x, 1, 2]);
}
