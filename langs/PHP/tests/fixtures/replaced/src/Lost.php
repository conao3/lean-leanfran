<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Model;

final class Lost
{
    #[Model(refines: 'lost', spec: Spec::class)]
    public static function lost(int $n): int
    {
        return $n;
    }
}
