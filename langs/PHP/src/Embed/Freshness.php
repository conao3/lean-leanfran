<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Embed;

use Conao3\Leanfran\Lean;
use ReflectionClass;

/** Compares the Lean blocks of the loaded classes with the blocks that their generated PHP came from. */
final class Freshness
{
    /** @var array<string, true> */
    private static array $checked = [];

    /** @var array<string, string> */
    private static array $keys = [];

    /** Compares a block with the key in its generated trait on the first call of the trait. */
    public static function check(string $class, string $key): void
    {
        if (isset(self::$checked[$class])) {
            return;
        }
        if (self::current($class) !== $key) {
            $file = class_exists($class) ? new ReflectionClass($class)->getFileName() : false;
            Stale::stop($class, $file === false ? null : $file);
        }
        self::$checked[$class] = true;
    }

    /**
     * Returns the key of a block's content and of the generator. The models are class names here: `status` and the property checks
     * compare their definitions.
     *
     * @param list<string> $imports
     * @param array<string, string> $uses The keys of the used blocks.
     * @param list<string> $models
     */
    public static function key(string $source, array $imports, array $uses, array $models): string
    {
        return hash('xxh128', serialize([Lean::GENERATOR_VERSION, $source, $imports, $uses, $models]));
    }

    private static function current(string $class): string
    {
        $name = strtolower($class);
        if (isset(self::$keys[$name])) {
            return self::$keys[$name];
        }
        self::$keys[$name] = '';
        $attribute = class_exists($class) ? new ReflectionClass($class)->getAttributes(Lean::class)[0] ?? null : null;
        if ($attribute === null) {
            return '';
        }
        $arguments = $attribute->getArguments();
        $source = $arguments['source'] ?? $arguments[0] ?? '';
        $uses = [];
        foreach (self::names($arguments['uses'] ?? $arguments[2] ?? []) as $used) {
            $key = self::current($used);
            if ($key === '' || !class_exists($used)) {
                return '';
            }
            $uses[new ReflectionClass($used)->getName()] = $key;
        }
        return self::$keys[$name] = self::key(
            is_string($source) ? str_replace(["\r\n", "\r"], "\n", $source) : '',
            str_replace('\\', '.', self::names($arguments['imports'] ?? $arguments[1] ?? [])),
            $uses,
            self::names($arguments['models'] ?? $arguments[3] ?? []),
        );
    }

    /** @return list<string> */
    private static function names(mixed $names): array
    {
        $out = [];
        foreach (is_array($names) ? $names : [] as $name) {
            $out[] = is_string($name) ? ltrim($name, '\\') : '';
        }
        return $out;
    }
}
