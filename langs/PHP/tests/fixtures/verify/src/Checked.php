<?php

declare(strict_types=1);

namespace App;

final readonly class Checked
{
    public function __construct(
        public int $value,
    ) {
        if ($value > 3) {
            throw new \DomainException('too big');
        }
    }

    public static function make() {}
}
