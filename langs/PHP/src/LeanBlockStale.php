<?php

declare(strict_types=1);

namespace Conao3\Leanfran;

/** A Lean block whose generated PHP is missing or does not match its source. */
final class LeanBlockStale extends \RuntimeException {}
