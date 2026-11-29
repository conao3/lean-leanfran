<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Embed;

use Conao3\Leanfran\Lean;
use Conao3\Leanfran\Verify\Check;
use JsonException;
use stdClass;
use Throwable;

/** Entry point that `leanfran --lang php sync|check|status` runs in the project to read its sources. */
final class Cli
{
    private const PLACE = 'php vendor/conao3/leanfran/bin/leanfran';

    private const COMMANDS = [
        'scan' => 'Print the Lean blocks and the #[Model] functions of the project as JSON.',
        'translate' => 'Print the Lean modules of the #[Model] functions of the project as JSON.',
    ];

    private const EXIT_CODES =
        'exit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), '
            . '252 invalid parameters, 254 input that cannot be converted, 255 other errors';

    private const INSTALL = "install the compiler of this release with nix profile install 'github:conao3/lean-leanfran/v%s#leanfran'";

    /** @param list<string> $args */
    public static function run(array $args): int
    {
        $command = array_shift($args);
        if (in_array($command, ['sync', 'check', 'status'], true)) {
            fwrite(
                STDERR,
                'leanfran: the leanfran compiler that ran this package is older than conao3/leanfran '
                . Lean::VERSION
                . '; '
                . sprintf(self::INSTALL, Lean::VERSION)
                . "\n",
            );
            return 255;
        }
        if ($command === null) {
            fwrite(STDERR, self::usage());
            return 252;
        }
        if (in_array($command, ['-h', '--help'], true)) {
            fwrite(STDOUT, self::usage());
            return 0;
        }
        if (!isset(self::COMMANDS[$command])) {
            return self::invalid(self::PLACE, "unknown command '$command'");
        }
        if (array_intersect(['-h', '--help'], $args) !== []) {
            fwrite(STDOUT, self::commandUsage($command));
            return 0;
        }
        $error = self::versions();
        if ($error !== null) {
            return self::fail(255, $error);
        }
        if ($args !== []) {
            return self::invalid(self::PLACE . " $command", "unknown option '$args[0]' for $command");
        }
        try {
            $input = json_decode((string) stream_get_contents(STDIN), flags: JSON_THROW_ON_ERROR);
        } catch (JsonException $error) {
            return self::fail(252, "the input of $command is not JSON: {$error->getMessage()}");
        }
        $root = $input instanceof stdClass ? $input->root ?? null : null;
        if (!is_string($root)) {
            return self::fail(252, "the input of $command must be an object with the string \"root\"");
        }
        $config = $input->config ?? new stdClass();
        if (!$config instanceof stdClass) {
            return self::fail(252, "\"config\" of the input of $command must be an object");
        }
        try {
            $result = $command === 'scan' ? Scan::run($root, $config) : Check::run($root, $config);
            fwrite(
                STDOUT,
                json_encode($result, JSON_THROW_ON_ERROR | JSON_UNESCAPED_SLASHES | JSON_UNESCAPED_UNICODE) . "\n",
            );
            return 0;
        } catch (EnvironmentError $error) {
            return self::fail(255, $error->getMessage());
        } catch (JsonException $error) {
            return self::fail(255, "$command: {$error->getMessage()}");
        } catch (Throwable $error) {
            $message = $error->getMessage();
            if (preg_match('~^([^:\n]+\.php:[0-9]+)(:[0-9]+)?: (.*)$~Ds', $message, $match) === 1) {
                $column = $match[2] === '' ? ':1' : $match[2];
                fwrite(STDERR, "$match[1]$column: error: $match[3]\n");
                return 254;
            }
            return self::fail(254, $message);
        }
    }

    private static function fail(int $code, string $message): int
    {
        fwrite(STDERR, "leanfran: $message\n");
        return $code;
    }

    private static function invalid(string $place, string $message): int
    {
        fwrite(STDERR, "leanfran: $message\nleanfran: see '$place --help'\n");
        return 252;
    }

    private static function usage(): string
    {
        $place = self::PLACE;
        $text = "usage: $place <command> [options]\n\ncommands:\n";
        foreach (self::COMMANDS as $name => $summary) {
            $text .= "  $name\n      $summary\n";
        }
        return (
            $text
            . "\nleanfran --lang php sync, leanfran --lang php check and leanfran --lang php status\n"
            . "start these commands in the Composer project.\n"
            . "\n`$place <command> --help` prints the options of a command.\n\n"
            . self::EXIT_CODES
            . "\n"
        );
    }

    private static function commandUsage(string $command): string
    {
        return (
            'usage: '
            . self::PLACE
            . " $command [options]\n\n"
            . self::COMMANDS[$command]
            . "\n\noptions:\n  --help, -h\n      Print this help.\n\n"
            . "The standard input is a JSON object with the directory of the project as \"root\"\n"
            . "and the [embed.php] table of leanfran.toml as \"config\".\n\n"
            . self::EXIT_CODES
            . "\n"
        );
    }

    private static function versions(): ?string
    {
        $install = sprintf(self::INSTALL, Lean::VERSION);
        foreach ([
            [
                'LEANFRAN_VERSION',
                'release version',
                Lean::VERSION,
                'use a compiler from the release of conao3/leanfran or update conao3/leanfran to the release of the compiler',
            ],
            [
                'LEANFRAN_GENERATOR_VERSION',
                'generator version',
                Lean::GENERATOR_VERSION,
                'rebuild the compiler from the source revision of conao3/leanfran',
            ],
            [
                'LEANFRAN_LEAN_VERSION',
                'Lean version',
                Lean::LEAN_VERSION,
                'use a compiler built with the Lean version of the release of conao3/leanfran',
            ],
        ] as [$variable, $name, $expected, $fix]) {
            $actual = getenv($variable);
            if ($actual === false || $actual === '') {
                return 'run leanfran --lang php sync, check or status in the Composer project';
            }
            if ($actual !== $expected) {
                return "compiler $name \"$actual\", expected $expected; $fix, or $install";
            }
        }
        return null;
    }
}
