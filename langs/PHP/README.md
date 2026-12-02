# PHP

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) compiles embedded Lean 4 blocks and standalone Lean modules to PHP. It also translates modeled PHP functions to Lean so you can prove that they satisfy a specification. The Composer runtime requires 64-bit PHP 8.4 or later with GMP and Tokenizer.

## Install

Install the compiler with Nix. Clone leanfran for the sample files and enter the development shell for PHP, Composer, and Lean.

```sh
nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'
git clone https://github.com/conao3/lean-leanfran.git
cd lean-leanfran
nix develop .#php -c sh
```

`<version>` is the release of the Composer package.

Create an application next to the clone and install [conao3/leanfran from Packagist](https://packagist.org/packages/conao3/leanfran).

```sh
cd ..
mkdir pricing-php
cd pricing-php
mkdir src
```

Save this as `composer.json` so Composer can autoload the application classes.

```json
{
    "autoload": {
        "psr-4": {
            "App\\": "src/"
        }
    }
}
```

```sh
composer require conao3/leanfran
```

Use the compiler and `conao3/leanfran` from the same release; `leanfran` exits 255 when their versions differ.

## First Lean block

Save this as `src/Pricing.php`. The nowdoc contains a structure with a proof field, a function, and a theorem about that function.

```php
<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Lean;

#[Lean(<<<'LEAN'
    structure Range where
      lo : Nat
      hi : Nat
      ok : lo ≤ hi

    def width (r : Range) : Nat := r.hi - r.lo

    theorem width_le (r : Range) : width r ≤ r.hi := by
      unfold width
      omega
    LEAN)]
final class Pricing
{
    use Pricing\Functions;
}
```

Save this as `main.php`.

```php
<?php

declare(strict_types=1);

use App\Pricing;
use App\Pricing\Range;

require __DIR__ . '/vendor/autoload.php';

echo Pricing::width(new Range(lo: 2, hi: 5)), PHP_EOL;
```

Check the Lean block, generate the PHP trait and types, and run the application.

```sh
leanfran --lang php sync
php main.php
```

The application prints the width.

```text
3
```

Commit the generated files under `src/Pricing/` and `leanfran.manifest.json`. `sync` writes `.leanfran/.gitignore`, which keeps its Lake workspace out of git. In CI, `leanfran --lang php status` checks that the committed files are up to date.

## Next steps

- [Full PHP guide](https://github.com/conao3/lean-leanfran/blob/master/docs/php-guide.md): Lean blocks, public types, JSON Schema, Valinor, IO, verification, commands, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/blob/master/langs/PHP/samples/README.md).
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/php-development.md).
