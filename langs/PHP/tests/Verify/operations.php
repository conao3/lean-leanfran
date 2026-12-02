<?php

declare(strict_types=1);

use App\Grid;
use App\Kinds\Internal\LeanKinds;
use App\Kinds\Literals;
use App\Kinds\Shade;
use App\Kinds\Wide;
use App\Kinds\Words;
use App\Names\Names;
use App\Real;
use Conao3\Leanfran\Marshal;
use Conao3\Leanfran\Runtime\Ctor;
use Conao3\Leanfran\Runtime\LString;
use Conao3\Leanfran\Schema\Desc;
use Conao3\Leanfran\ValidationError;
use Random\Engine\Mt19937;
use Random\Randomizer;
use Verification\Semantics as Model;

require __DIR__ . '/../../vendor/autoload.php';
require dirname($argv[1]) . '/vendor/autoload.php';
require $argv[1];

function requireEqual(string $op, mixed $actual, mixed $expected, mixed ...$args): void
{
    if (is_float($actual) && is_float($expected)) {
        $equal = is_nan($actual) && is_nan($expected) || pack('d', $actual) === pack('d', $expected);
    } else {
        $equal = $actual === $expected;
    }
    if (!$equal) {
        throw new RuntimeException(
            $op . ' ' . var_export($args, true) . ': wanted ' . var_export($expected, true) . ', got '
                . var_export($actual, true),
        );
    }
}

function outcome(Ctor $result): mixed
{
    $value = $result->objs[0];
    if ($result->tag === 1) {
        return $value;
    }
    return match ($value) {
        0 => 'overflow',
        1 => 'divisionByZero',
        2 => 'arithmeticError',
        3 => 'undefinedIndex',
        4 => 'unhandledMatch',
        default => throw new RuntimeException('unknown exception'),
    };
}

function nativeNumber(callable $evaluate): mixed
{
    try {
        return $evaluate();
    } catch (DivisionByZeroError) {
        return 'divisionByZero';
    } catch (ArithmeticError) {
        return 'arithmeticError';
    }
}

function leanList(array $items): Ctor|int
{
    $out = 0;
    foreach (array_reverse($items) as $item) {
        $out = new Ctor(1, [$item, $out]);
    }
    return $out;
}

function compareMask(int|float|bool $a, int|float|bool $b): int
{
    return ($a === $b ? 1 : 0) + ($a < $b ? 2 : 0) + ($a <= $b ? 4 : 0) + ($a > $b ? 8 : 0) + ($a >= $b ? 16 : 0);
}

function integers(int $a, int $b): void
{
    foreach ([
        'add' => [$a + $b, Model::l_Php_add($a, $b)],
        'sub' => [$a - $b, Model::l_Php_sub($a, $b)],
        'mul' => [$a * $b, Model::l_Php_mul($a, $b)],
        'neg' => [-$a, Model::l_Php_neg($a)],
        'abs' => [abs($a), Model::l_Php_abs($a)],
        'intdiv' => [nativeNumber(static fn() => intdiv($a, $b)), Model::l_Php_intdiv($a, $b)],
        'mod' => [nativeNumber(static fn() => $a % $b), Model::l_Php_mod($a, $b)],
    ] as $op => [$native, $model]) {
        requireEqual($op, outcome($model), is_float($native) ? 'overflow' : $native, $a, $b);
    }
    requireEqual('intCompare', Model::l_Semantics_intCompare($a, $b), compareMask($a, $b), $a, $b);
    requireEqual('min', Model::l_Semantics_intMin($a, $b), min($a, $b), $a, $b);
    requireEqual('max', Model::l_Semantics_intMax($a, $b), max($a, $b), $a, $b);
}

function floats(float $a, float $b): void
{
    requireEqual('fdiv', outcome(Model::l_Php_fdiv($a, $b)), nativeNumber(static fn() => $a / $b), $a, $b);
    requireEqual('floatAdd', Model::l_Semantics_floatAdd($a, $b), $a + $b, $a, $b);
    requireEqual('floatSub', Model::l_Semantics_floatSub($a, $b), $a - $b, $a, $b);
    requireEqual('floatMul', Model::l_Semantics_floatMul($a, $b), $a * $b, $a, $b);
    requireEqual('floatNeg', Model::l_Semantics_floatNeg($a), -$a, $a);
    requireEqual('floatAbs', Model::l_Semantics_floatAbs($a), abs($a), $a);
    requireEqual('floatCompare', Model::l_Semantics_floatCompare($a, $b), compareMask($a, $b), $a, $b);
}

