<?php

declare(strict_types=1);

namespace App;

final readonly class Noisy
{
    public function __construct(
        public int $value,
    ) {}

    public function __destruct()
    {
        throw new \LogicException('destroyed');
    }
}
