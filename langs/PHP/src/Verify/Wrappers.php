<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

use Conao3\Leanfran\Embed\Block;
use ReflectionClass;
use ReflectionMethod;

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
}
