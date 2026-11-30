<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Embed;

use Conao3\Leanfran\Lean;

/** Checks generated output without invoking the Lean toolchain. */
final class Status
{
    private const MODULE = 'LeanPhpEmbed.B';

    /**
     * Lists generated files that leanfran.manifest.json does not track: those of output directories that
     * no current block owns.
     *
     * @return list<string>
     */
    public static function stray(Project $project): array
    {
        $tracked = array_fill_keys(Manifest::read($project->root)?->files() ?? [], true);
        $current = [];
        foreach ($project->blocks as $block) {
            $current[$block->output] = true;
        }
        $outputs = [];
        $stray = [];
        foreach (self::candidates($project) as $file) {
            $dir = dirname($file);
            if ($dir === $project->root) {
                continue;
            }
            $module = basename($file) === 'Functions.php' ? self::embeddedModule($file) : null;
            if ($module !== null && self::owns($dir, $module)) {
                $outputs[substr($dir, strlen($project->root) + 1)] = $module;
            }
        }
        foreach ($outputs as $path => $module) {
            if (isset($current[$path])) {
                continue;
            }
            foreach (self::generated("$project->root/$path", $module) as $file) {
                if (!isset($tracked["$path/$file"])) {
                    $stray[] = "$path/$file";
                }
            }
        }
        $stray = array_values(array_unique($stray));
        sort($stray, SORT_STRING);
        return $stray;
    }

    /**
     * Reports stale blocks, removed blocks and missing generated files recorded in leanfran.manifest.json.
     * `leanfran --lang php status` also compares the settings of leanfran.toml.
     *
     * @return list<string>
     */
    public static function changes(Project $project): array
    {
        $manifest = Manifest::read($project->root);
        $fresh =
            $manifest !== null
            && $manifest->compiler === Lean::GENERATOR_VERSION . '/' . Lean::LEAN_VERSION
            && $manifest->support === '';
        $changes = [];
        $names = [];
        foreach ($project->blocks as $block) {
            $names[$block->name] = true;
            $entry = $manifest?->blocks[$block->name] ?? null;
            if ($entry === null || !$fresh || $entry['hash'] !== $project->digest($block)) {
                $changes[] = "$block->name: stale";
            }
            foreach ($entry['files'] ?? [] as $file) {
                if (!is_file("$project->root/$file")) {
                    $changes[] = "$block->name: missing $file";
                }
            }
        }
        foreach ($manifest->files ?? [] as $file) {
            if (!is_file("$project->root/$file")) {
                $changes[] = "php: missing $file";
            }
        }
        foreach (array_keys($manifest->blocks ?? []) as $name) {
            if (!isset($names[$name])) {
                $changes[] = "$name: removed";
            }
        }
        sort($changes, SORT_STRING);
        return $changes;
    }

    /** @return iterable<string> */
    private static function candidates(Project $project): iterable
    {
        yield from Files::walk($project->root, stopAtPackages: true);
        foreach ($project->dirs as $dir) {
            yield from Files::walk($dir);
        }
    }

    /** Tests whether a directory is the output of the block of a Lean module. */
    private static function owns(string $dir, string $module): bool
    {
        $block = (string) hex2bin(substr($module, strlen(self::MODULE)));
        return $block !== '' && basename($dir) === substr($block, (int) strrpos('\\' . $block, '\\'));
    }

    /** The Lean module of the block that a file was generated from. */
    private static function embeddedModule(string $file): ?string
    {
        $header = Files::generatedHeader($file);
        return $header !== null
        && preg_match('/ from (LeanPhpEmbed\.B(?:[0-9a-f]{2})+)\. DO NOT EDIT\./', $header, $match) === 1
            ? $match[1]
            : null;
    }

    /** @return list<string> */
    private static function generated(string $dir, string $module): array
    {
        $files = [];
        foreach (Files::entries($dir) as $path) {
            $name = basename($path);
            if ($name === 'Internal' && is_dir($path) && !is_link($path)) {
                foreach (Files::entries($path) as $child) {
                    if (self::embeddedModule($child) === $module) {
                        $files[] = 'Internal/' . basename($child);
                    }
                }
            } elseif (self::embeddedModule($path) === $module) {
                $files[] = $name;
            }
        }
        return $files;
    }
}
