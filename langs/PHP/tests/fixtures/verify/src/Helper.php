<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Model;

final class Helper
{
    #[Model(spec: Calc::class)]
    private static function hidden(int $x): int
    {
        return $x;
    }

    /** @param array<mixed> $arguments */
    public static function __callStatic(string $name, array $arguments): int
    {
        return 99;
    }
}
