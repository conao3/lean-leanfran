<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Model;

#[Model(refines: 'named', spec: Spec::class)]
function named(int $n): int
{
    return $n;
}
