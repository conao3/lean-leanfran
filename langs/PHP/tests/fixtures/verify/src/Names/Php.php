<?php

declare(strict_types=1);

namespace App\Names;

use App\Kinds;
use Conao3\Leanfran\Model;

final class Php
{
    #[Model(spec: Kinds::class)]
    public static function add(int $a, int $b): int
    {
        return $a - $b;
    }
}

#[Model(spec: Kinds::class)]
function difference(int $a): int
{
    return $a + Php::add(5, 2);
}
