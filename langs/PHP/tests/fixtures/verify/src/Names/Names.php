<?php

declare(strict_types=1);

namespace App\Names;

use App\Kinds;
use Conao3\Leanfran\Model;

/** Names that the Lean names of the translation must not name. */
final class Names
{
    #[Model(spec: Kinds::class)]
    public static function min(int $a): int
    {
        return $a;
    }

    #[Model(spec: Kinds::class)]
    public static function names(bool $true, ?int $none, int $Php, int $min, int $Int): int
    {
        $decide = $true === true && $none === null;
        $some = \min($Php, $min) + self::min($Int);
        return $decide ? $some + Php::add(2, 1) : $some;
    }
}
