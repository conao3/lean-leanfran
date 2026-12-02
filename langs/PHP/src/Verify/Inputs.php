<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

use Conao3\Leanfran\Marshal;
use Conao3\Leanfran\Schema\Desc;
use Conao3\Leanfran\ValidationError;
use Exception;
use Random\Engine\Mt19937;
use Random\Randomizer;

use function Conao3\Leanfran\Runtime\utf8Scalar;

/**
 * Generates reproducible inputs for the supported PHP value shapes. A draft holds an input before its objects are
 * constructed: an enum is the index of its case, and an object is the array of its fields.
 */
final readonly class Inputs
{
    private const INTS = [
        0,
        1,
        -1,
        PHP_INT_MAX,
        PHP_INT_MIN,
        PHP_INT_MAX - 1,
        PHP_INT_MIN + 1,
        2 ** 53 + 1,
        -2 ** 53 - 1,
        2 ** 53 - 1,
        2 ** 31,
        -2 ** 31 - 1,
    ];
    private const FLOATS = [
        0.0,
        1.0,
        -1.0,
        PHP_FLOAT_MAX,
        -PHP_FLOAT_MAX,
        PHP_FLOAT_MIN,
        -0.0,
        NAN,
        INF,
        -INF,
        5e-324,
        9007199254740992.0,
    ];
    private const STRINGS = ['', 'a', 'é', '♥', "\0", '🙂', 'éa', "e\u{301}", "\r\n", '"', "\u{ffff}", "\u{10ffff}"];
    private const WIDE = [
        '9223372036854775808',
        '-9223372036854775809',
        '18446744073709551616',
        '1180591620717411303424',
    ];

    private Randomizer $random;

    /** Seeds the random engine without changing PHP's global random state. */
    public function __construct(
        private Objects $objects,
        int $seed,
    ) {
        $this->random = new Randomizer(new Mt19937($seed));
    }

    /**
     * Drafts joint boundaries and single-argument boundaries before sampling randomly.
     *
     * @param list<Type> $types
     * @return list<mixed>
     */
    public function draft(array $types, int $attempt): array
    {
        $count = count(self::INTS);
        $axis = intdiv(max(0, $attempt - $count), $count - 1);
        $input = [];
        foreach ($types as $i => $type) {
            $edge = match (true) {
                $attempt < $count => $attempt,
                $axis >= count($types) => null,
                $axis === $i => 1 + (($attempt - $count) % ($count - 1)),
                default => 0,
            };
            $input[] = $this->value($type, $edge, 0);
        }
        return $input;
    }

    /**
     * Constructs the PHP values of a draft.
     *
     * @param list<Type> $types
     * @param list<mixed> $draft
     * @return list<mixed>
     */
    public function build(array $types, array $draft): array
    {
        return array_map($this->construct(...), $types, $draft);
    }

    private function value(Type $type, ?int $edge, int $depth): mixed
    {
        return match ($type->kind) {
            'int' => $this->integer($edge),
            'integer' => $this->wide($edge),
            'nat' => $this->natural($edge),
            'bool' => (($edge ?? $this->random->getInt(0, 1)) % 2) === 1,
            'float' => $this->float($edge),
            'string' => $edge === null ? $this->string() : self::STRINGS[$edge],
            'option' => $depth >= 5 || ($edge ?? $this->random->getInt(0, 3)) === 0
                ? null
                : $this->value($type->at(0), $edge, $depth + 1),
            'pair' => [
                $this->value($type->at(0), $edge, $depth + 1),
                $this->value($type->at(1), $edge, $depth + 1),
            ],
            'list' => $this->list($type->at(0), $edge, $depth),
            'enum' => $this->enum($type, $edge),
            'object' => $this->object($type, $edge, $depth),
            default => throw new \LogicException("No input generator for $type->kind"),
        };
    }

    private function integer(?int $edge): int
    {
        if ($edge !== null) {
            return self::INTS[$edge];
        }
        return match ($this->random->getInt(0, 5)) {
            0 => $this->random->getInt(PHP_INT_MIN, PHP_INT_MAX),
            1 => self::INTS[$this->random->getInt(0, count(self::INTS) - 1)],
            2 => $this->random->getInt(-8, 8),
            default => $this->random->getInt(-1000, 1000),
        };
    }

    /** Samples an integer of a generated class, which is a GMP outside the range of int. */
    private function wide(?int $edge): int|\GMP
    {
        return $edge === null && $this->random->getInt(0, 5) === 0
            ? gmp_init(self::WIDE[$this->random->getInt(0, count(self::WIDE) - 1)])
            : $this->integer($edge);
    }

    private function natural(?int $edge): int|\GMP
    {
        $value = $this->wide($edge);
        return match (true) {
            $value === PHP_INT_MIN => 0,
            is_int($value) => abs($value),
            default => gmp_abs($value),
        };
    }

    private function string(): string
    {
        if ($this->random->getInt(0, 7) === 0) {
            return self::STRINGS[$this->random->getInt(0, count(self::STRINGS) - 1)];
        }
        $text = '';
        $length = $this->random->getInt(0, 8);
        for ($i = 0; $i < $length; $i++) {
            $cp = $this->random->getInt(0, 1) === 0
                ? $this->random->getInt(0, 127)
                : $this->random->getInt(0, 0x10FFFF - 0x800);
            $text .= utf8Scalar($cp < 0xD800 ? $cp : $cp + 0x800);
        }
        return $text;
    }

    private function float(?int $edge): float
    {
        if ($edge !== null) {
            return self::FLOATS[$edge];
        }
        return match ($this->random->getInt(0, 4)) {
            0 => self::FLOATS[$this->random->getInt(0, count(self::FLOATS) - 1)],
            1 => (float) $this->integer(null),
            2 => $this->random->getFloat(-1.0, 1.0) * (2.0 ** $this->random->getInt(-1074, 1023)),
            default => $this->random->getFloat(-1000.0, 1000.0),
        };
    }

    /** @return list<mixed> */
    private function list(Type $item, ?int $edge, int $depth): array
    {
        $length = match (true) {
            $depth >= 5, $edge === 0 => 0,
            $edge === null => $this->random->getInt(0, 8),
            $edge === 2 => 2,
            default => 1,
        };
        $list = [];
        for ($i = 0; $i < $length; $i++) {
            $list[] =
                $edge === null && $list !== [] && $this->random->getInt(0, 3) === 0
                    ? $list[$this->random->getInt(0, count($list) - 1)]
                    : $this->value($item, $edge, $depth + 1);
        }
        return $list;
    }

    /** @return non-empty-list<\BackedEnum> */
    private function cases(Type $type): array
    {
        $class = $this->objects->phpClass($type);
        if (!is_subclass_of($class, \BackedEnum::class)) {
            throw new \LogicException("Expected a backed enum for $type->name");
        }
        $cases = $class::cases();
        if ($cases === []) {
            throw new \LogicException("Cannot generate an input for the empty enum $type->name");
        }
        return $cases;
    }

    private function enum(Type $type, ?int $edge): int
    {
        $size = count($this->cases($type));
        return ($edge ?? $this->random->getInt(0, $size - 1)) % $size;
    }

    /** @return array<string, mixed> */
    private function object(Type $type, ?int $edge, int $depth): array
    {
        $values = [];
        foreach ($this->objects->fields($type) as $key => $field) {
            $values[$key] = $this->value($field, $edge, $depth + 1);
        }
        return $values;
    }

    private function construct(Type $type, mixed $draft): mixed
    {
        if ($draft === null) {
            return null;
        }
        return match ($type->kind) {
            'option' => $this->construct($type->at(0), $draft),
            'pair' => is_array($draft)
                ? [$this->construct($type->at(0), $draft[0]), $this->construct($type->at(1), $draft[1])]
                : throw new \LogicException('Expected the draft of a pair'),
            'list' => is_array($draft)
                ? array_map(fn(mixed $item): mixed => $this->construct($type->at(0), $item), array_values($draft))
                : throw new \LogicException('Expected the draft of a list'),
            'enum' => is_int($draft)
                ? $this->cases($type)[$draft]
                : throw new \LogicException('Expected the draft of an enum'),
            'object' => is_array($draft)
                ? $this->constructObject($type, $draft)
                : throw new \LogicException('Expected the draft of an object'),
            default => $draft,
        };
    }

    /** @param array<mixed> $draft */
    private function constructObject(Type $type, array $draft): object
    {
        $class = $this->objects->phpClass($type);
        $desc = $this->objects->publicDescriptor($type);
        if ($desc !== null) {
            return Marshal::fromData($desc, $class, $this->publicFields($type, $desc, $draft));
        }
        $values = [];
        foreach ($this->objects->fields($type) as $key => $field) {
            $values[$key] = $this->construct($field, $draft[$key]);
        }
        try {
            return new $class(...$values);
        } catch (Exception $error) {
            throw new ValidationError([['path' => [], 'message' => $error->getMessage()]]);
        }
    }

    /**
     * @param array<mixed> $draft
     * @return array<string, mixed>
     */
    private function publicFields(Type $type, Desc $desc, array $draft): array
    {
        $fields = $this->objects->fields($type);
        $values = [];
        foreach ($desc->variants[0]['fields'] ?? [] as $field) {
            $key = $field['key'];
            $shape = $fields[$key];
            if ($field['flat']) {
                $values += is_array($draft[$key])
                    ? $this->publicFields($shape, $field['desc']->resolve(), $draft[$key])
                    : throw new \LogicException('Expected the draft of an object');
            } else {
                $values[$key] = $this->construct($shape, $draft[$key]);
            }
        }
        return $values;
    }

    /**
     * Lists drafts of an input with a simpler argument.
     *
     * @param list<Type> $types
     * @param list<mixed> $draft
     * @return \Generator<int, list<mixed>>
     */
    public function simpler(array $types, array $draft, int $i): \Generator
    {
        foreach ($this->shrink($types[$i], $draft[$i]) as $value) {
            yield array_values(array_replace($draft, [$i => $value]));
        }
    }

    /** @return \Generator<int, mixed> */
    private function shrink(Type $type, mixed $draft): \Generator
    {
        if ($draft === null) {
            return;
        }
        if ($type->kind === 'option') {
            yield null;
            yield from $this->shrink($type->at(0), $draft);
        } elseif ($type->kind === 'pair' && is_array($draft)) {
            foreach ([0, 1] as $i) {
                foreach ($this->shrink($type->at($i), $draft[$i]) as $value) {
                    yield array_replace($draft, [$i => $value]);
                }
            }
        } elseif ($type->kind === 'object' && is_array($draft)) {
            foreach ($this->objects->fields($type) as $key => $field) {
                foreach ($this->shrink($field, $draft[$key]) as $value) {
                    yield array_replace($draft, [$key => $value]);
                }
            }
        } elseif ($type->kind === 'list' && is_array($draft)) {
            $items = array_values($draft);
            yield from self::shorter($items);
            foreach ($items as $i => $item) {
                foreach ($this->shrink($type->at(0), $item) as $value) {
                    yield array_replace($items, [$i => $value]);
                }
            }
        } elseif ($draft === true) {
            yield false;
        } elseif ($type->kind === 'enum' && is_int($draft)) {
            for ($case = 0; $case < $draft; $case++) {
                yield $case;
            }
        } elseif (is_string($draft)) {
            $chars = preg_split('//u', $draft, flags: PREG_SPLIT_NO_EMPTY) ?: [];
            foreach (self::shorter($chars) as $part) {
                yield implode('', $part);
            }
            foreach ($chars as $i => $char) {
                if ($char !== 'a') {
                    yield implode('', array_replace($chars, [$i => 'a']));
                }
            }
        } elseif (is_float($draft)) {
            yield from self::smallerFloats($draft);
        } elseif ($draft instanceof \GMP) {
            foreach ([PHP_INT_MAX, PHP_INT_MIN] as $limit) {
                $next = gmp_init($limit) + ($limit <=> 0);
                if (gmp_sign($draft) === ($limit <=> 0) && gmp_cmp($draft, $next) !== 0) {
                    yield $limit;
                    yield $next;
                }
            }
        } elseif (is_int($draft)) {
            yield from self::smallerInts($draft);
        }
    }

    /**
     * Removes runs of elements, longer runs first.
     *
     * @template T
     * @param list<T> $items
     * @return \Generator<int, list<T>>
     */
    private static function shorter(array $items): \Generator
    {
        $count = count($items);
        for ($size = $count; $size > 0; $size = intdiv($size, 2)) {
            for ($at = 0; ($at + $size) <= $count; $at += $size) {
                yield [...array_slice($items, 0, $at), ...array_slice($items, $at + $size)];
            }
        }
    }

    /**
     * Lists integers closer to zero. Four neighbors at each distance let a precondition such as evenness hold.
     *
     * @return \Generator<int, int>
     */
    private static function smallerInts(int $value): \Generator
    {
        if ($value === 0) {
            return;
        }
        yield 0;
        if ($value < 0 && $value !== PHP_INT_MIN) {
            yield -$value;
        }
        $sign = $value < 0 ? 1 : -1;
        for ($step = abs(intdiv($value, 2)); $step >= 8; $step = intdiv($step, 2)) {
            for ($near = 0; $near < 4; $near++) {
                yield $value + ($sign * ($step - $near));
            }
        }
        for ($step = min(abs(intdiv($value, 2)), 7); $step > 0; $step--) {
            yield $value + ($sign * $step);
        }
    }

    /** @return \Generator<int, float> */
    private static function smallerFloats(float $value): \Generator
    {
        if (!is_finite($value)) {
            yield 0.0;
            if ($value === -INF) {
                yield INF;
            }
            if (!is_nan($value)) {
                yield $value < 0.0 ? -PHP_FLOAT_MAX : PHP_FLOAT_MAX;
            }
            return;
        }
        if ($value === 0.0) {
            if (fdiv(1.0, $value) < 0.0) {
                yield 0.0;
            }
            return;
        }
        yield 0.0;
        if ($value < 0.0) {
            yield -$value;
        }
        $whole = $value < 0.0 ? ceil($value) : floor($value);
        if ($whole !== $value) {
            yield $whole;
            foreach (self::smallerInts((int) $whole) as $int) {
                $near = $int + ($value - $whole);
                if (abs($near) < abs($value)) {
                    yield $near;
                }
            }
        } elseif (abs($value) < (2.0 ** 53)) {
            foreach (self::smallerInts((int) $value) as $int) {
                yield (float) $int;
            }
        } else {
            yield $value < 0.0 ? -2.0 ** 52 : 2.0 ** 52;
            yield $value / 2.0;
        }
    }
}
