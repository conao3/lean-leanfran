<?php

declare(strict_types=1);

use App\Calc;
use App\Color;
use App\Properties;
use Conao3\Leanfran\Embed\Project;
use Conao3\Leanfran\ValidationError;
use Conao3\Leanfran\Verify;
use Conao3\Leanfran\Verify\Inputs;
use Conao3\Leanfran\Verify\Objects;
use Conao3\Leanfran\Verify\PropertyFailure;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\TestCase;

final class PropertiesTest extends TestCase
{
    public function testClassAndFunctionMatchTheirSpecs(): void
    {
        Verify::checkModel(Properties::identity(...));
        Verify::checkClass(Calc::class);
        require_once __DIR__ . '/../src/Functions.php';
        Verify::checkModel(App\increment(...));
        self::assertSame(3, App\increment(2));
    }

    public function testClassWithoutModelsFails(): void
    {
        $this->expectException(InvalidArgumentException::class);
        $this->expectExceptionMessage('no declared model methods');
        Verify::checkClass(stdClass::class);
    }

    public function testOffByOneReportsTheCounterexample(): void
    {
        try {
            Verify::checkModel([Properties::class, 'offByOne'], seed: 23);
            self::fail('Expected the offset boundary to fail');
        } catch (PropertyFailure $error) {
            self::assertSame('App\\Properties\\offByOne', $error->function);
            self::assertSame('refines', $error->label);
            self::assertSame(23, $error->seed);
            self::assertSame([0, 0, 0], $error->input);
            self::assertSame(-1, $error->actual);
            self::assertSame(0, $error->expected);
            self::assertSame(0, $error->run);
            self::assertSame(
                "App\\Properties\\offByOne [refines]: mismatch (seed 23, run 0)\n"
                . "  input: x=0, lo=0, hi=0\n"
                . '  expected: 0, got: -1',
                $error->getMessage(),
            );
        }
    }

    public function testClassReportsMultipleCounterexamples(): void
    {
        try {
            Verify::checkClass(Properties::class);
            self::fail('Expected the modeled methods to fail');
        } catch (RuntimeException $error) {
            self::assertStringContainsString('Properties\\offByOne [refines]: mismatch', $error->getMessage());
            self::assertStringContainsString('Properties\\throwsAbove [refines]: mismatch', $error->getMessage());
        }
    }

    public function testConstructorProgrammingErrorsAreNotRejectedInputs(): void
    {
        $objects = new Objects(Project::load(dirname(__DIR__), new stdClass()));
        $type = $objects->type(RejectsInput::class);
        $inputs = new Inputs($objects, 1);
        try {
            $inputs->build([$type], [['value' => 0]]);
            self::fail('Expected a rejected input');
        } catch (ValidationError $error) {
            self::assertStringContainsString('value rejected', $error->getMessage());
        }

        $this->expectException(TypeError::class);
        $this->expectExceptionMessage('constructor bug');
        $inputs->build([$type], [['value' => 1]]);
    }

    public function testEnvironmentSetsTheDefaultsOfRunsAndSeed(): void
    {
        try {
            putenv('LEANFRAN_RUNS=7');
            putenv('LEANFRAN_SEED=29');
            Properties::$observed = [];
            Verify::checkModel(Properties::record(...));
            $environment = Properties::$observed;
            self::assertCount(7, $environment);
            Properties::$observed = [];
            Verify::checkModel(Properties::record(...), runs: 5);
            self::assertSame(array_slice($environment, 0, 5), Properties::$observed);
            try {
                Verify::checkModel(Properties::offByOne(...));
                self::fail('Expected the offset boundary to fail');
            } catch (PropertyFailure $error) {
                self::assertSame(29, $error->seed);
            }
            putenv('LEANFRAN_RUNS=1');
            Properties::$observed = [];
            Verify::checkModel(Properties::record(...), seed: 31);
            self::assertCount(1, Properties::$observed);
            putenv('LEANFRAN_RUNS');
            putenv('LEANFRAN_SEED');
            Properties::$observed = [];
            Verify::checkModel(Properties::record(...));
            $default = Properties::$observed;
            self::assertCount(200, $default);
            Properties::$observed = [];
            Verify::checkModel(Properties::record(...), seed: 1);
            self::assertSame($default, Properties::$observed);
        } finally {
            putenv('LEANFRAN_RUNS');
            putenv('LEANFRAN_SEED');
            Properties::$observed = [];
        }
    }

