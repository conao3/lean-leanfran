<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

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
    ) {
        $this->input = array_values($input);
        $args = [];
        foreach ($input as $name => $value) {
            $args[] = "$name=" . self::display($value);
        }
        $problem = $predicate === null ? 'mismatch' : "$spec does not hold";
        $got = $cause === null ? self::display($actual) : 'threw ' . $cause::class . ': ' . $cause->getMessage();
        $detail = $predicate === null ? 'expected: ' . self::display($expected) . ", got: $got" : "result: $got";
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
            default => var_export($value, true),
        };
    }
}
