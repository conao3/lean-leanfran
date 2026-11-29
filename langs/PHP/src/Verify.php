<?php

declare(strict_types=1);

namespace Conao3\Leanfran;

use Closure;
use Conao3\Leanfran\Embed\Block;
use Conao3\Leanfran\Embed\Manifest;
use Conao3\Leanfran\Embed\Project;
use Conao3\Leanfran\Embed\Status;
use Conao3\Leanfran\Verify\Declaration;
use Conao3\Leanfran\Verify\Discover;
use Conao3\Leanfran\Verify\Inputs;
use Conao3\Leanfran\Verify\Objects;
use Conao3\Leanfran\Verify\PropertyFailure;
use Conao3\Leanfran\Verify\Signature;
use Conao3\Leanfran\Verify\Type;
use PhpParser\Node\Expr\Variable;
use ReflectionClass;
use ReflectionFunction;
use RuntimeException;
use Throwable;

/** Tests PHP functions against their generated Lean specifications. */
final class Verify
{
    private const MAX_RUNS = 2_147_483_647;

    /**
     * Runs a reproducible property check for a modeled function on inputs that satisfy its requires.
     * LEANFRAN_RUNS and LEANFRAN_SEED replace the defaults of 200 runs and the seed 1.
     */
    public static function checkModel(callable $f, ?int $runs = null, ?int $seed = null): void
    {
        $runs = self::setting($runs, 'runs', 'LEANFRAN_RUNS', 200, 1, self::MAX_RUNS);
        $seed = self::setting($seed, 'seed', 'LEANFRAN_SEED', 1, 0, PHP_INT_MAX);
        $call = Closure::fromCallable($f);
        $reflection = new ReflectionFunction($call);
        $class = $reflection->getClosureScopeClass();
        $name = ($class === null ? '' : $class->getName() . '\\') . $reflection->getName();
        $file = $reflection->getFileName();
        if ($file === false || $reflection->getAttributes(Model::class) === []) {
            throw new \InvalidArgumentException("$name: expected a callable with a Model attribute");
        }
        $project = self::project($file);
        $declaration = Discover::project($project)->models[strtolower($name)] ?? throw new RuntimeException(
            "$name: no Model attribute found in $file",
        );
        $objects = new Objects($project);
        [$types] = new Signature($project->root, $declaration, $objects)->read();
        self::run($call, $project, $declaration, new Inputs($objects, $seed), array_values($types), $runs, $seed);
    }

    /** Tests each modeled method declared by the class. */
    public static function checkClass(string $class): void
    {
        if (!class_exists($class)) {
            throw new \InvalidArgumentException("Unknown model class $class");
        }
        $reflection = new ReflectionClass($class);
        foreach ($reflection->getMethods() as $method) {
            if (
                $method->getDeclaringClass()->name !== $reflection->name
                || $method->getAttributes(Model::class) === []
            ) {
                continue;
            }
            if (!$method->isStatic()) {
                throw new \InvalidArgumentException("$class::{$method->name}: expected a static model method");
            }
            self::checkModel($method->getClosure());
        }
    }

    private static function setting(
        ?int $value,
        string $argument,
        string $variable,
        int $default,
        int $least,
        int $most,
    ): int {
        $text = getenv($variable);
        if ($value === null && ($text === false || $text === '')) {
            return $default;
        }
        $name = $value === null ? $variable : $argument;
        $given = $value === null ? (string) $text : (string) $value;
        $number = preg_match('/\A[0-9]+\z/', $given) === 1
            ? filter_var(ltrim($given, '0') ?: '0', FILTER_VALIDATE_INT)
            : false;
        if (is_int($number) && $least <= $number && $number <= $most) {
            return $number;
        }
        $shown = $value === null
            ? json_encode($given, JSON_UNESCAPED_SLASHES | JSON_UNESCAPED_UNICODE | JSON_INVALID_UTF8_SUBSTITUTE)
            : $given;
        throw new \InvalidArgumentException(
            "leanfran: $name must be a decimal number between $least and $most (got $shown)",
        );
    }

    private static function project(string $file): Project
    {
        $root = self::enclosing($file, 'leanfran.toml') ?? self::enclosing($file, 'composer.json');
        if ($root === null) {
            throw new RuntimeException("$file: no leanfran.toml or composer.json in a directory above it");
        }
        $sources = array_column(Manifest::read($root)->blocks ?? [], 'source');
        return Project::fromSources($root, $sources, $file);
    }

    private static function enclosing(string $file, string $name): ?string
    {
        for ($dir = dirname($file); !is_file("$dir/$name"); $dir = $parent) {
            $parent = dirname($dir);
            if ($parent === $dir) {
                return null;
            }
        }
        return $dir;
    }

