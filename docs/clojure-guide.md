# Clojure guide

[leanfran](../README.md) | [Clojure quick start](../langs/Clojure/README.md)

Source paths below are relative to `langs/Clojure/`.

## Install

Add the dependency to `deps.edn` (see the [Clojure quick start](../langs/Clojure/README.md#install)) and install
the compiler with `nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`, where `<version>` is
the release of the library. Clojure 1.12 and JDK 21 or later are required, and `sync` needs `lean` and `lake` of
Lean 4.35.0 on `PATH`. The generated code runs without Lean and without the compiler.

## Quick start

```clojure
(ns demo.core
  (:refer-clojure :exclude [double])
  (:require [leanfran.core :refer [deflean]]))

(deflean arith
  (def double [n Nat] Nat
    (+ n n))

  (theorem double_eq [n Nat] (= (double n) (* 2 n))
    (by (unfold double) omega))

  (structure Account [owner String balance Nat])

  (def deposit [a Account n Nat] Account
    (with a {:balance (+ (.balance a) n)})))

(double 21)                                ;=> 42
(deposit {:owner "ann" :balance 10} 5)     ;=> {:owner "ann", :balance 15}
```

Generate the code of the block, and load the namespace:

```sh
leanfran --lang clojure sync
clojure -M -m demo.core
```

If a proof in the block fails, `sync` stops and prints Lean's error messages at the positions in the Clojure file.

### Samples

[`samples/`](../langs/Clojure/samples) holds small programs built with leanfran. Each one is a
Clojure project with its own README and a `make test`.

| Use                                                                   | Samples                                                                                                                                                                                                                                                                 |
| --------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Write functions in Lean and call them from Clojure (`deflean`)        | [`todo-cli`](../langs/Clojure/samples/todo-cli), [`word-count`](../langs/Clojure/samples/word-count)                                                                                                                                                                                |
| Compile a Lean project to a Clojure namespace (the CLI)               | [`roman-numerals`](../langs/Clojure/samples/roman-numerals)                                                                                                                                                                                                                   |
| Write functions in Clojure and verify them in Lean (`leanfran.typed`) | [`verified-clojure`](../langs/Clojure/samples/verified-clojure), [`sorted-search`](../langs/Clojure/samples/sorted-search), [`inventory`](../langs/Clojure/samples/inventory), [`generic-search`](../langs/Clojure/samples/generic-search), [`typed-schemas`](../langs/Clojure/samples/typed-schemas) |

[`samples/README.md`](../langs/Clojure/samples/README.md) describes what each sample shows and
where to start.

## Lean blocks

```clojure
(deflean <block> [{:imports ["Std.Data.HashMap"], :uses [other-block], :opens ["Std"]}] <command> ...)
```

Each command is an S-expression of `leanfran.dsl` or a string of Lean source.
`leanfran.dsl/render` shows the Lean source of a sequence of commands.

| S-expression                                                           | Lean                                               |
| ---------------------------------------------------------------------- | -------------------------------------------------- |
| `(def f [x T y U] R body)`                                             | `def f (x : T) (y : U) : R := body`                |
| `(theorem t [x T] P proof)`                                            | `theorem t (x : T) : P := proof`                   |
| `(structure S [f T g U] (deriving Repr))`                              | `structure S where f : T ...`                      |
| `(inductive I a (b [x T]))`                                            | `inductive I where \| a \| b (x : T)`              |
| `(instance C body)`, `(mutual ...)`, `(namespace N ...)`, `(open N)`   | the same commands                                  |
| `(f a b)`, `(+ a b c)`, `(- a)`, `(not p)`                             | `(f a b)`, `(a + b + c)`, `(-a)`, `(¬p)`           |
| `(if c t e)`, `(if h c t e)`, `(let [x v] e)`, `(fn [x] e)`            | `if`, `if h : c then`, `let`, `fun`                |
| `(match x p1 e1 p2 e2)`, `(match [x y] [p q] e)`, `(match-eq h x ...)` | `match x with \| p1 => e1 ...`, `match h : x with` |
| `(.field x)`, `(.method x a)`                                          | `x.field`, `(x.method a)`                          |
| `{:x 1}`, `(with s {:x 1})`, `(<> a b)`                                | `{ x := 1 }`, `{ s with x := 1 }`, `⟨a, b⟩`        |
| `[a b]`, `(array a b)`                                                 | `[a, b]`, `#[a, b]`                                |
| `(the T e)`, `(-> A B)`, `(forall [x T] P)`, `(exists [x T] P)`        | `(e : T)`, `A → B`, `∀`, `∃`                       |
| `(by (simp [a b]) omega)`                                              | `(by simp [a, b]; omega)`                          |
| `(lean "...")`                                                         | Lean source as is                                  |

Names:

- A `-` in a symbol becomes lowerCamelCase in Lean (`is-prime` → `isPrime`),
  and the public Clojure name converts back (`is-prime`). leanfran keeps `_`,
  so you write Lean lemma names as they are (`Nat.add_comm`).
- Binder vectors take `(implicit α Type)` and `(inst (BEq α))`. Metadata on a
  name adds modifiers (`^:partial`, `^:private`, `^{:attrs [simp]}`), and
  `:termination-by` and `:decreasing-by` on a `def` add `termination_by` and
  `decreasing_by`.
- Inside `by`, a `-` in a tactic name becomes `_` (`all-goals` → `all_goals`).
  `(on-all t1 t2)` is `t1 <;> t2`, and `(case tag [x] t ...)` is
  `case tag x => ...`.

Binary operators: `+ - * / % pow ++ = == != not= < <= > >= and or iff && ||
band bor land lor xor <<< >>> in not-in cons |> <| >>= <$> comp`.

### Blocks and modules

The block becomes the Lean module `LeanCljEmbed.<Namespace>.<Block>` (for `demo.core` and `arith`:
`LeanCljEmbed.Demo.Core.Arith`) in the Lake workspace `.leanfran/clojure/workspace/`.

- `:imports` are Lean modules to import, and `:opens` Lean namespaces to open.
- `{:uses [other-block demo.types/types]}` imports and opens other blocks, of the same namespace or of another
  one, so that a block uses their structures and functions. Another key of the map is an error.

- `(export f {:at {α Int} :as name})` adds a monomorphic definition that calls
  the polymorphic definition `f` of the block. Clojure calls it as `name`
  (by default `f-int`). A definition that cannot be a Clojure function (one
  with instance arguments, say) is reported on standard error by `sync`, as
  `leanfran: skipped <name>: <reason>`.
- Each Clojure function that a block defines carries `:lean/name` and
  `:lean/module` metadata.

- An error from Lean is reported as
  `<file>:<line>:<column>: error: (lean block <ns>/<block>, Lean <line>:<column>) <message>`.
  The first position is that in a string of Lean source, or the start of the
  S-expression that the error came from; the second is in the Lean source of
  the block.

- A block with `sorry` is generated, and `sync` reports it as
  ``<file>:<line>:<column>: warning: (lean block <ns>/<block>, Lean <line>:<column>) declaration uses `sorry` `` on
  standard error.

- `sync` reads the top-level `deflean` forms of the files, without loading their namespaces. A `deflean` that a macro or
  `eval` makes has no code.

clj-kondo picks up the names a block defines through the hook exported in
`resources/clj-kondo.exports/io.github.conao3/leanfran`.

## Types

Public functions convert arguments and results between Clojure and Lean values
according to the Lean signature:

| Lean                                              | Clojure                                                           |
| ------------------------------------------------- | ----------------------------------------------------------------- |
| `Nat`, `Int`, `UInt8`..`UInt64`, `Fin n`, `Float` | numbers (`BigInt` beyond `Long`)                                  |
| `Unit`                                            | `nil`                                                             |
| `Bool`                                            | `true` / `false`                                                  |
| `Char`                                            | `Character`                                                       |
| `String`                                          | string                                                            |
| `List α` / `Array α`                              | list / vector                                                     |
| `Option α`                                        | the value or `nil`                                                |
| `α × β`                                           | two-element vector                                                |
| structures                                        | maps with keyword keys (a one-field structure too)                |
| enumerations                                      | keywords (`Suit.hearts` → `:hearts`)                              |
| other inductives (`Except` too)                   | maps with a `:tag` (`{:tag :circle :r 1}`, `{:tag :ok :value 3}`) |
| `Clj.Map κ ν` / `Clj.Set α`                       | map / set                                                         |
| `IO α`                                            | the value of running the action, or an exception                  |

Other types pass through in the runtime representation (`Ctor` objects, and
`Closure` objects that also implement `IFn`).

Inside generated code, `Nat` and `Int` are `Long`/`BigInt`, fixed-width
integers and `Bool` are `Long`, `UInt64` holds the 64-bit pattern in a `Long`,
`String` positions are UTF-8 byte offsets as in Lean, and `Array` is a
persistent vector.

At run time, only the JVM runs. Lean runs in `leanfran --lang clojure sync` and
when the CLI compiles a module, and `leanfran.runtime` replaces Lean's C
runtime, so no Lean process, FFI, or second heap takes part. The values that
cross between Clojure and generated code are immutable, and Lean's mutable
state runs on Clojure's own: `IO.Ref` and `ST.Ref` are atoms, `Task` is a
future, `Thunk` is a delay, a constant is a delay computed once per namespace,
and the standard streams are `*out*`, `*err*`, and `*in*`, so `binding`
redirects them.

### Derived schemas and generators

`leanfran.types` derives from a Lean type, written as in signatures:

| Function                                            | Result                                                                                                     |
| --------------------------------------------------- | ---------------------------------------------------------------------------------------------------------- |
| `gen`                                               | a test.check generator of the Clojure values of the type                                                   |
| `valid?`                                            | whether a value has the type, telling lists from vectors                                                   |
| `malli-schema`, `fn-schema`                         | a malli schema as data, and the function schema of a `lt/defn` var (`[:function ...]` for several arities) |
| `kondo-type`, `kondo-config`, `write-kondo-config!` | clj-kondo `:type-mismatch` types of `lt/defn` functions, written to `.clj-kondo/leanfran/types/config.edn` |

It knows `Nat`, `Int`, `Bool`, `String`, `Char`, `Float`, `UInt8`..`UInt64`,
`Unit`, `(Fin n)`, `List`, `Array`, `Option`, `Prod`, `(Map K V)`, `(Set α)`,
and the structures, enumerations, and sum types (as `{:tag :circle :r 1}`)
of `deflean` blocks and generated namespaces, by full Lean name or by a short
name that one of them has. `leanfran.malli/instrument!` registers the malli
function schemas of the `lt/defn` functions of namespaces and instruments them
(malli is your dependency).

## Generated code

`leanfran --lang clojure sync` writes the code of the block `my-block` of the namespace `demo.core` to
`demo/core/_lean/my_block.clj`, next to the namespace. Commit it, with `leanfran.manifest.json` and, after `check`,
`leanfran.lock`. `deflean` expands to this file, which it finds on the classpath as a resource, and starts neither Lean
nor the compiler. The second line of the file holds a hash of the block. When the file is missing or the hash is that
of another block, compilation stops with

```text
leanfran: the Lean block demo.core/my-block is out of date; run 'leanfran --lang clojure sync'
```

Comments and blank lines are not a part of the hash. `.leanfran/`, the workspace of Lean, is not committed.

`_lean/leanfran.typed.clj` holds the models of the functions of a namespace that [`leanfran.typed/check`](#random-tests)
runs; `deflean` does not read it.

The files of `sync` and the namespaces of `module generate` start with

```clojure
;; Code generated by leanfran --lang clojure (generator 2) from Roman. DO NOT EDIT.
```

Public functions take the Lean name relative to the module (or
`--namespace`) in kebab-case: `Point.add` → `point-add`, `isEven?` →
`is-even?`. An `IO` action runs when called and returns its value, or throws
for an error; its output goes to `*out*` and `*err*`.

The backend works on Lean's compiler IR. A hand-written runtime
(`leanfran.runtime`) provides the C symbols of Lean's `@[extern]`
declarations, including `Float32`, `ByteArray`, `FloatArray`, `Thunk`, `Task`,
and the standard streams and references of `IO`. A generated namespace checks
at load time that the runtime has the symbols it uses.

## Commands

Run the commands in the project, or with `--dir <dir>`:

| Command | Effect |
| --- | --- |
| `leanfran --lang clojure sync` | Checks the blocks with Lean and writes their code and `leanfran.manifest.json`. |
| `leanfran --lang clojure check` | `sync`, then checks the models of the functions and the proofs in `lean/Proofs/`, and writes `leanfran.lock`. |
| `leanfran --lang clojure status` | Prints a line for each block and function that is out of date, without Lean. `--output json` prints JSON. |

The commands run `clojure -M -m leanfran.cli` with the `deps.edn` of the project root. `sync` and `check` load the
namespaces that have blocks with `(clojure f ...)`, since a function may use macros of the project. They add the
directories of `paths` to the classpath, but not the `:extra-deps` of aliases. A block whose code is missing stops the
load of its namespace, and `sync` repeats the load after it generated the block.

```
leanfran --lang clojure --help | --version | --generator-version
leanfran --lang clojure module generate (--module-name <Name> --clojure-namespace <ns> | --batch <file>)
         [--roots <Name> ...] [--namespace <Name>] [--import <Name> ...]
         [--search-path <dir> ...] [--output-file <path>] [--forms-only]
         [--output json|text]
```

`module generate` generates the Clojure namespace of one module, or with
`--batch` the namespaces of the jobs of a JSON array. A job has the keys
`module`, `output_file`, `path` (the Clojure namespace), `roots`, `namespace`,
and `type_group`. Without `--roots`, the public definitions of the module that
have a supported signature are generated, and the others are listed in the
summary as skipped. `--search-path` adds directories of `.olean` files (in a
lake package, `.lake/build/lib/lean`), and `--import` adds modules whose
`@[csimp]` lemmas apply to the roots.
`leanfran --lang clojure module generate --help` prints the options.

```
leanfran --lang clojure theorems check --modules <Name> ... [--output text|json] [--search-path <dir> ...]
```

`theorems check` exits with 1 and prints `<file>:<line>:<column>: error: <name>: <status>` for each declaration of the
modules with a theorem or a proof that is not proved, or a JSON array of them with `--output json`.

The summary is a JSON array with the `module`, `files`, `functions`, `externs`,
`skipped`, `data` (the `namespace` and the `public` functions), and for a
failed job the `error` of each job; `--output text` prints a line per job. It
goes to standard output, or to standard error when the code goes to standard
output.

To generate namespaces from several Lake packages and modules with one command,
list them in `leanfran.toml` with `lang = "clojure"` and run
`leanfran generate`. See the [generation guide](generate-guide.md) for the
table keys and the names and files of the namespaces.

### Exit codes

0 success, 1 out-of-date output or unmet obligations (`status`, `check`) or unproved theorems (`theorems check`), 252 invalid parameters, 254 input that cannot be
converted (a missing module, an unsupported definition, a mistake in `leanfran.toml`), 255 other errors.

## Configuration

The project root is the nearest directory with a `leanfran.toml`, or else with a `deps.edn`. It must have a `deps.edn`.
The [shared settings](generate-guide.md#settings-of-sync-check-and-status) and the table of Clojure:

```toml
[check]
require = "proved"

[[require]]
name = "mathlib"
scope = "leanprover-community"

[embed.clojure]
paths = ["src"]
```

`paths` are the directories of the classpath to scan (default: `["src"]`). `[[require]]` adds Lake packages to the
workspace; a block imports their modules with `:imports`, and so do the models of the functions that the block names.

| Variable | Effect |
| --- | --- |
| `LAKE` | The executable `lake` (default: `lake` on `PATH`). |
| `LEANFRAN_RUNS`, `LEANFRAN_SEED` | The number of inputs and the seed of the [random tests](#random-tests). |

## Verifying Clojure functions

`leanfran.typed/defn` defines an ordinary Clojure function with a Lean
signature. `(clojure f ...)` in a `deflean` block translates the function into
a Lean definition, its model, to state and prove theorems about:

```clojure
(require '[leanfran.typed :as lt])

(lt/defn insert-sorted [x Int xs (List Int)] (List Int)
  (if-let [y (first xs)]
    (if (<= x y) (cons x xs) (cons y (insert-sorted x (rest xs))))
    (list x)))

(deflean sorting
  (clojure insert-sorted)

  (theorem insert-sorted-length [x Int xs (List Int)]
    (= (.length (insert-sorted x xs)) (+ (.length xs) 1))
    (by (on-all (fun-induction insert-sorted x xs) simp-all grind))))
```

### Marking a function

- `[x T y U] R`, as in `deflean`. Parameters may be destructuring forms
  (`[[a b] (Prod Int String) {:keys [owner]} Account]`), and `& xs (List T)`
  takes the rest arguments.
- `(lt/defn f ([x Int] Int ...) ([x Int y Int] Int ...))` has several arities;
  their models are `f.arity1` and `f.arity2`.
- `(implicit α Type)` and `(inst (BEq α))` make a polymorphic function. Its
  model takes `[Clj.Truthy α]` too, so that a test of an `α` value means what
  it means at the type the caller uses; theorems about it state
  `(inst (Clj.Truthy α))` among their binders.
- Types are Lean types, and `(Map K V)` and `(Set α)` are the models of Clojure
  maps and sets.
- `:termination-by` (a Lean term) and `:decreasing-by` metadata on the name
  give Lean the termination argument; Lean finds it itself for recursion on
  `(rest xs)` under `(if-let [y (first xs)] ...)`.
- `:at` metadata on the name lists the types, besides `Int`, at which
  [`check`](#random-tests) runs a polymorphic function: `^{:at [{α String}]}`.

The model of `f` of the namespace `demo.core` is the Lean definition `LeanCljModel.Demo.Core.f`, in a module of its
own, which the block imports. In the block, it has the name `f`. The model sees the types of the blocks and packages
that the block imports, and not those that the block defines itself. `import LeanCljModel.Demo.Core` imports the models
of the namespace.

#### What the translation takes

| Clojure                                                                                                                  | Lean model                                                                                           |
| ------------------------------------------------------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------------- |
| `if`, `when`, `when-not`, `if-not`, `cond`, `case` on keywords and literals                                              | `if h : truthy c = true`, `match`; a local tested by `if` stands for its non-nil value in the branch |
| `if-let`, `when-let`, `if-some`, `when-some`                                                                             | `match h : v with \| some x => ...`                                                                  |
| `and`, `or`                                                                                                              | `&&`, `\|\|` in conditions; the first falsy or truthy value elsewhere (`(or x 0)`)                   |
| `let`, `fn`, destructuring                                                                                               | `let`, `fun`, projections (`Clj.elem i` of a vector: a pair's component, or an `Option` element)     |
| `lt/loop` (`[i Nat 0 ...]`) and `recur`, `lt/letfn`                                                                      | a local `let rec`                                                                                    |
| calls of `lt/defn` functions and of functions from `deflean`                                                             | calls of their models and Lean definitions; mutual recursion becomes `mutual`                        |
| keywords: `(:k m)`, `(get m :k)`, `(map :k xs)`, `assoc`, `update`                                                       | structure fields                                                                                     |
| `{k v}` with other keys, `#{...}`, `get`, `assoc`, `update`, `dissoc`, `merge`, `frequencies`, `group-by`, `clojure.set` | `Clj.Map`, `Clj.Set`                                                                                 |
| `'(1 2)`, `[a b]`, macros that expand to these (`->`, `->>`, `cond->`)                                                   | list and vector literals; a two-element vector is a pair or a vector                                 |

`do` with several forms, atoms, Java interop, `try`, `keys` and `vals` of a hash
map (whose order is the hash order), and keyword-keyed maps other than
structures stop the translation with the reason.

#### Running Clojure from Lean

The model of a monomorphic function is `@[extern]` to the Clojure var, so
compiled Lean code that calls it runs the Clojure function. A `@[csimp]`
theorem `(= (the (-> Nat Nat) spec) impl)` makes compiled calls of `spec`, and
the Clojure function `spec` itself, run the Clojure `impl`.

### Obligations and proof status

The obligations of a Clojure function are the theorems that you state about its model in the `deflean` block. `sync`
checks them: a failed proof stops it, and a proof with `sorry` gives a warning. When a function changes, `status` prints
`stale` for the blocks with `(clojure f ...)`. `leanfran.lock` lists the functions that the blocks name and the ones that
they call.

#### The models of clojure.core

The Lean library `Clj`
([`resources/leanfran/lean/Clj.lean`](../langs/Clojure/resources/leanfran/lean/Clj.lean)) models
the arithmetic of `Nat`, `Int`, and `Float`; truthiness and `nil`; the sequence
functions (`map`, `filter`, `reduce`, `some`, `every?`, `mapcat`, `keep`,
`partition`, `distinct`, `sort`, `sort-by`, `take-while`, `interpose`, and
more); maps and sets; `str` and `clojure.string`. Where Clojure's meaning
depends on the type, a model has instances only for the types on which Lean can
state it: `-` and `dec` take `Int` (Clojure's `(- 3 5)` is `-2`), and `first`,
`next`, `seq`, and `get` return `Option`. `simp only [clj_simp]` rewrites the
models to Lean's own operations. Each model is compared with `clojure.core` on
generated inputs in `test/leanfran/core_model_test.clj`.

A theorem holds for the Clojure function where the function returns a value:
calls that throw (`Long` overflow, division by zero, an index out of range)
are outside what the models describe. The models take integers in the `Long`
range to be `Long`s, and `clojure.string` case conversion and whitespace to be
those of ASCII.

### Random tests

`(lt/check #'f opts)` compares each arity of `f` with its model on inputs
generated from the signature, with test.check, and returns the result with a
`:counterexample` (the arguments and both values) when they differ. It runs the
model that `sync` generated, for a function that a block names in `(clojure f ...)`
or that such a function calls, and stops when that is the model of another
version of the function. Options:
`:num-tests` (`LEANFRAN_RUNS`, or 200, from 1 to 2147483647), `:seed`
(`LEANFRAN_SEED`, or 1, from 0 to 9223372036854775807), `:gens` (generators by parameter name), `:at` (the
types of a polymorphic function's type variables, which the `:at` metadata of the function lists), `:max-size`, `:big-ints?`
(integers beyond `Long`), and `:throws :fail` (count a call that throws as a
failure). `(lt/defcheck name f opts)` defines a `clojure.test` test that runs
it.

The `:message` of a failure, which `defcheck` reports, gives the seed and the number (from 0) of the input that
failed first, and the arguments that test.check shrank:

```
demo.core/bad: mismatch (seed 1, run 0)
  input: x=0
  expected: 2, got: 0
```

With `:throws :fail`, a function that throws shows `failed: <exception>` as its value. A model that throws shows
`the spec failed` and `error: <exception>`.

## Limits

- A block with `(clojure f ...)` cannot define a type that `f` uses; another block defines it.
- `status` reads no library: a change of a macro outside the project leaves the blocks that use it as they are until the
  next `sync`.
- A definition whose signature has no Clojure form is skipped and reported, such as one with instance arguments.
- The translation of `leanfran.typed` functions takes the forms [above](#what-the-translation-takes), and theorems
  say nothing about calls that throw.
