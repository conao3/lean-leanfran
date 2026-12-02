<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Embed;

use Conao3\Leanfran\Marshal;
use Conao3\Leanfran\Runtime as L;
use Conao3\Leanfran\Schema\Desc;
use Conao3\Leanfran\ValidationError;
use ReflectionMethod;

/** Calls the PHP functions that replace Lean specifications in the generated PHP. */
final class Bridge
{
    /**
     * Returns null when the program does not have the function, or an integer of the arguments is outside the range of `int`.
     *
     * @param list<array{Desc, mixed}> $arguments
     * @return RuntimeValue|null
     */
    public static function call(string $function, array $arguments, Desc $result): mixed
    {
        $callable = self::find($function);
        if ($callable === null) {
            return null;
        }
        $values = [];
        try {
            foreach ($arguments as [$desc, $value]) {
                $values[] = $argument = Marshal::fromLean($desc, $value);
                if (!self::native($argument)) {
                    return null;
                }
            }
        } catch (ValidationError) {
            return null;
        }
        return Marshal::toLean($result, $callable(...$values), $function);
    }

    private static function find(string $function): ?callable
    {
        [$class, $method] = [...explode('::', $function), ''];
        if ($method === '') {
            return is_callable($function) ? $function : null;
        }
        if (!class_exists($class) || !method_exists($class, $method)) {
            return null;
        }
        $reflection = new ReflectionMethod($class, $method);
        if (!$reflection->isStatic()) {
            return null;
        }
        if ($reflection->isPublic() && is_callable($function)) {
            return $function;
        }
        return $reflection->getClosure();
    }

    private static function native(mixed $value): bool
    {
        return match (true) {
            $value instanceof \GMP => false,
            $value instanceof \UnitEnum => true,
            is_object($value) => self::native(get_object_vars($value)),
            is_array($value) => array_all($value, self::native(...)),
            default => true,
        };
    }
}
