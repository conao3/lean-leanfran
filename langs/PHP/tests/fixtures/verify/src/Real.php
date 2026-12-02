<?php

declare(strict_types=1);

namespace App;

final readonly class Real
{
    /** @param list<float> $items */
    public function __construct(
        public float $x,
        public array $items,
        public ?int $n,
    ) {}
}
