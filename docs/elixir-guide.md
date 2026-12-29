# Elixir

Compile a Lean block to an Elixir module and call its functions. The generated code uses the `leanfran` package at runtime. Lean and Lake are build tools.

## Install

Use Elixir 1.18 or later on a 64-bit Erlang/OTP 27 or later, Lean 4.37.1 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). The package has no dependencies. Give the exact version that `leanfran --version` prints, since the compiler rejects a package of another version. For a published version, add the package to the dependencies in `mix.exs`.

```elixir
defp deps do
  [
    {:leanfran, "0.33.0"}
  ]
end
```

To run from a source checkout, build the compiler in the checkout and use a path dependency such as `{:leanfran, path: "../lean-leanfran/langs/Elixir"}`.

```sh
lake build leanfran
export PATH="$PWD/.lake/build/bin:$PATH"
```

## Quick start

Create a project with `mix new my_app` and add the package. Save the project file `leanfran.toml` next to `mix.exs`.

```toml
[embed.elixir]
```

Save this as `lib/my_app/facts.ex`.

```elixir
defmodule MyApp.Facts do
  use Leanfran

  lean :range_check, ~S"""
  def inside (x lo hi : Int) : Bool := lo ≤ x && x ≤ hi
  theorem lower (lo hi : Int) (h : lo ≤ hi) : inside lo lo hi = true := by
    simp [inside, h]
  """

  def inside?(x), do: RangeCheck.inside(x, 2, 5)
end
```

Compile the package first, because `sync` runs its compiled code. Then run `sync` before you compile the project.

```sh
mix deps.get
mix deps.compile leanfran
leanfran --lang elixir sync
mix run -e 'IO.inspect({MyApp.Facts.inside?(2), MyApp.Facts.inside?(6)})'
leanfran --lang elixir check --require proved
```

`mix run` prints `{true, false}`.

The [samples](../langs/Elixir/samples) are complete Mix projects. [embed-range](../langs/Elixir/samples/embed-range) has this block, and [verified-clamp](../langs/Elixir/samples/verified-clamp) has proofs of Elixir functions. [sum-to](../langs/Elixir/samples/sum-to) and [pricing](../langs/Elixir/samples/pricing) generate Elixir from a Lake package.

## Lean blocks

Write `use Leanfran` and then `lean` directly in the body of a `defmodule`. `Leanfran.lean` works without the `use`. The name is a snake_case atom, unique in its directory. The source is a `~S"""` heredoc, or `~S"..."` on one line. The compiler reads the source without running it, so `sync` rejects interpolation, `~s`, plain strings and computed arguments.

The Lean block `:range_check` of `MyApp.Facts` becomes the module `MyApp.Facts.Lean.RangeCheck`, with the alias `RangeCheck` in `MyApp.Facts`. The option `as: Range` gives the alias another name.

Another Lean block can import this one by its id, which has the directories below the project and the name. leanfran reads the dependencies from these `import` lines, so there is no option for them.

```elixir
defmodule MyApp.Numbers do
  use Leanfran

  lean :base, ~S"def twice (n : UInt32) : UInt32 := n * 2"

  lean :answer, ~S"""
  import LeanElixirEmbed.lib.my_app.base

  def answer (n : UInt32) : UInt32 := twice n + 2
  """

  def answer(n), do: Answer.answer(n)
end
```

`MyApp.Numbers.answer(20)` returns 42. Each Lean block generates its own Elixir types. Define a structure in the same Lean block as the functions that take it, because a struct of one generated module is not accepted by another one.

A build with a missing or an edited Lean block stops with a `CompileError` and asks you to run `sync`. To run `sync` as part of `mix compile`, add this line to `project/0` in `mix.exs` and set `LEANFRAN_AUTO_SYNC=1`. `LEANFRAN_CLI` gives the path of the compiler, by default `leanfran` on `PATH`.

```elixir
compilers: [:leanfran] ++ Mix.compilers()
```

## Types

| Lean | Elixir |
| --- | --- |
| `Nat`, `Int`, `Fin n`, `UInt8` through `UInt64`, `Int8` through `Int64`, `USize`, `ISize` | `integer()` in the range of the type |
| `Float`, `Float32` | `float()`, `:infinity`, `:neg_infinity` or `:nan` |
| `Bool`, `String` | `boolean()`, a UTF-8 `String.t()` |
| `Char` | A `String.t()` with one Unicode scalar value |
| `Unit`, `ByteArray` | `:unit`, `%Leanfran.Bytes{}` |
| `Array α`, `List α` | A list |
| `Option α` | `{:some, value}` or `:none` |
| `Prod α β` | `{a, b}` |
| `Except ε α` | `{:ok, value}` or `{:error, error}` |
| Structures | A struct in a module of its own |
| Inductive types | An atom such as `:red` for a constructor without fields, a struct such as `%Tree.Branch{}` for any other |
| A named `Subtype` | A struct with the field `value` |