    /**
     * @param Closure(mixed...): mixed $function
     * @param list<Type> $types
     */
    private static function run(
        Closure $function,
        Project $project,
        Declaration $model,
        Inputs $generator,
        array $types,
        int $runs,
        int $seed,
    ): void {
        $block = $model->block ?? throw new RuntimeException(
            "$model->name: no Lean block for the specs in "
            . Manifest::FILE
            . '; run leanfran sync before testing models',
        );
        $oracles = self::oracles($project, $block);
        $requires = self::oracle($oracles, $model, $model->requires);
        $refines = self::oracle($oracles, $model, $model->refines);
        $ensures = [];
        foreach ($model->ensures as $label => $spec) {
            $ensures[$label] = self::oracle($oracles, $model, $spec);
        }
        if ($refines === null && $ensures === []) {
            throw new \InvalidArgumentException("$model->name: property checks require refines or ensures");
        }
        $accepted = 0;
        $rejected = 0;
        for ($attempt = 0; $accepted < $runs; $attempt++) {
            if ($rejected > ($runs * 100)) {
                throw new RuntimeException(
                    "$model->name: only $accepted of $runs inputs satisfied requires (seed $seed)",
                );
            }
            try {
                $input = $generator->candidate($types, $attempt);
            } catch (ValidationError) {
                $rejected++;
                continue;
            }
            $fail = static fn(
                string $label,
                mixed $actual,
                mixed $expected,
                ?bool $predicate,
                ?Throwable $cause,
            ) => self::failure($model, $label, $seed, $accepted, $input, $actual, $expected, $cause, $predicate);
            $call = static function (string $label, Closure $spec, mixed ...$args) use (
                $model,
                $seed,
                $accepted,
                $input,
            ) {
                try {
                    return $spec(...$args);
                } catch (Throwable $cause) {
                    throw self::failure($model, $label, $seed, $accepted, $input, null, null, $cause, specFailed: true);
                }
            };
            if ($requires !== null && !self::predicate($call('requires', $requires, ...$input), $model->requires)) {
                $rejected++;
                continue;
            }
            try {
                $actual = $function(...$input);
                $cause = null;
            } catch (Throwable $cause) {
                $actual = $cause;
            }
            if ($refines !== null) {
                $expected = $call('refines', $refines, ...$input);
                if ($cause !== null || !self::same($actual, $expected)) {
                    throw $fail('refines', $actual, $expected, null, $cause);
                }
            }
            foreach ($ensures as $label => $ensure) {
                if (
                    $cause !== null
                    || !self::predicate($call($label, $ensure, ...[...$input, $actual]), $model->ensures[$label])
                ) {
                    throw $fail($label, $actual, true, false, $cause);
                }
            }
            $accepted++;
        }
    }

    /** @param list<mixed> $input */
    private static function failure(
        Declaration $model,
        string $label,
        int $seed,
        int $run,
        array $input,
        mixed $actual,
        mixed $expected,
        ?Throwable $cause = null,
        ?bool $predicate = null,
        bool $specFailed = false,
    ): PropertyFailure {
        $names = [];
        foreach ($model->node->params as $param) {
            $names[] = $param->var instanceof Variable && is_string($param->var->name) ? $param->var->name : '';
        }
        return new PropertyFailure(
            $model->name,
            $label,
            $seed,
            $run,
            array_combine($names, $input),
            $actual,
            $expected,
            $cause,
            $predicate,
            $model->ensures[$label] ?? null,
            $specFailed,
        );
    }

    /** @return array<string, Closure> */
    private static function oracles(Project $project, Block $block): array
    {
        $changes = Status::changes($project);
        if ($changes !== []) {
            throw new RuntimeException('Run leanfran sync before testing models. ' . $changes[0]);
        }
        $trait = "$block->name\\Functions";
        if (!trait_exists($trait)) {
            throw new RuntimeException("$trait: generated trait must be available to Composer autoload");
        }
        $facade = new ReflectionClass($trait);
        if ($facade->getFileName() !== "$project->root/$block->output/Functions.php") {
            throw new RuntimeException("$trait: expected the generated trait from $block->output/Functions.php");
        }
        $prefix = "Lean `$block->module.";
        $oracles = [];
        foreach ($facade->getMethods() as $method) {
            $doc = $method->getDocComment();
            if (
                $doc !== false
                && preg_match('~^\h*(?:/\*\*|\*) ' . preg_quote($prefix, '~') . '(.+?) : ~m', $doc, $match) === 1
            ) {
                $oracles[$match[1]] = $method->getClosure();
            }
        }
        return $oracles;
    }

    /**
     * @template T of string|null
     * @param array<string, Closure> $oracles
     * @param T $spec
     * @return (T is null ? null : Closure)
     */
    private static function oracle(array $oracles, Declaration $model, ?string $spec): ?Closure
    {
        return $spec === null
            ? null
            : $oracles[$spec] ?? throw new RuntimeException(
                "$model->name: no generated PHP wrapper for Lean spec $spec",
            );
    }

    private static function predicate(mixed $value, ?string $spec): bool
    {
        return is_bool($value) ? $value : throw new RuntimeException("Lean predicate $spec must return Bool");
    }

    private static function same(mixed $actual, mixed $expected): bool
    {
        if ($actual === $expected) {
            return true;
        }
        if ($actual instanceof \GMP || $expected instanceof \GMP) {
            return (
                (is_int($actual) || $actual instanceof \GMP)
                && (is_int($expected) || $expected instanceof \GMP)
                && gmp_cmp($actual, $expected) === 0
            );
        }
        if (is_object($actual) && is_object($expected) && $actual::class === $expected::class) {
            if ($actual instanceof \UnitEnum) {
                return false;
            }
            return self::same(get_object_vars($actual), get_object_vars($expected));
        }
        if (is_array($actual) && is_array($expected) && array_keys($actual) === array_keys($expected)) {
            foreach ($actual as $key => $value) {
                if (!self::same($value, $expected[$key])) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }
}