    #[DataProvider('invalidSettings')]
    public function testEnvironmentMustHoldNumbers(string $name, string $value): void
    {
        $range = $name === 'LEANFRAN_RUNS' ? '1 and 2147483647' : '0 and 9223372036854775807';
        $this->expectException(InvalidArgumentException::class);
        $this->expectExceptionMessage("leanfran: $name must be a decimal number between $range (got \"$value\")");
        try {
            putenv("$name=$value");
            Verify::checkModel(Properties::record(...));
        } finally {
            putenv($name);
        }
    }

    /** @return list<array{string, string}> */
    public static function invalidSettings(): array
    {
        return [
            ['LEANFRAN_RUNS', 'many'],
            ['LEANFRAN_RUNS', '1.5'],
            ['LEANFRAN_RUNS', '-1'],
            ['LEANFRAN_RUNS', '+5'],
            ['LEANFRAN_RUNS', ' 5'],
            ['LEANFRAN_RUNS', '0'],
            ['LEANFRAN_RUNS', '2147483648'],
            ['LEANFRAN_SEED', '0x10'],
            ['LEANFRAN_SEED', '-1'],
            ['LEANFRAN_SEED', '9223372036854775808'],
        ];
    }

    public function testArgumentsHaveTheRangesOfTheVariables(): void
    {
        foreach ([['runs' => 0], ['seed' => -1]] as $arguments) {
            try {
                Verify::checkModel(Properties::record(...), ...$arguments);
                self::fail('Expected an error');
            } catch (InvalidArgumentException $error) {
                $name = array_key_first($arguments);
                self::assertStringStartsWith("leanfran: $name must be a decimal number between ", $error->getMessage());
                self::assertStringEndsWith(" (got {$arguments[$name]})", $error->getMessage());
            }
        }
        try {
            putenv('LEANFRAN_RUNS=007');
            putenv('LEANFRAN_SEED=9223372036854775807');
            Verify::checkModel(Properties::offByOne(...));
            self::fail('Expected the offset boundary to fail');
        } catch (PropertyFailure $error) {
            self::assertSame(PHP_INT_MAX, $error->seed);
        } finally {
            putenv('LEANFRAN_RUNS');
            putenv('LEANFRAN_SEED');
        }
    }

    public function testRunsCountTheInputsThatSatisfyRequires(): void
    {
        Properties::$observed = [];
        try {
            Verify::checkModel(Properties::late(...));
            self::fail('Expected the late failure');
        } catch (PropertyFailure $error) {
            self::assertGreaterThan(20, count(Properties::$observed));
            $late = array_find_key(
                Properties::$observed,
                static fn(array $input, int $run): bool => $run >= 20 && $input[0] > $input[2],
            );
            self::assertSame($late, $error->run);
        }
        Properties::$observed = [];
    }

    public function testSameSeedProducesTheSameValidInputs(): void
    {
        Verify::checkModel(Properties::record(...), runs: 200, seed: 29);
        $first = Properties::$observed;
        Properties::$observed = [];
        Verify::checkModel(Properties::record(...), runs: 200, seed: 29);
        self::assertSame($first, Properties::$observed);
        Properties::$observed = [];
        Verify::checkModel(Properties::record(...), runs: 200, seed: 31);
        self::assertNotSame($first, Properties::$observed);

        self::assertCount(200, $first);
        self::assertContains(PHP_INT_MIN, array_column($first, 0));
        self::assertContains(PHP_INT_MAX, array_column($first, 0));
        self::assertContains('', array_column($first, 2));
        self::assertContains('é', array_column($first, 2));
        foreach (['1.7976931348623157E+308', 'NAN', 'INF', '-INF', '-0.0', '5.0E-324'] as $float) {
            self::assertContains($float, array_column($first, 3));
        }
        self::assertContains([-1, -1], array_column($first, 5));
        self::assertContains(null, array_column($first, 4));
        self::assertContains([], array_column($first, 5));
        self::assertContains([1], array_column($first, 5));
        self::assertContains([1, 'a'], array_column($first, 6));
        self::assertContains(Color::Red, array_column($first, 7));
        self::assertContains(Color::Blue, array_column($first, 7));
        foreach ($first as [, , $text, , , , , , , $lo, $hi]) {
            self::assertSame(1, preg_match('//u', $text));
            self::assertLessThanOrEqual(0, gmp_cmp($lo, $hi));
        }
        self::assertContains('18446744073709551616', [...array_column($first, 9), ...array_column($first, 10)]);
    }

