<?php

declare(strict_types=1);

namespace Conao3\Leanfran;

use Closure;
use Conao3\Leanfran\Embed\Block;
use Conao3\Leanfran\Embed\Files;
use Conao3\Leanfran\Embed\Manifest;
use Conao3\Leanfran\Embed\Project;
use Conao3\Leanfran\Embed\Stale;
use Conao3\Leanfran\Embed\Status;
use Conao3\Leanfran\Verify\Declaration;
use Conao3\Leanfran\Verify\Discover;
use Conao3\Leanfran\Verify\Inputs;
use Conao3\Leanfran\Verify\Objects;
use Conao3\Leanfran\Verify\Property;
use Conao3\Leanfran\Verify\PropertyFailure;
use Conao3\Leanfran\Verify\Signature;
use Conao3\Leanfran\Verify\Type;
use Conao3\Leanfran\Verify\Wrappers;
use ReflectionClass;
use ReflectionFunction;
use ReflectionMethod;
use RuntimeException;

/** Tests PHP functions against their generated Lean specifications. */
final class Verify
{
    private const MAX_RUNS = 2_147_483_647;
    private const SHRINK_CALLS = 1000;
    private const SHRINK_DRAFTS = 10_000;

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
        $declaration = Discover::project($project, names: false)->models[strtolower(
            $name,
        )] ?? throw new RuntimeException("$name: no Model attribute found in $file");
        $block = $declaration->block ?? throw new RuntimeException(
            "$name: no Lean block for the specs in " . Manifest::FILE . "; run 'leanfran --lang php sync'",
        );
        if (!Status::fresh($project, $block)) {
            Stale::stop($block->name, "$project->root/$block->file");
        }
        if (Stale::replaced($project->root)) {
            throw new LeanBlockStale(
                "leanfran: the generated PHP of the Lean block $block->name takes effect when the program starts again",
            );
        }
        $objects = new Objects($project);
        [$types] = new Signature($project->root, $declaration, $objects)->read();
        $property = self::property($call, $project, $block, $declaration, $seed);
        self::run($property, $declaration->name, new Inputs($objects, $seed), array_values($types), $runs, $seed);
    }

    /** Tests each modeled method declared by the class. */
    public static function checkClass(string $class): void
    {
        if (!class_exists($class)) {
            throw new \InvalidArgumentException("Unknown model class $class");
        }
        $reflection = new ReflectionClass($class);
        $found = false;
        $failures = [];
        foreach ($reflection->getMethods() as $method) {
            if (
                $method->getDeclaringClass()->name !== $reflection->name
                || $method->getAttributes(Model::class) === []
            ) {
                continue;
            }
            $found = true;
            if (!$method->isStatic()) {
                throw new \InvalidArgumentException("$class::{$method->name}: expected a static model method");
            }
            try {
                self::checkModel($method->getClosure());
            } catch (LeanBlockStale $error) {
                throw $error;
            } catch (RuntimeException $error) {
                $failures[] = $error;
            }
        }
        if (!$found) {
            throw new \InvalidArgumentException("$class: no declared model methods");
        }
        if (count($failures) === 1) {
            throw $failures[0];
        }
        if ($failures !== []) {
            throw new RuntimeException(implode("\n", array_map(
                static fn(RuntimeException $error) => $error->getMessage(),
                $failures,
            )));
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
        $root = Files::root($file);
        if ($root === null) {
            throw new RuntimeException("$file: no leanfran.toml or composer.json in a directory above it");
        }
        $sources = array_column(Manifest::read($root)->blocks ?? [], 'source');
        return Project::fromSources($root, $sources, $file);
    }

    /** @param Closure(mixed...): mixed $function */
    private static function property(
        Closure $function,
        Project $project,
        Block $block,
        Declaration $model,
        int $seed,
    ): Property {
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
        return new Property($function, $model, $requires, $refines, $ensures, $seed);
    }

    /** @param list<Type> $types */
    private static function run(
        Property $property,
        string $name,
        Inputs $inputs,
        array $types,
        int $runs,
        int $seed,
    ): void {
        $accepted = 0;
        $rejected = 0;
        for ($attempt = 0; $accepted < $runs; $attempt++) {
            if ($rejected > ($runs * 100)) {
                throw new RuntimeException("$name: only $accepted of $runs inputs satisfied requires (seed $seed)");
            }
            $draft = $inputs->draft($types, $attempt);
            $result = self::test($property, $inputs, $types, $draft, $accepted);
            if ($result instanceof PropertyFailure) {
                throw self::shrink($property, $inputs, $types, $draft, $result);
            }
            if ($result) {
                $accepted++;
            } else {
                $rejected++;
            }
        }
    }

    /**
     * @param list<Type> $types
     * @param list<mixed> $draft
     */
    private static function test(
        Property $property,
        Inputs $inputs,
        array $types,
        array $draft,
        int $run,
    ): PropertyFailure|bool {
        try {
            $input = $inputs->build($types, $draft);
        } catch (ValidationError) {
            return false;
        }
        return $property->test($input, $run);
    }

    /**
     * Replaces the input of a failure by simpler inputs that fail the same specification.
     *
     * @param list<Type> $types
     * @param list<mixed> $draft
     */
    private static function shrink(
        Property $property,
        Inputs $inputs,
        array $types,
        array $draft,
        PropertyFailure $failure,
    ): PropertyFailure {
        $limit = $property->calls + self::SHRINK_CALLS;
        $drafts = 0;
        for ($i = 0, $same = 0; $same < count($types); $i = ($i + 1) % count($types)) {
            $same++;
            do {
                $smaller = null;
                foreach ($inputs->simpler($types, $draft, $i) as $candidate) {
                    if ($property->calls >= $limit || $drafts++ >= self::SHRINK_DRAFTS) {
                        return $failure;
                    }
                    $result = self::test($property, $inputs, $types, $candidate, $failure->run);
                    if (
                        $result instanceof PropertyFailure
                        && $result->label === $failure->label
                        && $result->specFailed === $failure->specFailed
                    ) {
                        [$smaller, $failure, $same] = [$candidate, $result, 0];
                        break;
                    }
                }
                $draft = $smaller ?? $draft;
            } while ($smaller !== null);
        }
        return $failure;
    }

    /** @return array<string, Closure> */
    private static function oracles(Project $project, Block $block): array
    {
        $trait = "$block->name\\Functions";
        if (!trait_exists($trait)) {
            throw new RuntimeException("$trait: generated trait must be available to Composer autoload");
        }
        $facade = new ReflectionClass($trait);
        if ($facade->getFileName() !== "$project->root/$block->output/Functions.php") {
            throw new RuntimeException("$trait: expected the generated trait from $block->output/Functions.php");
        }
        $internal = "$block->name\\Internal\\Lean" . basename($block->output);
        $oracles = [];
        foreach (Wrappers::of($block, $trait) as $name => $method) {
            $spec = "spec_{$method->name}";
            $oracles[$name] = method_exists($internal, $spec)
                ? new ReflectionMethod($internal, $spec)->getClosure()
                : $method->getClosure();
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
}