The BEAM has no infinite floats and no NaN, so these values are atoms. Match them before you use the arithmetic of Elixir. `Leanfran.Bytes.new/1` and `to_binary/1` convert a binary, which keeps bytes apart from text.

Field and constructor names are in snake case, and a reserved name such as `end` gets the suffix `_`. Build structs with `new/1`, which takes a keyword list or a map and raises `Leanfran.ValidationError` for a value that Lean rejects. `validate/1` returns `{:ok, value}` or `{:error, error}` instead. The struct syntax of Elixir can skip `new/1`. Every public function and `to_json/1` therefore check their arguments again, including the proof fields of a structure. The `path` of the error starts at `$`.

Call `IO`, `BaseIO` and `EIO Empty` functions like other functions. They run immediately and return the value. An `IO` error of Lean raises `Leanfran.IOError`.

### JSON and JSON Schema

This module reads and writes a structure with a proof field.

```elixir
defmodule MyApp.Shop do
  use Leanfran

  lean :cart, ~S"""
  structure LineItem where
    cents : Nat
    quantity : Nat
    positive : 0 < quantity

  def total (items : List LineItem) : Nat :=
    items.foldl (fun sum item => sum + item.cents * item.quantity) 0
  """

  alias Cart.LineItem

  def main do
    item = LineItem.from_json!(~S({"cents":125,"quantity":3}))
    IO.puts(Cart.total([item, LineItem.new(cents: 100, quantity: 2)]))
    IO.puts(LineItem.to_json(item))
    {:error, error} = LineItem.from_json(~S({"cents":125,"quantity":0}))
    IO.puts(Exception.message(error))
    IO.puts(LineItem.json_schema())
  end
end
```

It prints 575, the JSON text, `$.positive: 0 < quantity` and the schema. `from_json/1` returns a tuple and `from_json!/1` raises.

The keys are the field names of Lean. A constructor with fields is `{"ctor":"Percent","fields":{"value":10}}`, and a type whose constructors all have no fields uses the name as a string. An option is `{}` or `{"value":x}`, a pair `{"fst":a,"snd":b}`, an `Except` `{"value":x}` or `{"error":e}`, `Unit` is `null`, and bytes are Base64 with padding.

The reader rejects repeated, missing and unknown keys, unpaired surrogates, numbers out of range and integers with a fraction or an exponent. A text can nest 128 levels, and a number can have 4096 characters. Infinite floats and NaN have no JSON text.

`json_schema/0` returns Draft 2020-12. Pass `"draft-07"` or `"openapi-3.0"` for the other targets. The schema has the numeric and length bounds. Use `from_json/1` to check the other conditions.

## Generated code

Lean docstrings (`/-- ... -/`) on public functions and types appear as `@doc` on functions and `@moduledoc` on type modules.

`sync` writes `_lean/<name>.ex` next to the source file, and Mix compiles it with the project. Its functions have type specs, and the module `Internal` below it has the functions of Lean's intermediate representation. A release needs neither the sources nor the project file.

The formatter would change the generated files. In Elixir 1.19 and later, leave them out with `excludes` in `.formatter.exs`. `import_deps` keeps `lean` and `model` calls without parentheses.

```elixir
[
  import_deps: [:leanfran],
  inputs: ["{mix,.formatter}.exs", "{config,lib,test}/**/*.{ex,exs}"],
  excludes: ["lib/**/_lean/*.ex"]
]
```

Elixir 1.18 has no `excludes`. Subtract the files there, which also works in later versions.

```elixir
[
  import_deps: [:leanfran],
  inputs:
    Enum.flat_map(
      ["{mix,.formatter}.exs", "{config,lib,test}/**/*.{ex,exs}"],
      &Path.wildcard(&1, match_dot: true)
    ) -- Path.wildcard("lib/**/_lean/*.ex")
]
```

Tail calls of Lean are tail calls of the BEAM, so loops take no stack space. Arrays are the `:array` of OTP, with a logarithmic cost for reads and updates. Each public call converts its lists to arrays and back. A constant is computed at its first use and kept in `:persistent_term`.

## Commands

- `leanfran --lang elixir sync` builds the Lean blocks in the Lake workspace `.leanfran/elixir/workspace` and updates the generated code and `leanfran.manifest.json`.
- `leanfran --lang elixir check` also translates the functions with a `model`, checks theorems and obligations and writes `leanfran.lock`.
- `leanfran --lang elixir status --output json` reports the saved results and stale inputs without Lean or Lake.
- `leanfran generate` compiles the modules of Lake packages from the project file.

