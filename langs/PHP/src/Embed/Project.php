<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Embed;

use Conao3\Leanfran\Lean;
use RuntimeException;
use stdClass;

/** The sources and dependency graph of Lean blocks. */
final class Project
{
    /**
     * @param array<string, Block> $blocks
     * @param list<string> $sources
     * @param list<string> $dirs
     * @param array<string, array<string, string>> $models
     * @param array<string, string> $hashes
     */
    private function __construct(
        public readonly string $root,
        public readonly array $blocks,
        public readonly array $sources,
        public readonly array $dirs,
        public readonly array $models,
        private array $hashes = [],
    ) {}

    /** Scans the directories of the `[embed.php]` table, or those of `autoload.psr-4` without `paths`. */
    public static function load(string $dir, stdClass $config): self
    {
        $root = self::root($dir);
        $explicit = $config->paths ?? null;
        $field = $explicit === null ? 'composer.json: autoload.psr-4' : 'leanfran.toml: [embed.php] paths';
        $paths = $explicit === null ? self::autoloaded($root) : self::paths($explicit, $field);
        $files = [];
        $dirs = [];
        self::settings("$root/composer.json", 'composer.json');
        foreach ($paths as $path) {
            $candidate = str_starts_with($path, '/') ? $path : "$root/$path";
            $resolved = realpath($candidate);
            if (!file_exists($candidate) && !is_link($candidate)) {
                continue;
            }
            if ($resolved === false || !is_dir($resolved) || !str_starts_with("$resolved/", "$root/")) {
                throw new RuntimeException("$field must contain directories in the project: $path");
            }
            for ($parent = $resolved; $parent !== $root; $parent = dirname($parent)) {
                self::settings("$parent/composer.json", substr($parent, strlen($root) + 1) . '/composer.json');
            }
            $dirs[] = $resolved;
            foreach (Files::walk($resolved) as $from) {
                if (str_ends_with($from, '.php')) {
                    $files[$from] = true;
                }
            }
        }
        return self::build($root, $files, $dirs);
    }

    /**
     * Reads the files that the last `sync` found a block in, and one more file.
     *
     * @param list<string> $sources
     */
    public static function fromSources(string $root, array $sources, string $file): self
    {
        $root = self::root($root);
        $files = [];
        foreach ($sources as $source) {
            if (is_file("$root/$source")) {
                $files["$root/$source"] = true;
            }
        }
        $resolved = realpath($file);
        if ($resolved === false || !str_starts_with($resolved, "$root/")) {
            throw new RuntimeException("$file is outside the project $root");
        }
        $files[$resolved] = true;
        return self::build($root, $files, []);
    }

    private static function root(string $dir): string
    {
        $root = realpath($dir);
        if ($root === false) {
            throw new RuntimeException("not a directory: $dir");
        }
        return $root;
    }

    /** @return list<string> */
    private static function autoloaded(string $root): array
    {
        if (!is_file("$root/composer.json")) {
            throw new RuntimeException("no composer.json in $root; set paths of [embed.php] in leanfran.toml");
        }
        $composer = self::object(Files::json("$root/composer.json"), 'the file');
        $autoload = self::object($composer->autoload ?? new stdClass(), 'autoload');
        $psr = self::object($autoload->{'psr-4'} ?? new stdClass(), 'autoload.psr-4');
        $paths = [];
        foreach (get_object_vars($psr) as $value) {
            array_push($paths, ...is_string($value) ? [$value] : self::paths($value, 'composer.json: autoload.psr-4'));
        }
        return $paths;
    }

    private static function settings(string $file, string $name): void
    {
        $composer = is_file($file) ? Files::json($file) : null;
        $extra = $composer instanceof stdClass ? $composer->extra ?? null : null;
        if ($extra instanceof stdClass && property_exists($extra, 'leanfran')) {
            throw new RuntimeException("$name: move the leanfran settings to leanfran.toml ([embed.php])");
        }
    }

