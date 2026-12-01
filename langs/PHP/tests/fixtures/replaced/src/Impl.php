<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Model;

final class Impl
{
    #[Model(refines: 'other', spec: Spec::class)]
    public static function other(int $n): int
    {
        return $n;
    }

    #[Model(refines: 'ofOption', spec: Spec::class)]
    public static function of_int(int $n): int
    {
        return $n;
    }

    #[Model(refines: 'nested', spec: Spec::class)]
    public static function of_option(?int $n): ?int
    {
        return $n;
    }

    #[Model(refines: 'positiveOr', spec: Spec::class)]
    public static function some_positive(int $n): ?int
    {
        return max($n, 1);
    }

    #[Model(refines: 'boxed', spec: Spec::class)]
    public static function boxed(Box $box): int
    {
        return $box->value;
    }
}