function strings(string $a, string $b): void
{
    requireEqual('strlen', Model::l_Php_strlen(new LString($a)), strlen($a), $a);
    requireEqual('concat', Model::l_Php_concat(new LString($a), new LString($b))->s, $a . $b, $a, $b);
    requireEqual(
        'stringEqual',
        Model::l_Semantics_stringEqual(new LString($a), new LString($b)),
        (int) ($a === $b),
        $a,
        $b,
    );
}

function lists(array $items, int $i): void
{
    $warned = false;
    set_error_handler(static function (int $level, string $message) use (&$warned): bool {
        $warned = $level === E_WARNING && str_contains($message, 'Undefined array key');
        return $warned;
    });
    try {
        $native = $items[$i];
    } finally {
        restore_error_handler();
    }
    requireEqual(
        'index',
        outcome(Model::l_Semantics_index(leanList($items), $i)),
        $native === null && $warned ? 'undefinedIndex' : $native,
        $items,
        $i,
    );
    requireEqual('count', Model::l_Semantics_count(leanList($items)), count($items), $items);
}

function other(bool $a, bool $b, ?int $x, int $i): void
{
    requireEqual('boolCompare', Model::l_Semantics_boolCompare((int) $a, (int) $b), compareMask($a, $b), $a, $b);
    requireEqual(
        'nullable',
        Model::l_Semantics_natOption($x === null ? 0 : new Ctor(1, [$x])),
        (int) ($x === null),
        $x,
    );
    try {
        $expected = match ($i) { 1 => 5 };
    } catch (UnhandledMatchError) {
        $expected = 'unhandledMatch';
    }
    requireEqual('matchOne', outcome(Model::l_Semantics_matchOne($i)), $expected, $i);
}

$ints = [PHP_INT_MIN, PHP_INT_MIN + 1, -3037000500, -1, 0, 1, 2, 3037000500, PHP_INT_MAX - 1, PHP_INT_MAX];
foreach ($ints as $a) {
    foreach ($ints as $b) {
        integers($a, $b);
    }
}
$floatValues = [NAN, -INF, -PHP_FLOAT_MAX, -2.0, -PHP_FLOAT_MIN, -0.0, 0.0, PHP_FLOAT_MIN, 2.0, PHP_FLOAT_MAX, INF];
foreach ($floatValues as $a) {
    foreach ($floatValues as $b) {
        floats($a, $b);
    }
}
$texts = ['', 'a', 'A', "\0", "A\0猫", "\r\n", "\x7f", 'é', "e\u{301}", "\u{301}", 'ß', 'ẞ', 'İ', "i\u{307}", 'ﬁ'];
$texts = [...$texts, "\u{2028}", "\u{ff61}", "\u{ffff}", '𐐀', '🌱', 'a🌱', '🌱a', "\u{10ffff}"];
foreach ($texts as $a) {
    foreach ($texts as $b) {
        strings($a, $b);
    }
}
foreach ([[], [7], [1, 2, 3]] as $items) {
    foreach ([PHP_INT_MIN, -1, 0, 1, 2, 3, PHP_INT_MAX] as $i) {
        lists($items, $i);
    }
}
$random = new Randomizer(new Mt19937(94243));
for ($i = 0; $i < 2048; $i++) {
    $a = $random->getInt(PHP_INT_MIN, PHP_INT_MAX);
    $b = $random->getInt(-1000, 1000);
    integers($a, $b);
    floats($random->getInt(-1000000, 1000000) / 17, $random->getInt(-1000000, 1000000) / 31);
    $prefix = implode('', $random->pickArrayKeys(array_flip(['a', 'z', 'é', '🌱', "\0", '猫']), $random->getInt(1, 6)));
    strings($prefix . $b, ($i % 3) === 0 ? $prefix . $b : $prefix . $a);
    lists(array_slice([$a, $b, $i], 0, $random->getInt(0, 3)), $random->getInt(-3, 4));
    other(($i % 2) === 0, ($i % 3) === 0, ($i % 5) === 0 ? null : $a, $random->getInt(-3, 3));
}
/** Returns the value of a translated function and the failure that its model has for an exception. */
function native(callable $function, array $args): mixed
{
    set_error_handler(static fn(int $level, string $message): never => throw new ErrorException($message));
    try {
        return ['ok', $function(...$args)];
    } catch (DivisionByZeroError) {
        return ['divisionByZero'];
    } catch (ArithmeticError) {
        return ['arithmeticError'];
    } catch (UnhandledMatchError) {
        return ['unhandledMatch'];
    } catch (TypeError) {
        return ['overflow'];
    } catch (ErrorException $error) {
        if (!str_contains($error->getMessage(), 'Undefined array key')) {
            throw $error;
        }
        return ['undefinedIndex'];
    } catch (DomainException|ValidationError $error) {
        return ['thrown', $error::class];
    } finally {
        restore_error_handler();
    }
}

