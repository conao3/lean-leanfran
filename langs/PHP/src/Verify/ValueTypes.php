<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

use Composer\Autoload\ClassLoader;
use Conao3\Leanfran\Embed\Files;
use Conao3\Leanfran\Embed\Project;
use PhpParser\Node;
use PhpParser\NodeFinder;
use PhpParser\PrettyPrinter\Standard;

/** Hashes the classes and enums that a modeled function names, without loading them. */
final class ValueTypes
{
    /** @var array<string, array{string, list<string>}> */
    private array $types = [];

    private readonly ?ClassLoader $loader;

    public function __construct(
        private readonly Project $project,
    ) {
        $this->loader = ClassLoader::getRegisteredLoaders()["$project->root/vendor"] ?? null;
    }

    /** Hashes the types that a function reaches, except those that its block defines. */
    public function digest(Declaration $model): string
    {
        $hashes = [];
        $this->collect($this->names($model->node, $model->namespace, $model->imports), $hashes);
        ksort($hashes, SORT_STRING);
        return hash('sha256', serialize($hashes));
    }

    /**
     * @param list<string> $names
     * @param array<string, string> $hashes
     */
    private function collect(array $names, array &$hashes): void
    {
        foreach ($names as $name) {
            $key = strtolower($name);
            if (isset($hashes[$key]) || str_starts_with($key, 'conao3\\leanfran\\')) {
                continue;
            }
            [$hash, $next] = $this->types[$key] ??= $this->type($name);
            if ($hash !== '') {
                $hashes[$key] = $hash;
                $this->collect($next, $hashes);
            }
        }
    }

    /** @return array{string, list<string>} */
    private function type(string $name): array
    {
        foreach ($this->project->blocks as $block) {
            if (str_starts_with(strtolower($name), strtolower($block->name) . '\\')) {
                return [$this->project->digest($block), []];
            }
        }
        $file = $this->loader?->findFile($name) ?? false;
        if ($file === false || Files::generated($file)) {
            return ['', []];
        }
        foreach (Discover::namespaces(Discover::parse($file, Files::read($file))) as [$namespace, $nodes]) {
            $imports = Discover::imports($nodes);
            foreach ($nodes as $node) {
                if (
                    $node instanceof Node\Stmt\ClassLike
                    && strcasecmp($node->namespacedName?->toString() ?? '', $name) === 0
                ) {
                    $shape = clone $node;
                    $shape->stmts = array_values(array_filter(
                        $node->stmts,
                        static fn(Node\Stmt $stmt): bool => (
                            !$stmt instanceof Node\Stmt\TraitUse
                            && (
                                !$stmt instanceof Node\Stmt\ClassMethod
                                || in_array($stmt->name->toLowerString(), ['__construct', '__destruct'], true)
                            )
                        ),
                    ));
                    $shape->attrGroups = [];
                    return [
                        hash('sha256', new Standard()->prettyPrint([$shape])),
                        $this->names($shape, $namespace, $imports),
                    ];
                }
            }
        }
        return ['', []];
    }

    /**
     * Lists the class names in the code and the PHPDoc of a declaration.
     *
     * @param array<string, string> $imports
     * @return list<string>
     */
    private function names(Node $root, string $namespace, array $imports): array
    {
        $names = [];
        $aliases = array_change_key_case($imports);
        foreach (new NodeFinder()->find($root, static fn(Node $_): bool => true) as $node) {
            if ($node instanceof Node\Name\FullyQualified) {
                $names[] = $node->toString();
            }
            preg_match_all('~[\w\x80-\xff\\\\]+~', $node->getDocComment()?->getText() ?? '', $words);
            foreach ($words[0] as $word) {
                $parts = explode('\\', $word, 2);
                $alias = $aliases[strtolower($parts[0])] ?? null;
                $names[] = match (true) {
                    str_starts_with($word, '\\') => substr($word, 1),
                    $alias !== null => $alias . (isset($parts[1]) ? '\\' . $parts[1] : ''),
                    default => $namespace === '' ? $word : "$namespace\\$word",
                };
            }
        }
        return array_values(array_unique($names));
    }
}
