<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Model;

final class Lost
{
    #[Model(refines: 'lost', spec: Spec::class)]
    private static function lost(int $n): int
    {
        return $n;
    }

    public static function direct(int $n): int
    {
        return self::lost($n);
    }

    /** @param array<mixed> $arguments */
    public static function __callStatic(string $name, array $arguments): never
    {
        throw new \LogicException("Unexpected magic call: $name");
    }

    #[Model(refines: 'keepFloat', spec: Spec::class)]
    protected static function keep_float(float $x): float
    {
        return $x;
    }
}
