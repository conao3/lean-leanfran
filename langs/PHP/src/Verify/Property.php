<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

use Closure;
use Conao3\Leanfran\Runtime\LeanPanic;
use PhpParser\Node\Expr\Variable;
use RuntimeException;
use Throwable;

/** A modeled function, the Lean specifications that its results must satisfy and the number of its calls. */
final class Property
{
    public int $calls = 0;

    /**
     * @param Closure(mixed...): mixed $function
     * @param array<string, Closure> $ensures
     */
    public function __construct(
        private readonly Closure $function,
        private readonly Declaration $model,
        private readonly ?Closure $requires,
        private readonly ?Closure $refines,
        private readonly array $ensures,
        private readonly int $seed,
    ) {}

    /**
     * Returns false for an input that does not satisfy requires.
     *
     * @param list<mixed> $input
     */
    public function test(array $input, int $run): PropertyFailure|bool
    {
        try {
            return $this->check($input, $run);
        } catch (PropertyFailure $failure) {
            return $failure;
        }
    }

    /** @param list<mixed> $input */
    private function check(array $input, int $run): bool
    {
        if (
            $this->requires !== null
            && !self::predicate($this->spec('requires', $this->requires, $input, $run), $this->model->requires)
        ) {
            return false;
        }
        $this->calls++;
        try {
            $actual = ($this->function)(...$input);
            $cause = null;
        } catch (Throwable $cause) {
            $actual = $cause;
        }
        if ($this->refines !== null) {
            $expected = $this->spec('refines', $this->refines, $input, $run);
            if ($cause !== null || !self::same($actual, $expected)) {
                throw $this->failure('refines', $run, $input, $actual, $expected, $cause);
            }
        }
        foreach ($this->ensures as $label => $ensure) {
            if (
                $cause !== null
                || !self::predicate($this->spec($label, $ensure, $input, $run, $actual), $this->model->ensures[$label])
            ) {
                throw $this->failure($label, $run, $input, $actual, true, $cause, false);
            }
        }
        return true;
    }

    /** @param list<mixed> $input */
    private function spec(string $label, Closure $spec, array $input, int $run, mixed ...$result): mixed
    {
        try {
            return LeanPanic::raising($spec, ...[...$input, ...array_values($result)]);
        } catch (Throwable $cause) {
            throw $this->failure($label, $run, $input, null, null, $cause, specFailed: true);
        }
    }

    /** @param list<mixed> $input */
    private function failure(
        string $label,
        int $run,
        array $input,
        mixed $actual,
        mixed $expected,
        ?Throwable $cause = null,
        ?bool $predicate = null,
        bool $specFailed = false,
    ): PropertyFailure {
        $names = [];
        foreach ($this->model->node->params as $param) {
            $names[] = $param->var instanceof Variable && is_string($param->var->name) ? $param->var->name : '';
        }
        return new PropertyFailure(
            $this->model->name,
            $label,
            $this->seed,
            $run,
            array_combine($names, $input),
            $actual,
            $expected,
            $cause,
            $predicate,
            $this->model->ensures[$label] ?? null,
            $specFailed,
        );
    }

    private static function predicate(mixed $value, ?string $spec): bool
    {
        return is_bool($value) ? $value : throw new RuntimeException("Lean predicate $spec must return Bool");
    }

    private static function same(mixed $actual, mixed $expected): bool
    {
        if (is_float($actual) && is_float($expected)) {
            return is_nan($actual)
                ? is_nan($expected)
                : $actual === $expected && fdiv(1.0, $actual) === fdiv(1.0, $expected);
        }
        if (!is_array($actual) && $actual === $expected) {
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
