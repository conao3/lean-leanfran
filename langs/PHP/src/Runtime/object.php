<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Runtime;

abstract class LeanObject
{
    public int $rc = 1;
}

final class Ctor extends LeanObject
{
    /**
     * @param array<int, RuntimeValue> $objs
     * @param array<int, int|float> $sc
     */
    public function __construct(
        public int $tag,
        public array $objs,
        public array $sc = [],
    ) {}
}

final class LArray extends LeanObject
{
    /** @param array<int, RuntimeValue> $a */
    public function __construct(
        public array $a = [],
    ) {}
}

final class LByteArray extends LeanObject
{
    public function __construct(
        public string $b = '',
    ) {}
}

final class LFloatArray extends LeanObject
{
    /** @param array<int, float> $a */
    public function __construct(
        public array $a = [],
    ) {}
}

final class LString extends LeanObject
{
    public function __construct(
        public string $s,
    ) {
        if (preg_match('//u', $s) !== 1) {
            throw new \InvalidArgumentException('Expected a valid UTF-8 string.');
        }
    }
}

final class LClosure extends LeanObject
{
    /** @param list<RuntimeValue> $fixed */
    public function __construct(
        public \Closure $fn,
        public int $arity,
        public array $fixed = [],
    ) {}
}

final readonly class TailCall
{
    /** @param list<RuntimeValue> $args */
    public function __construct(
        public \Closure $fn,
        public array $args,
    ) {}
}

final readonly class TailApply
{
    /** @param list<RuntimeValue> $args */
    public function __construct(
        public LClosure $closure,
        public array $args,
    ) {}
}

function lean_trampoline(mixed $result): mixed
{
    while ($result instanceof TailCall || $result instanceof TailApply) {
        $result = $result instanceof TailCall
            ? ($result->fn)(...$result->args)
            : applyStep($result->closure, $result->args);
    }
    return $result;
}

final class LThunk extends LeanObject
{
    /** @param RuntimeValue $value */
    public function __construct(
        public ?LClosure $fn,
        public mixed $value = 0,
    ) {}
}

final class LRef extends LeanObject
{
    /** @param RuntimeValue|null $value */
    public function __construct(
        public mixed $value,
    ) {}
}

function lean_inc(mixed $x): void
{
    lean_inc_n($x, 1);
}

function lean_inc_n(mixed $x, int $n): void
{
    if ($x instanceof LeanObject && $x->rc > 0) {
        $x->rc += $n;
    }
}

/**
 * @template T
 * @param T $x
 * @return T
 */
function lean_inc_ret(mixed $x): mixed
{
    lean_inc($x);
    return $x;
}

/** @return array<int, RuntimeValue|null> */
function objectChildren(LeanObject $x): array
{
    return match (true) {
        $x instanceof Ctor => $x->objs,
        $x instanceof LArray => $x->a,
        $x instanceof LClosure => $x->fixed,
        $x instanceof LThunk => [$x->fn ?? $x->value],
        $x instanceof LRef => [$x->value],
        $x instanceof LTask => [$x->value],
        default => [],
    };
}

function lean_dec(mixed $x): void
{
    if (!$x instanceof LeanObject || $x->rc <= 0 || --$x->rc !== 0) {
        return;
    }
    $stack = [$x];
    while ($stack !== []) {
        $obj = array_pop($stack);
        $children = objectChildren($obj);
        match (true) {
            $obj instanceof Ctor => $obj->objs = [],
            $obj instanceof LArray => $obj->a = [],
            $obj instanceof LClosure => $obj->fixed = [],
            $obj instanceof LThunk => [$obj->fn, $obj->value] = [null, 0],
            $obj instanceof LRef => $obj->value = 0,
            $obj instanceof LTask => $obj->value = null,
            default => null,
        };
        foreach ($children as $child) {
            if ($child instanceof LeanObject && $child->rc > 0 && --$child->rc === 0) {
                $stack[] = $child;
            }
        }
    }
}

function lean_mark_persistent(mixed $x): mixed
{
    $stack = [$x];
    while ($stack !== []) {
        $obj = array_pop($stack);
        if ($obj instanceof LeanObject && $obj->rc > 0) {
            $obj->rc = -1;
            foreach (objectChildren($obj) as $child) {
                $stack[] = $child;
            }
        }
    }
    return $x;
}