    public function testImpossiblePreconditionReportsTheAcceptedCount(): void
    {
        $this->expectExceptionMessage('App\Properties\rejected: only 0 of 3 inputs satisfied requires (seed 7)');
        Verify::checkModel(Properties::rejected(...), runs: 3, seed: 7);
    }

    public function testOverflowIsReportedWithTheExactLeanResult(): void
    {
        try {
            Verify::checkModel(Properties::uncheckedAdd(...));
            self::fail('Expected PHP integer overflow to fail');
        } catch (PropertyFailure $error) {
            self::assertSame('refines', $error->label);
            self::assertSame([1, PHP_INT_MAX], $error->input);
            self::assertInstanceOf(TypeError::class, $error->actual);
            self::assertSame($error->actual, $error->getPrevious());
            self::assertInstanceOf(GMP::class, $error->expected);
            self::assertSame('9223372036854775808', gmp_strval($error->expected));
            self::assertStringContainsString(
                'expected: 9223372036854775808, got: failed: TypeError: ',
                $error->getMessage(),
            );
        }
    }

    /** @param list<string> $lines */
    #[DataProvider('counterexamples')]
    public function testCounterexamplesShrink(string $method, array $lines): void
    {
        foreach ([1, 2] as $_) {
            try {
                Verify::checkModel([Properties::class, $method], seed: 1);
                self::fail('Expected a counterexample');
            } catch (PropertyFailure $error) {
                self::assertSame("App\\Properties\\$method " . implode("\n  ", $lines), $error->getMessage());
            }
        }
    }

    /** @return list<array{string, list<string>}> */
    public static function counterexamples(): array
    {
        return [
            ['refinesWrong', ['[refines]: mismatch (seed 1, run 2)', 'input: x=102', 'expected: 103, got: 102']],
            [
                'ensuresWrong',
                [
                    '[at_least]: atLeast does not hold (seed 1, run 2)',
                    'input: x=102',
                    'result: 101',
                ],
            ],
            [
                'throwsAbove',
                [
                    '[refines]: mismatch (seed 1, run 2)',
                    'input: x=102',
                    'expected: 103, got: failed: DomainException: too big',
                ],
            ],
            ['notANumber', ['[refines]: mismatch (seed 1, run 7)', 'input: x=NAN', 'expected: NAN, got: 0.0']],
            ['infinite', ['[refines]: mismatch (seed 1, run 8)', 'input: x=INF', 'expected: INF, got: 0.0']],
            ['negativeZero', ['[refines]: mismatch (seed 1, run 6)', 'input: x=-0.0', 'expected: -0.0, got: 0.0']],
            [
                'throughFloat',
                [
                    '[refines]: mismatch (seed 1, run 7)',
                    'input: n=9007199254740993',
                    'expected: 9007199254740993, got: 9007199254740992',
                ],
            ],
            [
                'low',
                [
                    '[refines]: mismatch (seed 1, run 42)',
                    "input: bounds=\\App\\Calc\\Bounds::__set_state(array(\n   'lo' => -9223372036854775809,\n   'hi' => 0,\n))",
                    'expected: -9223372036854775809, got: failed: TypeError: App\Properties::low():'
                        . ' Return value must be of type int, GMP returned',
                ],
            ],
            [
                'sameBoxes',
                [
                    '[refines]: mismatch (seed 1, run 0)',
                    "input: a=\\App\\Box::__set_state(array(\n   'value' => 0,\n)),"
                        . " b=\\App\\Box::__set_state(array(\n   'value' => 0,\n))",
                    'expected: true, got: false',
                ],
            ],
            [
                'distinct',
                [
                    '[refines]: mismatch (seed 1, run 2)',
                    "input: xs=array (\n  0 => -1,\n  1 => -1,\n)",
                    'expected: 2, got: 1',
                ],
            ],
            ['twoEnsures', ['[positive]: positive does not hold (seed 1, run 3)', 'input: x=101', 'result: -1']],
            [
                'specPanics',
                [
                    '[refines]: the spec failed (seed 1, run 2)',
                    'input: x=102',
                    'error: panic: too big',
                ],
            ],
            [
                'emptyList',
                [
                    '[refines]: the spec failed (seed 1, run 0)',
                    'input: xs=array (' . "\n)",
                    'error: panic: invalid index',
                ],
            ],
        ];
    }