Add `--require proved` to `check` or `status` to fail for anything that is not proved. The commands exit with 1 for a stale Lean block or an obligation that is stale, failed or `unextracted`, and with `--require proved` also for a missing proof or a `sorry`. They exit with 254 for an error in the project, and with 255 for a missing tool or a package of another version.

Commit the generated code, `leanfran.manifest.json`, `leanfran.lock` and the proofs. Leave the workspace out of Git.

## Configuration

The table `[embed.elixir]` of the project file has two optional keys.

```toml
[embed.elixir]
paths = ["lib"]
ebin = "_build/dev/lib/leanfran/ebin"
```

- `paths` lists the directories to scan for `.ex` files. The default is `["lib"]`.
- `ebin` is the directory of the compiled package. `LEANFRAN_ELIXIR_EBIN` takes precedence. Without either, leanfran looks in `MIX_BUILD_PATH`, `MIX_BUILD_ROOT` and the `_build` directories of the project and its parents, which covers an umbrella project.

leanfran starts `elixir` with this directory. It does not start `mix` and does not run the code of the project. Without a project file, the root is the directory with `mix.exs`.

To compile a Lake package, add a `[[generate]]` table. `path` is the prefix of the module names. This one writes `lib/generated/pricing.ex` with the module `MyApp.Generated.Pricing`.

```toml
[[generate]]
lang = "elixir"
lake-dir = "."
output-dir = "lib/generated"
path = "MyApp.Generated"
modules = ["Pricing"]
```