function lean_is_exclusive(mixed $x): bool
{
    return $x instanceof LeanObject && $x->rc === 1;
}

function lean_is_shared(mixed $x): int
{
    return (int) !lean_is_exclusive($x);
}

function lean_reset(mixed $x, int $n): Ctor|int
{
    if (!$x instanceof Ctor || !lean_is_exclusive($x)) {
        lean_dec($x);
        return 0;
    }
    for ($i = 0; $i < $n; ++$i) {
        lean_dec($x->objs[$i]);
        $x->objs[$i] = 0;
    }
    return $x;
}

/** @param list<RuntimeValue> $objs */
function lean_reuse(Ctor|int $x, int $tag, bool $update, array $objs): Ctor
{
    if (is_int($x)) {
        return new Ctor($tag, $objs);
    }
    $x->objs = $objs;
    if ($update) {
        $x->tag = $tag;
    }
    return $x;
}

function lean_obj_tag(Ctor|int $x): int
{
    return is_int($x) ? $x : $x->tag;
}

function lean_obj_tag_nat(Ctor|int $x): int
{
    return lean_obj_tag($x);
}

function lean_ctor_get(Ctor $x, int $i): mixed
{
    return $x->objs[$i];
}

/** @param RuntimeValue $v */
function lean_ctor_set(Ctor $x, int $i, mixed $v): void
{
    $x->objs[$i] = $v;
}

function lean_ctor_set_tag(Ctor $x, int $tag): void
{
    $x->tag = $tag;
}

/** @return RuntimeValue */
function requireRuntimeValue(mixed $value): mixed
{
    if (
        is_int($value)
        || is_float($value)
        || $value instanceof \GMP
        || $value instanceof LeanObject
        || $value instanceof IoHandleResource
        || $value instanceof IoProcess
        || $value instanceof PendingPromise
    ) {
        return $value;
    }
    throw new \TypeError('Expected a Lean runtime value, received ' . get_debug_type($value));
}

function requireRuntimeInt(mixed $value): int
{
    if (!is_int($value)) {
        throw new \TypeError('Expected a Lean integer scalar, received ' . get_debug_type($value));
    }
    return $value;
}

function requireRuntimeFloat(mixed $value): float
{
    if (!is_float($value) && !is_int($value)) {
        throw new \TypeError('Expected a Lean float scalar, received ' . get_debug_type($value));
    }
    return $value;
}

function lean_ctor_get_usize(Ctor $x, int $i): int
{
    return requireRuntimeInt($x->sc[8 * $i]);
}

function lean_ctor_set_usize(Ctor $x, int $i, int $v): void
{
    $x->sc[8 * $i] = $v;
}

function lean_ctor_get_uint8(Ctor $x, int $offset): int
{
    return requireRuntimeInt($x->sc[$offset]);
}

function lean_ctor_set_uint8(Ctor $x, int $offset, int $v): void
{
    $x->sc[$offset] = $v;
}

function lean_ctor_get_uint16(Ctor $x, int $offset): int
{
    return requireRuntimeInt($x->sc[$offset]);
}

function lean_ctor_set_uint16(Ctor $x, int $offset, int $v): void
{
    $x->sc[$offset] = $v;
}

function lean_ctor_get_uint32(Ctor $x, int $offset): int
{
    return requireRuntimeInt($x->sc[$offset]);
}

function lean_ctor_set_uint32(Ctor $x, int $offset, int $v): void
{
    $x->sc[$offset] = $v;
}

function lean_ctor_get_uint64(Ctor $x, int $offset): int
{
    return requireRuntimeInt($x->sc[$offset]);
}

function lean_ctor_set_uint64(Ctor $x, int $offset, int $v): void
{
    $x->sc[$offset] = $v;
}

function lean_ctor_get_float(Ctor $x, int $offset): float
{
    return requireRuntimeFloat($x->sc[$offset]);
}

function lean_ctor_set_float(Ctor $x, int $offset, float $v): void
{
    $x->sc[$offset] = $v;
}

function lean_ctor_get_float32(Ctor $x, int $offset): float
{
    return requireRuntimeFloat($x->sc[$offset]);
}

function lean_ctor_set_float32(Ctor $x, int $offset, float $v): void
{
    $x->sc[$offset] = $v;
}
