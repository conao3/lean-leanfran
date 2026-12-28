# Clojure

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for Clojure: embed Lean 4 blocks with `deflean`, run generated Clojure and ClojureScript code as native Clojure values, integrate with Malli schemas, and verify Clojure functions against Lean specifications.

## Install

Add the dependency to `deps.edn`:

```clojure
{:deps {io.github.conao3/leanfran {:mvn/version "0.30.0"}}}
```

Install the prebuilt `leanfran` compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Or install with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`). Generation requires Lean 4.37.1 (`lean` and `lake`), Clojure 1.12, and JDK 21 or later. Generated code runs without Lean on the JVM or in JavaScript.

## First Lean block

Put a Lean block in `src/demo/core.clj`:

```clojure
(ns demo.core
  (:require [leanfran.core :refer [deflean]]
            [leanfran.typed :as lt]))

(deflean pricing
  (structure Discount
    [percent Nat]
    [ok (<= percent 100)])

  (def apply-discount [price Nat d Discount] Nat
    (- price (/ (* price (.percent d)) 100)))

  (theorem apply-discount-le [price Nat d Discount] (<= (apply-discount price d) price)
    (by (unfold apply-discount) omega)))

(apply-discount 100 (->Discount 20)) ;=> 80
```

Generate the code in `src/demo/core/_lean/` and commit it along with `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (the workspace lives in `.leanfran/clojure/workspace`):

```sh
leanfran --lang clojure sync
```

### Running the same block in ClojureScript

Use `src/demo/core.cljc` and set `target = "cljc"` under `[embed.clojure]` in `leanfran.toml` (the default target `clj` produces JVM `.clj` files).
Run `leanfran --lang clojure sync` and commit the generated `_lean/*.cljc` files.

The [portable sample](https://github.com/conao3/lean-leanfran/tree/master/langs/Clojure/samples/portable) includes the ClojureScript dependency and Node.js
commands. Run `make test` there to check one proof-backed function on both platforms.

### Verifying Clojure functions

Attach Lean signatures, inline postconditions (`:ensures` using `%`), or `:refines` marks to ordinary `defn` declarations with `leanfran.typed/verify`, check obligations from the CLI with `leanfran --lang clojure check --require proved` (or `clojure -X leanfran.tools/check :require-proved true`), and verify from a running REPL with `leanfran.repl/check!`. Configure paths and dependencies in the project file `leanfran.toml`, and run `leanfran --lang clojure status` in CI without Lean.

## Next steps

- [Full Clojure guide](https://github.com/conao3/lean-leanfran/blob/master/docs/clojure-guide.md): value conversions, Lean blocks, typed functions, Malli, clj-kondo, verification, commands and limits.
- [Samples](https://github.com/conao3/lean-leanfran/blob/master/langs/Clojure/samples/README.md), including `verified-clojure`, `typed-schemas`, and step-by-step examples.
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/clojure-development.md).
