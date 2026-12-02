<?php

declare(strict_types=1);

namespace Conao3\Leanfran\Verify;

use Conao3\Leanfran\Embed\Files;
use Conao3\Leanfran\Embed\Models;
use Conao3\Leanfran\Embed\PhpDocType;
use Conao3\Leanfran\Embed\Project;
use RuntimeException;

/** Hashes the inputs that `leanfran --lang php status` compares with leanfran.lock. */
final class Lock
{
    /** Hashes a model's declaration, the value types and the functions that it names and the block that holds its specs. */
    public static function digest(Project $project, Discover $discovery, ValueTypes $types, string $key): string
    {
        $model = $discovery->models[$key];
        $block = $model->block;
        return hash('sha256', implode("\n", [
            $model->digest(),
            $types->digest($model),
            serialize($discovery->fallbacks($model)),
            $block === null ? '' : $project->digest($block),
        ]));
    }

    /** Hashes the translator sources. */
    public static function inputs(): string
    {
        $inputs = [];
        foreach ([
            Translate::class,
            Signature::class,
            Objects::class,
            Type::class,
            Declaration::class,
            Discover::class,
            Models::class,
            PhpDocType::class,
        ] as $class) {
            $file = new \ReflectionClass($class)->getFileName();
            if ($file === false) {
                throw new RuntimeException("missing translator source for $class");
            }
            $inputs[] = hash('sha256', Files::read($file));
        }
        return hash('sha256', implode("\n", $inputs));
    }
}
