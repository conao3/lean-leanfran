<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Embed;

use RuntimeException;
use stdClass;

/** The `php` section of the project's leanfran.manifest.json, which `leanfran --lang php sync` writes. */
final readonly class Manifest
{
    public const FILE = 'leanfran.manifest.json';

    /**
     * @param array<string, array{source: string, hash: string, files: list<string>}> $blocks
     * @param list<string> $files
     */
    private function __construct(
        public string $compiler,
        public string $support,
        public array $blocks,
        public array $files,
    ) {}

    /** Reads the `php` section, if the manifest has one. */
    public static function read(string $root): ?self
    {
        $path = "$root/" . self::FILE;
        if (!is_file($path)) {
            return null;
        }
        $data = Files::json($path);
        $languages = $data instanceof stdClass ? $data->languages ?? null : null;
        $section = $languages instanceof stdClass ? $languages->php ?? null : null;
        if ($section === null) {
            return null;
        }
        if (
            !$section instanceof stdClass
            || !is_string($section->compiler ?? null)
            || !is_string($section->support ?? null)
            || !is_array($section->blocks ?? null)
            || !is_array($section->files ?? null)
        ) {
            throw new RuntimeException("$path: invalid php section");
        }
        $blocks = [];
        foreach ($section->blocks as $entry) {
            if (
                !$entry instanceof stdClass
                || !is_string($entry->name ?? null)
                || !is_string($entry->source ?? null)
                || !is_string($entry->hash ?? null)
            ) {
                throw new RuntimeException("$path: invalid block in the php section");
            }
            $blocks[$entry->name] = [
                'source' => $entry->source,
                'hash' => $entry->hash,
                'files' => self::paths($path, $entry->files ?? null),
            ];
        }
        return new self($section->compiler, $section->support, $blocks, self::paths($path, $section->files));
    }

    /**
     * Lists every generated file of the section.
     *
     * @return list<string>
     */
    public function files(): array
    {
        $files = $this->files;
        foreach ($this->blocks as $entry) {
            array_push($files, ...$entry['files']);
        }
        return $files;
    }

    /** @return list<string> */
    private static function paths(string $path, mixed $files): array
    {
        if (!is_array($files)) {
            throw new RuntimeException("$path: invalid file list in the php section");
        }
        $paths = [];
        foreach ($files as $file) {
            if (!is_string($file)) {
                throw new RuntimeException("$path: invalid file list in the php section");
            }
            $paths[] = $file;
        }
        return $paths;
    }
}
