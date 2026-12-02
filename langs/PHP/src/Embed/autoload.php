<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Embed;

spl_autoload_register(static function (string $class): void {
    if (str_ends_with($class, '\\Functions')) {
        Stale::missing($class);
    }
});