function modelled(string $name, array $args, Desc $result, bool $fails): mixed
{
    $value = Model::{"l_LeanPhpModel_App_$name"}(...$args);
    if (!$fails) {
        return ['ok', Marshal::fromLean($result, $value)];
    }
    if ($value->tag === 1) {
        return ['ok', Marshal::fromLean($result, $value->objs[0])];
    }
    $error = $value->objs[0];
    return (
        $error instanceof Ctor
            ? ['thrown', $error->objs[0]->s]
            : [['overflow', 'divisionByZero', 'arithmeticError', 'undefinedIndex', 'unhandledMatch'][$error]]
    );
}

/** Shows a value with the sign of zero and the same text for equal values. */
function shown(mixed $value): string
{
    return match (true) {
        is_float($value) => is_nan($value) ? 'NAN' : bin2hex(pack('E', $value)),
        is_array($value) => '[' . implode(', ', array_map(shown(...), $value)) . ']',
        $value instanceof GMP => gmp_strval($value),
        default => var_export($value, true),
    };
}

/** @param list<array<mixed>> $axes */
function product(array $axes): iterable
{
    if ($axes === []) {
        yield [];
        return;
    }
    foreach ($axes[0] as $value) {
        foreach (product(array_slice($axes, 1)) as $rest) {
            yield [$value, ...$rest];
        }
    }
}

function grid(string $class, string $name, array $types, Desc $result, array $values): int
{
    $method = new ReflectionMethod("App\\" . str_replace('_', '\\', $class), $name);
    $model = new ReflectionMethod(Model::class, "l_LeanPhpModel_App_{$class}_$name");
    $fails = !in_array("$class::$name", TOTAL, true);
    $count = 0;
    foreach (product(array_map(static fn(string $type): array => $values[$type][1], $types)) as $args) {
        $inputs = [];
        foreach ($types as $i => $type) {
            $inputs[] = Marshal::toLean($values[$type][0], $args[$i], $name);
        }
        $actual = native($method->getClosure(), $args);
        $expected = modelled(
            "{$class}_$name",
            array_slice($inputs, 0, $model->getNumberOfParameters()),
            $result,
            $fails,
        );
        if (array_map(shown(...), $actual) !== array_map(shown(...), $expected)) {
            throw new RuntimeException(
                "$name(" . implode(', ', array_map(shown(...), $args)) . '): PHP ' . shown($actual) . ', model '
                    . shown($expected),
            );
        }
        $count++;
    }
    return $count;
}

const TOTAL = [
    'Grid::intMin',
    'Grid::intMax',
    'Grid::intEqual',
    'Grid::intUnequal',
    'Grid::intLess',
    'Grid::intAtMost',
    'Grid::intGreater',
    'Grid::intAtLeast',
    'Grid::widenReturn',
    'Grid::widenBranches',
    'Grid::widenArgument',
    'Grid::widenProperty',
    'Grid::floatAdd',
    'Grid::floatSub',
    'Grid::floatMul',
    'Grid::floatNeg',
    'Grid::floatAbs',
    'Grid::floatEqual',
    'Grid::floatUnequal',
    'Grid::floatLess',
    'Grid::floatAtMost',
    'Grid::floatGreater',
    'Grid::floatAtLeast',
    'Grid::floatMatch',
    'Grid::boolLogic',
    'Grid::boolElse',
    'Grid::listCount',
    'Grid::listNested',
    'Grid::pairs',
    'Grid::nullable',
    'Grid::wideKept',
    'Grid::wideLess',
    'Grid::texts',
    'Names_Names::min',
];

