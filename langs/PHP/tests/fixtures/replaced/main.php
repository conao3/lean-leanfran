<?php

declare(strict_types=1);

namespace App;

require __DIR__ . '/vendor/autoload.php';

/** The functions that the generated PHP entered. */
final class Trace
{
    /** @var list<string> */
    public static array $entered = [];
}

function show(string $name, mixed ...$args): void
{
    Trace::$entered = [];
    $method = str_replace('Spec::', '', $name);
    $result = ($method === $name ? Calc::$name(...) : Spec::$method(...))(...$args);
    echo $name, ' ', text($args), ' = ', text($result), rtrim(' <- ' . implode(' ', Trace::$entered), ' <-'), "\n";
}

function text(mixed $value): string
{
    return match (true) {
        $value instanceof \GMP => gmp_strval($value),
        $value instanceof \BackedEnum => (string) $value->value,
        is_object($value) => 'Pt' . text(array_values(get_object_vars($value))),
        is_array($value) => '[' . implode(', ', array_map(text(...), $value)) . ']',
        default => (string) json_encode($value),
    };
}

$big = gmp_pow(2, 70);
if (class_exists(Lost::class) && Lost::direct(5) !== 5) {
    throw new \RuntimeException('The direct call of Lost changed the argument.');
}

show('sumTo', 10);
show('twice', 10);
show('double', 10);
show('quadruple', 10);
show('sums', [1, 2, $big]);
show('firstOr', [7, 8], 3);
show('firstTwice', [], 3);
show('swap', new Calc\Pt(1, 2));
show('rotate', new Calc\Pt(1, 2));
show('oppositeTwice', Calc\Color::Red);
show('flip', [1, 'a']);
show('flipTwice', [1, 'a']);
show('greetTwice', 'é😀');
show('same', null);
show('sameTwice', 4);
show('sizeTwice', [1, 2]);
show('negateTwice', true);
show('answerTwice');

show('twice', $big);
show('twice', gmp_neg($big));
show('firstOr', [$big], 3);
show('firstOr', [1], $big);
show('sameTwice', $big);
show('flipTwice', [$big, 'a']);
show('rotate', new Calc\Pt($big, 1));
show('sizeTwice', [$big]);

show('Spec::cap', 12);
show('Spec::capTwice', 12);
show('Spec::floorTwice', -1);
show('Spec::same', 7);
show('Spec::sameTwice', 7);
show('Spec::otherTwice', 8);
show('Spec::namedTwice', 9);
show('Spec::lostTwice', 5);
show('Spec::floatTwice', 0.5);
show('Spec::ofOptionTwice', 1);
show('Spec::ofOptionTwice', null);
show('Spec::nestedTwice', 1);
show('Spec::positiveOrTwice', 0);
show('Spec::boxedTwice', 7);
show('Spec::boxedTwice', 101);
show('Spec::firsts', [3, 4]);
show('Spec::allPositive', [1, 2]);
show('Spec::allPositive', [1, $big]);
show('Spec::smallValue', new Spec\Small(4));
show('Spec::swapped', new Calc\Pt(1, 2));
show('Spec::sumCap', 2);