    /**
     * @param array<string, true> $files
     * @param list<string> $dirs
     */
    private static function build(string $root, array $files, array $dirs): self
    {
        ksort($files, SORT_STRING);
        $blocks = [];
        $outputs = [];
        $sources = [];
        foreach (array_keys($files) as $from) {
            if (Files::generated($from)) {
                continue;
            }
            $file = substr($from, strlen($root) + 1);
            $sources[] = $file;
            foreach (Scanner::scan($file, Files::read($from)) as $block) {
                $key = strtolower($block->name);
                if (isset($blocks[$key])) {
                    throw new RuntimeException($block->location() . ": duplicate Lean block $block->name");
                }
                $output = strtolower($block->output);
                if (isset($outputs[$output])) {
                    throw new RuntimeException(
                        $block->location() . ": output directory is shared by $block->name and {$outputs[$output]}",
                    );
                }
                $blocks[$key] = $block;
                $outputs[$output] = $block->name;
            }
        }
        $collector = null;
        $models = [];
        foreach ($blocks as $key => $block) {
            $models[$key] = $block->models === [] ? [] : ($collector ??= new Models($root))->block($block);
        }
        $project = new self($root, $blocks, $sources, $dirs, $models);
        foreach ($blocks as $block) {
            $project->hash($block, []);
        }
        return $project;
    }

    /** Returns the hash of a block and its transitive inputs. */
    public function digest(Block $block): string
    {
        return $this->hashes[strtolower($block->name)];
    }

    /** Returns the key that the generated trait of a block compares with the block of the loaded class. */
    public function key(Block $block): string
    {
        $uses = array_map($this->key(...), array_column($this->dependencies($block), null, 'name'));
        return Freshness::key($block->source->text, $block->imports, $uses, $block->models);
    }

    /**
     * Resolves and deduplicates the direct block dependencies.
     *
     * @return array<string, Block>
     */
    public function dependencies(Block $block): array
    {
        $dependencies = [];
        foreach ($block->uses as $name) {
            $key = strtolower($name);
            $dependencies[$key] = $this->blocks[$key] ?? throw new RuntimeException(
                $block->location() . ": Lean block $block->name uses unknown block $name",
            );
        }
        return $dependencies;
    }

    /**
     * Returns all dependencies for resolving external public types.
     *
     * @return array<string, Block>
     */
    public function typeDependencies(Block $block): array
    {
        $deps = [];
        $this->collectTypes($block, $deps);
        return $deps;
    }

    /** @param array<string, Block> $deps */
    private function collectTypes(Block $block, array &$deps): void
    {
        foreach ($this->dependencies($block) as $key => $dep) {
            if (!isset($deps[$key])) {
                $deps[$key] = $dep;
                $this->collectTypes($dep, $deps);
            }
        }
    }

    /** @param array<string, true> $visiting */
    private function hash(Block $block, array $visiting): string
    {
        $key = strtolower($block->name);
        if (isset($this->hashes[$key])) {
            return $this->hashes[$key];
        }
        if (isset($visiting[$key])) {
            throw new RuntimeException($block->location() . ": cyclic Lean block dependency on $block->name");
        }
        $visiting[$key] = true;
        $uses = [];
        foreach ($this->dependencies($block) as $dependency) {
            $uses[$dependency->name] = $this->hash($dependency, $visiting);
        }
        return $this->hashes[$key] = hash('sha256', json_encode([
            'source' => $block->source->text,
            'imports' => $block->imports,
            'uses' => $uses,
            'models' => $this->models[$key],
            'settings' => [
                'module' => $block->module,
                'php_namespace' => $block->name,
                'facade' => 'Functions',
                'facade_kind' => 'trait',
            ],
            'generator_version' => Lean::GENERATOR_VERSION,
            'lean-toolchain' => 'leanprover/lean4:v' . Lean::LEAN_VERSION,
        ], JSON_THROW_ON_ERROR));
    }

    /** @return list<string> */
    private static function paths(mixed $value, string $field): array
    {
        if (!is_array($value) || !array_is_list($value)) {
            throw new RuntimeException("$field must be a list of paths");
        }
        $paths = [];
        foreach ($value as $path) {
            if (!is_string($path) || str_contains($path, "\0")) {
                throw new RuntimeException("$field must contain paths");
            }
            $paths[] = $path;
        }
        return $paths;
    }

    private static function object(mixed $value, string $field): stdClass
    {
        if (!$value instanceof stdClass) {
            throw new RuntimeException("composer.json: $field must be an object");
        }
        return $value;
    }
}
