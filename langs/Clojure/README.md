# Clojure

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for Clojure: write Lean with `deflean`, call it through Clojure values, and verify supported Clojure functions using Lean signatures and specifications.

## Install

Add the dependency to `deps.edn`:

```clojure
{:deps {io.github.conao3/leanfran {:mvn/version "0.16.0"}}}
```

Install the compiler:

```sh
nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'
```

`<version>` is the release of the library. `leanfran --lang clojure sync` requires Lean 4.35.0 (`lean` and `lake`) and runs `clojure`. Clojure 1.12 and JDK 21 or later are required. The generated code runs without Lean and without the compiler.

## First Lean block

```clojure
(ns demo.core
  (:refer-clojure :exclude [double])
  (:require [leanfran.core :refer [deflean]]))

(deflean arith
  (def double [n Nat] Nat
    (+ n n))

  (theorem double_eq [n Nat] (= (double n) (* 2 n))
    (by (unfold double) omega)))

(double 21) ;=> 42
```

Generate the code of the block in `src/demo/core/_lean/`, and commit it:

```sh
leanfran --lang clojure sync
```

A failed proof stops `sync`, and `deflean` stops compilation while the code is missing or that of another block. You can also write blocks as Lean source strings.

Use `leanfran.typed/verify` to add a Lean signature and verification marks
after an ordinary `defn`. `leanfran.repl/check!` checks the saved project
without reloading the REPL. See [verifying functions](https://github.com/conao3/lean-leanfran/blob/master/docs/clojure-guide.md#verifying-clojure-functions).
Use `clojure -X leanfran.tools/check :require-proved true` to check from
the Clojure CLI. A single `:ensures` expression can use the arguments and
the return value `%`.

## Next steps

- [Full Clojure guide](https://github.com/conao3/lean-leanfran/blob/master/docs/clojure-guide.md): value conversions, Lean blocks, typed functions, malli, clj-kondo, verification, commands and limits.
- [Samples](https://github.com/conao3/lean-leanfran/blob/master/langs/Clojure/samples/README.md), including typed schemas and step-by-step examples.
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/clojure-development.md).
