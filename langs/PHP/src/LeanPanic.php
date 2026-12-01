<?php

declare(strict_types=1);

namespace Conao3\Leanfran;

use Closure;

/** A Lean panic in a specification that a property check runs. */
final class LeanPanic extends \RuntimeException
{
    private static bool $raises = false;

    /** Calls a specification whose Lean panics raise this exception instead of returning the default value. */
    public static function raising(Closure $spec, mixed ...$args): mixed
    {
        $outer = self::$raises;
        self::$raises = true;
        try {
            return $spec(...$args);
        } finally {
            self::$raises = $outer;
        }
    }

    /** Raises the panic when a property check runs the specification. */
    public static function report(string $message): void
    {
        if (self::$raises) {
            throw new self((string) preg_replace('/\APANIC at .*?:\d+:\d+: /s', '', $message));
        }
    }
}
