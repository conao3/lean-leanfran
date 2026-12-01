<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Embed;

use Composer\Autoload\ClassLoader;
use Conao3\Leanfran\LeanBlockStale;

/** Stops a program for a Lean block that is out of date, or runs `sync` with LEANFRAN_AUTO_SYNC=1. */
final class Stale
{
    /** @var array<string, true> */
    private static array $synced = [];

    /** Handles a block whose generated PHP is missing or came from other content. */
    public static function stop(string $name, ?string $file): void
    {
        if ($file === null || getenv('LEANFRAN_AUTO_SYNC') !== '1') {
            throw new LeanBlockStale("leanfran: the Lean block $name is out of date; run 'leanfran --lang php sync'");
        }
        $root = Files::root((string) realpath($file)) ?? throw new LeanBlockStale(
            'leanfran: no leanfran.toml or composer.json in ' . dirname($file) . ' or a directory above it',
        );
        if (isset(self::$synced[$root])) {
            return;
        }
        self::$synced[$root] = true;
        try {
            self::sync($root);
        } catch (LeanBlockStale $failure) {
            unset(self::$synced[$root]);
            throw $failure;
        }
        file_put_contents(
            'php://stderr',
            "leanfran: regenerated the Lean block $name of $root; the generated PHP takes effect when the program starts again\n",
        );
    }

    /** Tests whether the program runs the PHP that `sync` replaced. */
    public static function replaced(string $root): bool
    {
        return isset(self::$synced[$root]);
    }

    /** Handles a Lean block without its generated trait. */
    public static function missing(string $class): void
    {
        $name = substr($class, 0, -strlen('\\Functions'));
        foreach (spl_autoload_functions() as $loader) {
            $found = is_array($loader) && $loader[0] instanceof ClassLoader ? $loader[0]->findFile($name) : false;
            $file = $found === false ? false : realpath($found);
            if ($file === false) {
                continue;
            }
            $trait = dirname($file) . '/' . substr($name, (int) strrpos('\\' . $name, '\\')) . '/Functions.php';
            if (
                is_file($trait)
                || !array_any(
                    Scanner::scan($file, Files::read($file)),
                    static fn(Block $block): bool => strcasecmp($block->name, $name) === 0,
                )
            ) {
                return;
            }
            self::stop($name, $file);
            if (is_file($trait)) {
                require_once $trait;
            }
            return;
        }
    }

    /** Loads the generated PHP of the project, which the program keeps using, and replaces it. */
    private static function sync(string $root): void
    {
        $cli = self::compiler() ?? throw new LeanBlockStale(
            'leanfran: LEANFRAN_AUTO_SYNC=1 needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)',
        );
        foreach (Manifest::read($root)->blocks ?? [] as $name => $block) {
            $dir = dirname($block['source']);
            $output = ($dir === '.' ? '' : "$dir/") . substr($name, (int) strrpos('\\' . $name, '\\')) . '/';
            foreach ($block['files'] as $file) {
                if (str_starts_with($file, $output) && is_file("$root/$file")) {
                    class_exists($name . '\\' . strtr(substr($file, strlen($output), -strlen('.php')), '/', '\\'));
                }
            }
        }
        $process = proc_open([$cli, '--lang', 'php', 'sync', '--dir', $root], [], $pipes, null, [
            ...getenv(),
            'LEANFRAN_AUTO_SYNC' => '0',
        ]);
        $code = $process === false ? -1 : proc_close($process);
        if ($code !== 0) {
            throw new LeanBlockStale("leanfran: `leanfran --lang php sync --dir $root` failed (exit $code)");
        }
    }

    private static function compiler(): ?string
    {
        $override = getenv('LEANFRAN_CLI');
        if ($override !== false && $override !== '') {
            return $override;
        }
        foreach (explode(PATH_SEPARATOR, (string) getenv('PATH')) as $dir) {
            $candidate = ($dir === '' ? '.' : $dir) . '/leanfran';
            if (is_file($candidate) && is_executable($candidate)) {
                return $candidate;
            }
        }
        return null;
    }
}