    public function testStringsHaveCharactersAboveTheBasicPlane(): void
    {
        try {
            Verify::checkModel(Properties::bytes(...));
            self::fail('Expected a counterexample');
        } catch (PropertyFailure $error) {
            self::assertSame([4, 3], [$error->actual, $error->expected]);
            self::assertMatchesRegularExpression('/\A[\x{10000}-\x{10FFFF}]\z/u', $error->input[0]);
            self::assertMatchesRegularExpression(
                '/\AApp\\\\Properties\\\\bytes \[refines\]: mismatch \(seed 1, run \d+\)\n/',
                $error->getMessage(),
            );
        }
    }

    public function testEachPartOfAnInputShrinks(): void
    {
        try {
            Verify::checkModel(Properties::wrongRecord(...), runs: 1_000_000);
            self::fail('Expected a counterexample');
        } catch (PropertyFailure $error) {
            [$i, $bool, $text, $float, $option, $list, $tuple, $color, $box, $bounds] = $error->input;
            self::assertSame([0, true, 'a', 3.0, 0, [0, 0], [-8, ''], Color::Blue, 31, 0, 6], [
                $i,
                $bool,
                $text,
                $float,
                $option,
                $list,
                $tuple,
                $color,
                $box->value,
                $bounds->lo,
                $bounds->hi,
            ]);
        }
    }

    public function testPostconditionReportsItsLabelAndResult(): void
    {
        try {
            Verify::checkModel(Properties::badPostcondition(...));
            self::fail('Expected the postcondition to fail');
        } catch (PropertyFailure $error) {
            self::assertSame('in_range', $error->label);
            self::assertSame(1, $error->actual);
            self::assertFalse($error->predicate);
            self::assertTrue($error->expected);
            self::assertMatchesRegularExpression(
                '/\AApp\\\\Properties\\\\badPostcondition \[in_range\]: inRange does not hold \(seed 1, run \d+\)\n'
                . '  input: x=-?\d+, lo=-?\d+, hi=-?\d+\n  result: 1\z/',
                $error->getMessage(),
            );
        }
    }

    public function testThrowingWithOnlyAnEnsuresClauseIsACounterexample(): void
    {
        try {
            Verify::checkModel(Properties::throwing(...));
            self::fail('Expected the exception to fail the check');
        } catch (PropertyFailure $error) {
            self::assertSame('in_range', $error->label);
            self::assertInstanceOf(DomainException::class, $error->actual);
            self::assertFalse($error->predicate);
            self::assertMatchesRegularExpression(
                '/\AApp\\\\Properties\\\\throwing \[in_range\]: inRange does not hold \(seed 1, run 0\)\n'
                . '  input: x=-?\d+, lo=-?\d+, hi=-?\d+\n  result: failed: DomainException: example failure\z/',
                $error->getMessage(),
            );
        }
    }
}

final readonly class RejectsInput
{
    public function __construct(
        public int $value,
    ) {
        if ($value === 0) {
            throw new DomainException('value rejected');
        }
        if ($value === 1) {
            throw new TypeError('constructor bug');
        }
    }
}
