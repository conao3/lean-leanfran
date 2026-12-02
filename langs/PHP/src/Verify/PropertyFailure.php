<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

use Conao3\Leanfran\Runtime\LeanPanic;
use Throwable;

/** A sampled counterexample with the values needed to reproduce it. */
final class PropertyFailure extends \RuntimeException
{
    /** @var list<mixed> */
    public readonly array $input;

    /** @param array<string, mixed> $input The arguments by parameter name. */
    public function __construct(
        public readonly string $function,
        public readonly string $label,
        public readonly int $seed,
        public readonly int $run,
        array $input,
        public readonly mixed $actual,
        public readonly mixed $expected,
        ?Throwable $cause = null,
        public readonly ?bool $predicate = null,
        ?string $spec = null,
        public readonly bool $specFailed = false,
    ) {
        $this->input = array_values($input);
        $args = [];
        foreach ($input as $name => $value) {
            $args[] = "$name=" . self::display($value);
        }
        $error = match (true) {
            $cause === null => '',
            $cause instanceof LeanPanic => 'panic: ' . $cause->getMessage(),
            default => $cause::class . ($cause->getMessage() === '' ? '' : ': ' . $cause->getMessage()),
        };
        $got = $cause === null ? self::display($actual) : "failed: $error";
        [$problem, $detail] = match (true) {
            $specFailed => ['the spec failed', "error: $error"],
            $predicate === null => ['mismatch', 'expected: ' . self::display($expected) . ", got: $got"],
            default => ["$spec does not hold", "result: $got"],
        };
        parent::__construct(
            "$function [$label]: $problem (seed $seed, run $run)\n  input: " . implode(', ', $args) . "\n  $detail",
            previous: $cause,
        );
    }

    private static function display(mixed $value): string
    {
        return match (true) {
            is_string($value) => json_encode(
                $value,
                JSON_THROW_ON_ERROR | JSON_UNESCAPED_UNICODE | JSON_INVALID_UTF8_SUBSTITUTE,
            ),
            $value instanceof \GMP => gmp_strval($value),
            default => self::export($value),
        };
    }

    private static function export(mixed $value): string
    {
        $integers = self::integers($value);
        return (string) preg_replace_callback(
            '/\s*\\\\GMP::__set_state\(array\(\s*\)\)/',
            static function (array $match) use (&$integers): string {
                return ' ' . (array_shift($integers) ?? ltrim($match[0]));
            },
            var_export($value, true),
        );
    }

    /** @return list<string> */
    private static function integers(mixed $value): array
    {
        if ($value instanceof \GMP) {
            return [gmp_strval($value)];
        }
        $parts = is_object($value) && !$value instanceof \UnitEnum ? get_object_vars($value) : $value;
        return is_array($parts) ? array_merge([], ...array_map(self::integers(...), array_values($parts))) : [];
    }
}
