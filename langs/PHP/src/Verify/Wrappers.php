<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

use Conao3\Leanfran\Embed\Block;
use ReflectionClass;
use ReflectionMethod;
use ReflectionNamedType;
use ReflectionType;
use ReflectionUnionType;

/** The methods of the generated trait of a block. */
final class Wrappers
{
    /**
     * Returns the methods by the names of their Lean definitions in the block.
     *
     * @param class-string $trait
     * @return array<string, ReflectionMethod>
     */
    public static function of(Block $block, string $trait): array
    {
        $prefix = preg_quote("Lean `$block->module.", '~');
        $methods = [];
        foreach (new ReflectionClass($trait)->getMethods() as $method) {
            $doc = (string) $method->getDocComment();
            if (preg_match("~^\\h*(?:/\\*\\*|\\*) $prefix(.+?) : ~m", $doc, $match) === 1) {
                $methods[$match[1]] = $method;
            }
        }
        return $methods;
    }

    /**
     * Tests whether a method takes and returns the types of a function: Lean coerces the arguments of the function to other
     * types. A `Nat` result has the type `int`.
     *
     * @param list<string> $parameters
     */
    public static function matches(ReflectionMethod $method, array $parameters, string $result): bool
    {
        $doc = (string) $method->getDocComment();
        $found = [];
        foreach ($method->getParameters() as $parameter) {
            $name = preg_quote($parameter->getName(), '~');
            $found[] = preg_match("~@param (.+) \\\${$name}\$~m", $doc, $match) === 1
                ? $match[1]
                : self::native($parameter->getType());
        }
        $returned = preg_match('~@return (.+?)(?: \*/)?$~m', $doc, $match) === 1
            ? $match[1]
            : self::native($method->getReturnType());
        return $found === $parameters && str_replace('int<0, max>', 'int', $returned) === $result;
    }

    private static function native(?ReflectionType $type): string
    {
        $types = $type instanceof ReflectionUnionType ? $type->getTypes() : [$type];
        $names = [];
        foreach ($types as $part) {
            if ($part instanceof ReflectionNamedType) {
                $names[] = ($part->isBuiltin() ? '' : '\\') . $part->getName();
                if ($part->allowsNull() && !in_array($part->getName(), ['null', 'mixed'], true)) {
                    $names[] = 'null';
                }
            }
        }
        usort($names, static fn(string $a, string $b): int => self::rank($a) <=> self::rank($b));
        return implode('|', $names);
    }

    private static function rank(string $name): int
    {
        return match ($name) {
            '\GMP' => 1,
            'null' => 2,
            default => 0,
        };
    }
}
