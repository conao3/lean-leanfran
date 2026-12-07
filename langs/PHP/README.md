# PHP

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for PHP: embed Lean 4 blocks with `#[Lean]`, validate boundary types with proof fields and Valinor, and verify PHP functions against Lean specifications with `#[Model]`. Requires 64-bit PHP 8.4 or later with `ext-gmp` and `ext-tokenizer`.

## Install

Install the prebuilt `leanfran` compiler (Linux and macOS) and add [conao3/leanfran from Packagist](https://packagist.org/packages/conao3/leanfran):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
composer require conao3/leanfran
```

You can also install the compiler with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`). Generation requires Lean 4.35.0 (`lean` and `lake`) on `PATH`. Match the compiler and Composer package releases; generated code runs with PHP alone.

## First Lean block

Put a Lean block with a validated structure and a verified PHP method in `src/Calc.php`:

```php
<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Lean;
use Conao3\Leanfran\Model;

#[Lean(<<<'LEAN'
    structure Range where
      lo : Nat
      hi : Nat
      ok : lo ≤ hi

    def clampSpec (x lo hi : Int) : Int := max lo (min hi x)
    def ordered (_x lo hi : Int) : Bool := lo ≤ hi
    def inRange (_x lo hi : Int) (r : Int) : Bool := lo ≤ r && r ≤ hi
    LEAN)]
final class Calc
{
    use Calc\Functions;

    #[Model(refines: 'clampSpec', requires: 'ordered', ensures: ['in_range' => 'inRange'])]
    public static function clamp(int $x, int $lo, int $hi): int
    {
        if ($x < $lo) {
            return $lo;
        }
        if ($x > $hi) {
            return $hi;
        }
        return $x;
    }
}
```

Generate the PHP classes and check proof obligations:

```sh
leanfran --lang php sync
leanfran --lang php check --require proved
```

Commit the generated files under `src/Calc/`, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (the workspace lives in `.leanfran/php/workspace`). Configure paths and dependencies in the project file `leanfran.toml`, and run `leanfran --lang php status` in CI without Lean.

## Next steps

- [Full PHP guide](https://github.com/conao3/lean-leanfran/blob/master/docs/php-guide.md): Lean blocks, public types, JSON Schema, Valinor, IO, verification, commands, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/blob/master/langs/PHP/samples/README.md), including `verified-clamp`, `verified-cart`, and `pricing`.
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/php-development.md).