See the [generation guide](generate-guide.md#names-and-files) for `as` and `bind`.

## Verifying functions

### Marking a function

Save this as `lib/my_app/pricing.ex` in the quick start project.

```elixir
defmodule MyApp.Pricing do
  use Leanfran
  use Leanfran.Verify

  lean :facts, ~S"""
  @[noinline] def clamp (x lo hi : Int) : Int :=
    if x < lo then lo else if x > hi then hi else x
  def percent (x : Int) : Int := clamp x 0 100
  """

  model :clamp,
    params: [x: :int, lo: :int, hi: :int],
    returns: :int,
    refines: "clamp"

  def clamp(x, lo, hi) do
    cond do
      x < lo -> lo
      x > hi -> hi
      true -> x
    end
  end

  def percent(x), do: Facts.percent(x)
end
```

`model` declares a contract of the public function with the same name and number of parameters. All its arguments are literals, and `params` and `ensures` must be keyword lists, which keep their order.

- `refines: "clamp"` names the Lean function that the Elixir function computes.
- `requires: "allowed"` names a Boolean precondition of the arguments.
- `ensures: [bounded: "isBounded"]` lists postconditions with labels. Each takes the arguments followed by the result.

A contract needs `refines` or `ensures`. The types are `:int`, `:nat`, `:int8` through `:int64`, `:isize`, `:uint8` through `:uint64`, `:usize`, `:bool`, `:string`, `:char`, `:unit`, `{:list, t}`, `{:array, t}`, `{:option, t}`, `{:prod, a, b}`, `{:except, error, t}` and `{:named, "Lean.Name"}`.

A macro or an import could change the meaning of an operator. A module with a `model` may therefore contain only `use Leanfran`, `use Leanfran.Verify`, `import Bitwise`, `alias`, `require`, `@doc`, `@moduledoc`, `@spec`, attributes with literal values, `lean`, `model`, `def` and `defp`. Put other code, such as a GenServer, in another module.

### Obligations and proof status

Run `leanfran --lang elixir check`. It translates the function and the functions that it calls into a Lean model and prints `MyApp.Pricing.clamp [refines]: missing`. The obligation states that the model returns the value of the spec without an exception. Prove it in `lean/Proofs/Pricing.lean`.

```lean
import LeanElixirModels

namespace LeanElixirModel.MyApp.Pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]

end LeanElixirModel.MyApp.Pricing
```

Use `leanfran --lang elixir check --require proved` as the proof gate, for example in CI. A missing proof, `sorry`, an extra axiom, an unproved theorem of a Lean block and an `unextracted` function fail it. A function is `unextracted` when the translation does not support its code, and so are the functions that call it. The others keep their results.

A model supports integer arithmetic, `div`, `rem`, `Integer.floor_div`, `Integer.mod`, `Bitwise`, comparisons, `if`, `case`, `cond`, guards, patterns, the pipe operator and calls of functions in the same module. It has two forms of repetition.

- A function can call itself on the tail of a list, or on `n - k` for a literal `k` where a condition shows that `n` is positive. The compiler writes the `termination_by` clause, and Lean proves the termination.
- `Enum.reduce/3`, `Enum.map/2`, `Enum.filter/2` and `Enum.sum/1` take a list or a range with an explicit step, such as `1..n//1`. The translation rejects `1..n`, because Elixir counts down when `n` is 0.

After the proof of `refines`, `check` generates the Lean block again, and `Facts.percent/1` calls `MyApp.Pricing.clamp/3` in place of the Lean body of `clamp`. A function replaces its spec only if:

- it has at least one parameter and no `requires`;
- its types and those of the spec are the same. With a spec that returns `Nat`, declare `returns: :nat`, not `:int`;
- the spec is a pure function whose types have no conditions to decide. A structure with a proof field, a `Subtype`, a function argument and `IO` cannot be replaced.

The types `Float`, `Float32`, `ByteArray` and `Fin n` have no contract type, so functions with them cannot be replaced either.

The generated code checks the type of each result of the Elixir function. It keeps the original Lean body and uses it for an argument outside the types of the contract. `@[noinline]` keeps Lean from inlining the spec into its callers before the replacement. When a spec ignores one of its parameters, Lean calls a copy without that parameter, so only direct calls from Elixir reach the Elixir function.

The replacement follows the proof:

1. After you edit a function, a helper or a proof, `status` reports `stale`. The generated code still calls the function, and a normal build does not detect this.
2. `sync` removes the stale replacement, and the generated code runs the Lean body again.
3. `check` with a valid proof enables the replacement again.

### Random tests

`use Leanfran.Verify` also defines `check_models/1` in the module. Call it, or `Leanfran.Testing.check_models/2`, from an ExUnit test. `Leanfran.Testing.check_all(:my_app)` tests all modules of an application. Both checks return `false` if they find no models.

```elixir
defmodule MyApp.PricingTest do
  use ExUnit.Case, async: true

  test "the functions agree with their Lean definitions" do
    assert Leanfran.Testing.check_models(MyApp.Pricing)
  end
end
```

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 mix test
```

Without the options `:runs` and `:seed` or these variables, each function gets 200 accepted inputs with seed 1. The inputs include boundary values. An input that fails the precondition is discarded, and the test fails when the number of discarded inputs exceeds 100 times the requested run count. The result is compared with the original Lean body, even after a replacement, and then the postconditions are checked in order. A counterexample is made smaller without changing its label and reason. Changing `x < lo -> lo` to `x < lo -> hi` above prints:

```text
MyApp.Pricing.clamp [refines]: mismatch (seed 1, run 0)
  input: x=0, lo=1, hi=0
  expected: 1, got: 0
```

Random `:int` and `:nat` values reach 2^64. Give a function that repeats a step `n` times a `requires` that limits `n`, as `sum_to` in [verified-clamp](../langs/Elixir/samples/verified-clamp) does. Such a function does not replace its spec.

## Limits

- `ByteArray.set` copies the bytes, so it takes O(n) time. Build long byte arrays with `push` or `append`, or use an `Array`.
- The BEAM stores integers of more than 60 bits as big integers. 64-bit arithmetic, such as a hash function, allocates memory for them and is slower than 32-bit arithmetic.
- The files and the `ST.Ref` cells of an `IO` function stay open until the public call returns. A long loop inside one call can reach the file descriptor limit of the system or fill the memory of the process. Split it into several calls. A cell cannot leave the call or the process that made it.
- `IO.Process`, `Task` and `Thunk` are not supported. Generation stops with 254 and names the missing extern when a function reaches one of these 11 symbols: `lean_io_process_spawn`, `lean_io_process_child_wait`, `lean_io_process_child_try_wait`, `lean_io_process_child_kill`, `lean_io_process_child_pid`, `lean_io_process_child_take_stdin`, `lean_io_as_task`, `lean_task_get_own`, `lean_mk_thunk`, `lean_thunk_pure` and `lean_thunk_get_own`.
- A Lean block must be in a `.ex` file. Scripts and tests with the extension `.exs` can call the functions of a block in `lib`.
- `sync` sees a `lean` call only when `use Leanfran` or `import Leanfran` is in the same file, or in the form `Leanfran.lean`. It does not find one that the `__using__` macro of another module enables.
- The freshness check runs when the project is compiled. In a running system, reload a module and its generated modules together. After a hot code reload of only one of them, old and new code call each other without an error.
- The translation does not support floats, field access of structs, string concatenation, default arguments, `try`, `with`, mutual recursion or calls of functions in other modules of the project.
- A proof covers the translated operations under the declared precondition. It relies on the translator, the compiler and the runtime. The random tests run the code of the project, so use them only on trusted projects.
- Generation skips functions with unsupported public types, such as function arguments and proof fields without a decision procedure, and functions with more than 255 parameters.