$int = new Desc('int');
$bool = new Desc('bool');
$float = new Desc('float');
$listOf = static fn(Desc $d): Desc => new Desc('list', a: $d);
$big = [gmp_pow(2, 63), gmp_pow(2, 70), -gmp_pow(2, 63) - 1];
$gridInts = [...$ints, 2 ** 53 + 1, -2 ** 53 - 1, 2 ** 53 - 1, 2 ** 31, 3, -7, 100, 101];
$gridFloats = [
    ...$floatValues,
    1.0,
    -1.0,
    0.5,
    5e-324,
    1e22,
    9007199254740992.0,
    9007199254740993.0,
    1.7976931348623157e308,
];
$wides = [];
foreach ([...$ints, ...$big] as $n) {
    foreach ([0, 2, PHP_INT_MAX, gmp_pow(2, 63), gmp_pow(2, 64)] as $size) {
        $wides[] = new Wide($n, $size, [], null, NAN, null);
    }
    $wides[] = new Wide(1, 1, [1, $n], 5, -0.0, $n);
    $wides[] = new Wide(1, 1, [$n, -1], null, INF, 3);
}
$values = [
    'int' => [$int, $gridInts],
    'small' => [$int, [PHP_INT_MIN, -4, -1, 0, 1, 2, 3, 12, PHP_INT_MAX]],
    'count' => [$int, [PHP_INT_MIN, -1, 0, 1, 2, 5, 13]],
    'float' => [$float, $gridFloats],
    'bool' => [$bool, [false, true]],
    'ints' => [$listOf($int), [[], [0], [1], [5, 5], [PHP_INT_MAX, 0, 2], [PHP_INT_MIN, -1, 1, 1]]],
    'rows' => [
        $listOf($listOf($float)),
        [[], [[]], [[1.0, NAN], [-0.0]], [[-1.0, -0.0]], [[1.5], [2.5], [INF], [3.5]], [[INF, -INF], [1.0]]],
    ],
    'pair' => [
        new Desc('prod', a: $int, b: $int),
        [
            [0,           0],
            [1,           2],
            [PHP_INT_MIN, PHP_INT_MAX],
        ],
    ],
    'nullable' => [new Desc('option', a: $int), [null, 0, 5, PHP_INT_MIN]],
    'shade' => [Shade::desc(), Shade::cases()],
    'words' => [Words::desc(), [new Words(1, 2), new Words(-3, 4)]],
    'wide' => [Wide::desc(), $wides],
    'narrow' => [
        Wide::desc(),
        array_values(array_filter(
            $wides,
            static fn(Wide $w): bool => (
                is_int($w->n)
                && is_int($w->size)
                && is_int($w->part ?? 0)
                && array_all($w->items, static fn(int|GMP $x): bool => is_int($x))
            ),
        )),
    ],
    'real' => [
        LeanKinds::desc_LeanPhpModels_App_Real(),
        [new Real(-0.0, [], null), new Real(NAN, [1.5, -0.0], 4), new Real(INF, [NAN], null), new Real(1.0, [], 0)],
    ],
    'text' => [new Desc('string'), $texts],
];
$intFunctions = ['Add', 'Sub', 'Mul', 'Div', 'Mod', 'Min', 'Max'];
$comparisons = ['Equal', 'Unequal', 'Less', 'AtMost', 'Greater', 'AtLeast'];
$schema = Literals::jsonSchema()['properties'];
requireEqual('UInt8 literal', $schema['byte'], ['type' => 'integer', 'minimum' => 0, 'maximum' => 255]);
requireEqual('int bound', $schema['exact'], ['type' => 'integer', 'maximum' => 9007199254740993]);
requireEqual('wide bound', $schema['far'], ['type' => 'integer']);
requireEqual('Float literal', $schema['real'], ['type' => 'number']);
requireEqual('UInt8 value', new Literals(44, 9007199254740993, '100000000000000000001', 9007199254740992.0)->byte, 44);
foreach ([
    [43, 0,                0,                       0.0],
    [44, 9007199254740994, 0,                       0.0],
    [44, 0,                '100000000000000000002', 0.0],
    [44, 0,                0,                       NAN],
] as $fields) {
    requireEqual('rejected value', native(static fn(mixed ...$x) => new Literals(...$x), $fields)[0], 'thrown');
}
$cases = 0;
foreach ($intFunctions as $name) {
    $cases += grid('Grid', "int$name", ['int', 'int'], $int, $values);
}
foreach ($comparisons as $name) {
    $cases += grid('Grid', "int$name", ['int', 'int'], $bool, $values);
    $cases += grid('Grid', "float$name", ['float', 'float'], $bool, $values);
}
foreach (['floatAdd', 'floatSub', 'floatMul', 'floatDiv'] as $name) {
    $cases += grid('Grid', $name, ['float', 'float'], $float, $values);
}
foreach ([
    ['intNeg', ['int'], $int],
    ['intAbs', ['int'], $int],
    ['intSteps', ['int'], $int],
    ['intLimits', ['int'], $int],
    ['widenReturn', ['int'], $float],
    ['widenBranches', ['int', 'float'], $float],
    ['widenArgument', ['int'], $float],
    ['widenProperty', ['int'], $float],
    ['floatNeg', ['float'], $float],
    ['floatAbs', ['float'], $float],
    ['floatMatch', ['float'], $float],
    ['boolLogic', ['bool', 'bool'], $bool],
    ['boolOrder', ['bool', 'bool'], $int],
    ['boolElse', ['bool', 'bool'], $bool],
    ['shortCircuit', ['int', 'int'], $bool],
    ['lazyBranches', ['int', 'int'], $int],
    ['firstError', ['int', 'int'], $int],
    ['listIndex', ['ints', 'small'], $int],
    ['listCount', ['ints'], $int],
    ['listKeys', ['ints'], $int],
    ['listAppend', ['ints'], $listOf($int)],
    ['listNested', ['rows'], $float],
    ['pairs', ['pair'], $listOf($int)],
    ['nullable', ['nullable'], new Desc('option', a: $int)],
    ['loops', ['count'], $int],
    ['shade', ['shade', 'shade'], $int],
    ['words', ['words'], $int],
    ['wideValue', ['wide'], $int],
    ['wideKept', ['wide'], $bool],
    ['limited', ['int'], $int],
    ['model', ['real', 'small'], $float],
    ['texts', ['text', 'text'], $int],
] as [$name, $types, $result]) {
    $cases += grid('Grid', $name, $types, $result, $values);
}
$cases += grid('Names_Names', 'min', ['int'], $int, $values);
$cases += grid('Names_Names', 'names', ['bool', 'nullable', 'small', 'small', 'small'], $int, $values);
$cases += grid('Grid', 'wideSize', ['narrow'], $int, $values);
$cases += grid('Grid', 'wideSum', ['narrow'], $int, $values);
$cases += grid('Grid', 'wideClamp', ['wide', 'int'], $int, $values);
$cases += grid('Grid', 'wideLess', ['wide', 'int'], $bool, $values);
require_once dirname($argv[1]) . '/src/Names/Php.php';
foreach ([PHP_INT_MIN, -3, 0, PHP_INT_MAX] as $a) {
    $model = modelled('Names_difference', [$a], $int, true);
    requireEqual('difference', $model, native(App\Names\difference(...), [$a]), $a);
}
printf("PHP %s: %d calls of translated functions matched their models.\n", PHP_VERSION, $cases);
requireEqual('invalid UTF-8 strlen', strlen("\xff"), 1);
requireEqual('invalid UTF-8 equality', "\xff" === "\x80", false);
try {
    new LString("\xff");
    throw new RuntimeException('Lean strings accepted an invalid UTF-8 byte');
} catch (InvalidArgumentException) {
    echo "Invalid UTF-8 is outside the model input contract.\n";
}
echo 'PHP ', PHP_VERSION, ": model operations matched 2048 seeded random inputs per operation plus boundary cases.\n";
