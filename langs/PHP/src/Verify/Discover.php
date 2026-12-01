<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

use Composer\Autoload\ClassLoader;
use Conao3\Leanfran\Embed\Files;
use Conao3\Leanfran\Embed\Project;
use Conao3\Leanfran\Embed\Scanner;
use PhpParser\Node;
use PhpParser\NodeFinder;
use PhpParser\NodeTraverser;
use PhpParser\NodeVisitor\NameResolver;
use PhpParser\ParserFactory;
use RuntimeException;

/** Finds PHP functions marked with Model without invoking their source. */
final readonly class Discover
{
    /**
     * @param array<string, Declaration> $models
     * @param array<string, true> $functions
     * @param array<string, true> $constants
     */
    private function __construct(
        public array $models,
        public array $functions,
        public array $constants,
    ) {}

    /** Reads model declarations and, for a translation, the names needed to resolve PHP's fallback to global functions and constants. */
    public static function project(Project $project, bool $names = true): self
    {
        $models = [];
        $scanned = [];
        foreach ($project->sources as $file) {
            $source = Files::read("$project->root/$file");
            $line = Scanner::modelLine($file, $source);
            if ($line === null) {
                continue;
            }
            $vendor = "$project->root/vendor";
            if (is_file("$vendor/autoload.php")) {
                require_once "$vendor/autoload.php";
            }
            $loader = ClassLoader::getRegisteredLoaders()[$vendor] ?? null;
            if (
                $loader === null
                || $loader->findFile(ParserFactory::class) === false
                || !class_exists(ParserFactory::class)
            ) {
                throw new RuntimeException(
                    "$file:$line: install the PHP model parser with composer require --dev nikic/php-parser:^5.9",
                );
            }
            $nodes = $scanned[$file] = self::parse($file, $source);
            foreach (self::namespaces($nodes) as [$namespace, $stmts]) {
                foreach (self::declarations($project, $file, $namespace, $stmts) as $model) {
                    $key = strtolower($model->name);
                    if (isset($models[$key])) {
                        throw new RuntimeException($model->where() . ": duplicate model $model->name");
                    }
                    $models[$key] = $model;
                }
            }
        }
        $functions = [];
        $constants = [];
        if ($names && $models !== []) {
            foreach ($project->sources as $file) {
                self::names(
                    $scanned[$file] ?? self::parse($file, Files::read("$project->root/$file")),
                    $functions,
                    $constants,
                );
            }
            foreach (self::others($project) as $file) {
                $source = Files::read($file);
                if (preg_match(self::hiding(), $source) !== 1) {
                    continue;
                }
                try {
                    self::names(self::parse($file, $source), $functions, $constants);
                } catch (RuntimeException) {
                    continue;
                }
            }
        }
        return new self($models, $functions, $constants);
    }

    /**
     * Finds the PHP files of the project outside the directories that hold its models.
     *
     * @return iterable<string>
     */
    private static function others(Project $project): iterable
    {
        $sources = array_fill_keys($project->sources, true);
        foreach (Files::walk($project->root) as $file) {
            if (
                str_ends_with($file, '.php')
                && !isset($sources[substr($file, strlen($project->root) + 1)])
                && !Files::generated($file)
            ) {
                yield $file;
            }
        }
    }

    private static function hiding(): string
    {
        $functions = implode('|', array_keys(Translate::BUILTINS));
        return "/\\bfunction\\s+&?\\s*(?:$functions)\\s*\\(|\\bPHP_INT_(?:MIN|MAX)\\b/i";
    }

    /**
     * Adds the functions and constants that a file defines.
     *
     * @param array<Node> $nodes
     * @param array<string, true> $functions
     * @param array<string, true> $constants
     */
    private static function names(array $nodes, array &$functions, array &$constants): void
    {
        $finder = new NodeFinder();
        foreach ($finder->findInstanceOf($nodes, Node\Stmt\Function_::class) as $function) {
            $name = $function->namespacedName ?? null;
            if ($name !== null) {
                $functions[strtolower($name->toString())] = true;
            }
        }
        foreach ($finder->findInstanceOf($nodes, Node\Const_::class) as $constant) {
            $name = $constant->namespacedName ?? null;
            if ($name !== null) {
                $constants[self::constantKey($name->toString())] = true;
            }
        }
        foreach ($finder->findInstanceOf($nodes, Node\Expr\FuncCall::class) as $call) {
            $argument = $call->args[0] ?? null;
            if (
                $call->name instanceof Node\Name
                && $call->name->toLowerString() === 'define'
                && $argument instanceof Node\Arg
                && $argument->value instanceof Node\Scalar\String_
            ) {
                $constants[self::constantKey($argument->value->value)] = true;
            }
        }
    }

    /** Tests whether the project or its autoloader defines a function. */
    public function function(string $name): bool
    {
        return isset($this->functions[strtolower($name)]) || function_exists($name);
    }

    /** Tests whether the project or its autoloader defines a constant. */
    public function constant(string $name): bool
    {
        return isset($this->constants[self::constantKey($name)]) || defined($name);
    }

    /**
     * Lists what the unqualified names in a function may name.
     *
     * @return list<string>
     */
    public function fallbacks(Declaration $model): array
    {
        if ($model->namespace === '') {
            return [];
        }
        $names = [];
        foreach (new NodeFinder()->find($model->node, static fn(Node $_): bool => true) as $node) {
            $function = $node instanceof Node\Expr\FuncCall;
            if (
                !$function && !$node instanceof Node\Expr\ConstFetch
                || !$node->name instanceof Node\Name
                || !$node->name->isUnqualified()
            ) {
                continue;
            }
            $name = $node->name->toString();
            $local = "$model->namespace\\$name";
            $found = $function
                ? [$this->function($local), $this->function($name), isset($this->models[strtolower($name)])]
                : [$this->constant($local)];
            $names[$name . ($function ? '()' : '')] = $found;
        }
        ksort($names, SORT_STRING);
        return array_map(
            static fn(string $name, array $found): string => $name . ' ' . implode(' ', array_map(intval(...), $found)),
            array_keys($names),
            $names,
        );
    }

    private static function constantKey(string $name): string
    {
        $at = strrpos($name, '\\');
        return $at === false ? $name : strtolower(substr($name, 0, $at)) . substr($name, $at);
    }

    /** @return array<Node> */
    public static function parse(string $file, string $source): array
    {
        try {
            $nodes = new ParserFactory()
                ->createForHostVersion()
                ->parse($source) ?? [];
            return new NodeTraverser(new NameResolver())->traverse($nodes);
        } catch (\PhpParser\Error $error) {
            throw new RuntimeException("$file:{$error->getStartLine()}: {$error->getRawMessage()}", previous: $error);
        }
    }

    /**
     * Splits a file into its namespaces.
     *
     * @param array<Node> $nodes
     * @return list<array{string, array<Node>}>
     */
    public static function namespaces(array $nodes): array
    {
        $namespaces = [];
        foreach ($nodes as $node) {
            if ($node instanceof Node\Stmt\Namespace_) {
                $namespaces[] = [$node->name?->toString() ?? '', $node->stmts];
            }
        }
        return $namespaces === [] ? [['', $nodes]] : $namespaces;
    }

    /**
     * Reads the aliases of class, function and constant imports.
     *
     * @param array<Node> $nodes
     * @return array<string, string>
     */
    public static function imports(array $nodes): array
    {
        $imports = [];
        foreach ($nodes as $node) {
            if ($node instanceof Node\Stmt\Use_ || $node instanceof Node\Stmt\GroupUse) {
                $prefix = $node instanceof Node\Stmt\GroupUse ? $node->prefix->toString() . '\\' : '';
                foreach ($node->uses as $use) {
                    $imports[$use->getAlias()->toString()] = $prefix . $use->name->toString();
                }
            }
        }
        return $imports;
    }

    /**
     * @param array<Node> $nodes
     * @return iterable<Declaration>
     */
    private static function declarations(Project $project, string $file, string $namespace, array $nodes): iterable
    {
        $imports = self::imports($nodes);
        foreach ($nodes as $node) {
            if ($node instanceof Node\Stmt\Function_) {
                $model = Declaration::read($project, $file, $namespace, $imports, null, $node);
                if ($model !== null) {
                    yield $model;
                }
            } elseif ($node instanceof Node\Stmt\ClassLike && $node->namespacedName !== null) {
                foreach ($node->getMethods() as $method) {
                    $model = Declaration::read(
                        $project,
                        $file,
                        $namespace,
                        $imports,
                        $node->namespacedName->toString(),
                        $method,
                        $node instanceof Node\Stmt\Trait_,
                    );
                    if ($model !== null) {
                        yield $model;
                    }
                }
            }
        }
    }
}
