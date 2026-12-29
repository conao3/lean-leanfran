# Dart

Compile a Lean block to a Dart library and call its functions. The generated code uses the `leanfran` package at runtime. Lean and Lake are build tools.

## Install

Use Dart 3.14.3 or later on 64-bit Linux or macOS, Lean 4.37.1 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). The programs run on the 64-bit native Dart VM, from source or compiled ahead of time. The package has no dependencies. Give the exact version that `leanfran --version` prints, since the compiler rejects a package of another version.

```sh
dart pub add leanfran:0.32.0
```

To run from a source checkout, build the compiler in the checkout and use a path dependency on its directory `langs/Dart`.

```sh
lake build leanfran
export PATH="$PWD/.lake/build/bin:$PATH"
```

## Quick start

In a Dart package with the name `my_app`, save the project file `leanfran.toml` beside `pubspec.yaml`.

```toml
[embed.dart]
```

Save this as `lib/src/facts.dart`.

```dart
import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
def inside (x lo hi : Int) : Bool := lo ≤ x && x ≤ hi

theorem lower (lo hi : Int) (h : lo ≤ hi) : inside lo lo hi = true := by
  simp [inside, h]
''');
```

Save this as `bin/main.dart`.

```dart
import 'package:my_app/src/_lean/facts.dart';

void main() {
  for (final x in [2, 6]) {
    print(Facts.inside(BigInt.from(x), BigInt.two, BigInt.from(5)));
  }
}
```

Run `sync` before you start the program, because it writes the library that `main.dart` imports.

```sh
leanfran --lang dart sync
dart run bin/main.dart
leanfran --lang dart check --require proved
```

The program prints `true` and `false`.

The [samples](../langs/Dart/samples) are complete packages. [embed-range](../langs/Dart/samples/embed-range) has a structure with a proof field, and [verified-clamp](../langs/Dart/samples/verified-clamp) has proofs of Dart functions.

## Lean blocks

A Lean block is a public top-level constant of a library. Its arguments are the name and the source of the block. The name starts with a lowercase letter, has lowercase letters, digits and underscores, and is unique in the project. Write the source as one raw string, so that Dart leaves `\` and `$` as they are. The compiler reads the file without running it, so `sync` rejects interpolation, adjacent strings and computed arguments. A block cannot be in a file with `part of`.

`uses` lists the names of the blocks that this one imports.

```dart
import 'package:leanfran/leanfran.dart';

const base = LeanBlock('base', r'''
def twice (n : UInt32) : UInt32 := n * 2
''');

const answer = LeanBlock(
  'answer',
  r'''
def answer (n : UInt32) : UInt32 := twice n + 2
''',
  uses: ['base'],
);
```

`Answer.answer(20)` returns 42. The types of a used block come from its own library, so both libraries accept the same values.

`sync` writes the library of a block to `_lean/<name>.dart` beside the source. Put the blocks below `lib/src/`, because Dart treats the libraries there as private to the package. Export the generated types and functions that other packages need from a library in `lib/`.

The first use of a library compares its Lean block, and every block that it reaches through `uses`, with the source that the generated code comes from. The constants are part of the program, so this works with `dart run` and in an executable of `dart compile exe`, without the source files. An edited block throws `StaleBlockException` with the text `run 'leanfran --lang dart sync'`.

Set `LEANFRAN_AUTO_SYNC=1` to run `sync` at that point. The program continues with the old generated code, and the next start has the new one. `LEANFRAN_CLI` gives the path of the compiler, by default `leanfran` on `PATH`.

## Types

| Lean | Dart |
| --- | --- |
| `Bool`, `String` | `bool`, `String` |
| `UInt8`, `UInt16`, `UInt32`, `Int8` through `Int64`, `ISize` | `int` in the range of the type |
| `UInt64`, `USize`, `Nat`, `Int`, `Fin n` | `BigInt` in the range of the type |
| `Float`, `Float32` | `double` |
| `Char` | `LeanChar` |
| `Unit`, `ByteArray` | `LeanUnit`, `LeanBytes` |
| `List α`, `Array α` | `List<T>` |
| `Option α` | `T?`, or `LeanSome<T>?` when `T` itself can be `null` |
| `Prod α β` | `LeanPair<A, B>` |
| `Except ε α` | `LeanExcept<E, A>`, which is a `LeanOk` or a `LeanErr` |
| Structures | `final class` with named arguments and `copyWith` |
| Inductive types whose constructors have no fields | `enum` |
| Other inductive types | `sealed class` with a subclass for each constructor |
| A named `Subtype` | `final class` with the field `value` |
| `IO α`, `BaseIO α`, `EIO Empty α` | A synchronous function that returns `T` |

A value outside the range of its type throws `ValidationException`. Its `path` starts at `$` and names the argument or the field, as in `$.items[1].quantity`.

A Dart string can have unpaired surrogates, which Lean has no value for. A function rejects such a string. `LeanChar(0x1F600)` and `LeanChar.fromString('a')` make a character, and `LeanBytes.fromList(bytes)` copies bytes. Lists are copied in both directions, so a later change of an argument does not reach Lean or a generated object.

`null` is `none`. For an `Option (Option α)`, `null` is `none`, `LeanSome(null)` is `some none` and `LeanSome(x)` is `some (some x)`.

### Structures and inductive types

Save this as `lib/src/shop.dart` and run `sync`.

```dart
import 'package:leanfran/leanfran.dart';

const shop = LeanBlock('shop', r'''
structure LineItem where
  cents : Nat
  quantity : Nat
  positive : 0 < quantity
  note : Option String

inductive Discount where
  | none
  | percent (value : Fin 101)

def total (items : List LineItem) : Nat :=
  items.foldl (fun sum item => sum + item.cents * item.quantity) 0
''');
```

This program uses the types.

```dart
import 'package:leanfran/leanfran.dart';
import 'package:my_app/src/_lean/shop.dart';

void main() {
  final item = LineItem.fromJson('{"cents":125,"quantity":3,"note":{}}');
  final other = item.copyWith(
    quantity: BigInt.two,
    note: const LeanSome('gift'),
  );
  print(Shop.total([item, other]));
  print(other.toJson());
  final Discount discount = DiscountPercent(BigInt.from(5));
  print(switch (discount) {
    DiscountNone() => 'none',
    DiscountPercent(:final value) => '$value percent',
  });
  print(discount.toJson());
  try {
    item.copyWith(quantity: BigInt.zero);
  } on ValidationException catch (e) {
    print(e);
  }
}
```

It prints:

```text
625
{"cents":125,"quantity":2,"note":{"value":"gift"}}
5 percent
{"ctor":"Percent","fields":{"value":5}}
$.positive: 0 < quantity
```

The constructor of a structure takes named arguments. They are required, except for an option, which is `none` when you leave it out. A constructor with fields of an inductive type takes positional arguments. Every constructor checks the ranges and runs the Lean deciders of the proof fields. `copyWith` calls the constructor, so it checks the new value. Its argument for an option is a `LeanSome`, so `copyWith(note: const LeanSome(null))` removes the note.

The names are in camel case, and a name that Dart or the generated class needs, such as `class` or `toJson`, gets the suffix `2`.

### IO

An `IO` function runs before it returns and does not make a `Future`. An error of Lean throws `LeanIOException`. A function in `BaseIO` or `EIO Empty` has no error of Lean. The check of the arguments and of the block can still throw for all of them.

### JSON and JSON Schema

Structures and inductive types have `toJson()`, `fromJson(text)` and `jsonSchema(target)`. A constructor of an inductive type is read through its sealed class.

| Lean value | JSON |
| --- | --- |
| Structure | Object with the Lean field names, without proof fields |
| Inductive type without fields | Name of the constructor as a string, with an uppercase first letter |
| Other inductive type | `{"ctor":"Percent","fields":{"value":5}}` |
| Integer types and `Fin` | Integer without a fraction or an exponent |
| `Float`, `Float32` | Number |
| `Bool`, `String`, `Unit` | Boolean, string, `null` |
| `Char` | String with one character |
| `ByteArray` | Standard Base64 with padding |
| `List`, `Array` | Array |
| `none`, `some x` | `{}`, `{"value":x}` |
| Pair | `{"fst":x,"snd":y}` |
| `Except.error e`, `Except.ok x` | `{"error":e}`, `{"value":x}` |

`fromJson` rejects duplicate, unknown and missing keys, unpaired surrogates, Base64 in another form, numbers out of range and values that a Lean decider rejects. A text can nest 128 levels, and a number can have 4096 characters. NaN and the infinities have no JSON text.

`jsonSchema()` returns a schema for Draft 2020-12. Pass `'draft-07'` for Draft 7 or `'openapi-3.0'` for OpenAPI 3.0. The schema has the ranges and the numeric and length bounds that follow from the proof fields. Use `fromJson` to enforce the other conditions.

## Generated code

Lean docstrings (`/-- ... -/`) on public functions and types appear as `///` documentation comments.

Each Lean module becomes one library. It has the public types and an `abstract final class` with the functions, such as `Facts` for the block `facts`. Commit the generated files with your sources.

The members `$codec`, `$shape` and `$fields` of the generated types and the library `package:leanfran/rt.dart` are internal to generated code. Use the constructors, the functions, `toJson`, `fromJson` and `jsonSchema` instead.

The generated code does not depend on the settings and the names of your package:

- `// @dart=3.7` selects the language version, whatever `pubspec.yaml` says.
- `// dart format off` keeps `dart format` from changing the file.
- `// ignore_for_file: type=lint, type=warning` turns off the lints and the warnings.
- `import 'dart:core' as $c;` and the prefixes `$lf` and `$rt` keep the names of `dart:core` and of the package apart from the Lean names.

A project whose `analysis_options.yaml` has `cannot-ignore` does not accept the third comment for the rules in that list. Leave the generated code out of the analysis there.

```yaml
analyzer:
  exclude: ['**/_lean/**']
```

A tail call of a function to itself is a loop, and a function with join points is a state machine in one `switch`. Other tail calls return a `TailCall` object to a trampoline. None of them needs stack.

The collector of Dart owns the memory. The runtime also keeps Lean's reference count for each object, which only decides whether an array, a string or a structure can be updated in place. Every call checks and copies its arguments and its result, so pass a large list once instead of calling a function for each element.

`==` and `hashCode` of the generated types compare the structure of the values, including the items of lists. A NaN equals every NaN, and `0.0` differs from `-0.0`. `Lean.deepEquals` and `Lean.deepHash` do the same for any value, such as a `List` that a function returns.

## Commands

- `leanfran --lang dart sync` builds the Lean blocks in the Lake workspace `.leanfran/dart/workspace` and updates the generated code and `leanfran.manifest.json`.
- `leanfran --lang dart check` also translates the marked functions, checks theorems and obligations and writes `leanfran.lock`.
- `leanfran --lang dart status --output json` reports the saved results and stale inputs without Lean or Lake.
- `leanfran generate` compiles the modules of Lake packages from the project file.
- `leanfran config check` checks the project file without building anything.
- `leanfran --lang dart module generate` writes the library of one compiled Lean module without a project file. See its `--help` for the options.

`--dir <project>` selects another project directory. Add `--require proved` to `check` or `status` to fail for anything that is not proved.

The commands exit with 1 for a stale Lean block or an obligation that is stale, failed or `unextracted`, and with `--require proved` also for a missing proof or a `sorry`. They exit with 254 for an error in the project, and with 255 for a missing tool or a package of another version.

Commit the generated code, `leanfran.manifest.json`, `leanfran.lock` and the proofs. Leave the directory `.leanfran` out of Git.

## Configuration

The table `[embed.dart]` of the project file has two optional keys.

```toml
[embed.dart]
paths = ["lib"]
cli = "../lean-leanfran/langs/Dart/bin/leanfran.dart"
```

- `paths` lists the directories to scan for `.dart` files. The default is `["lib"]`. They must be below the project root. The scan leaves out `test-out` and directories whose name starts with a dot, and does not follow symbolic links.
- `cli` is the script `bin/leanfran.dart` of the package. `LEANFRAN_DART_CLI` takes precedence. Without either, leanfran reads the nearest `.dart_tool/package_config.json`, which `dart pub get` writes, also for the packages of a pub workspace.

leanfran starts this script with the `dart` on `PATH`. It does not start `pub` and does not run the code of the project. Without a project file, the root is the nearest directory with `pubspec.yaml`.

To compile a Lake package, add a `[[generate]]` table.

```toml
[[generate]]
lang = "dart"
lake-dir = "lean"
output-dir = "lib/src/generated"
modules = ["Shop.Order", { name = "Shop.LineItem", as = "cart_item" }]

[generate.bind]
"Shop.Money" = "package:common/money.dart"
```

`leanfran generate` writes `order.dart` with the class `Order` and `cart_item.dart` with the class `CartItem`.

- `as` sets the name of the file in snake case, and the class has the same name in PascalCase. The default is the last component of the module.
- `bind` maps a Lean namespace to the library that already has its types, as a `package:` URI or a relative one.
- `path` is an error for Dart. A Dart library has no name for a prefix to change, and the libraries of a table import each other by relative URIs. `output-dir` alone decides where they are.

See the [generation guide](generate-guide.md#names-and-files) for globs and the order of the bindings.

## Verifying functions

`check` translates a marked Dart function into a Lean model, and states as an obligation that the model agrees with a Lean definition, its spec. You prove the obligation in Lean. The translation never runs your code.

### Marking a function

Save this as `lib/src/pricing.dart` in the quick start project.

```dart
import 'package:leanfran/leanfran.dart';

const pricing = LeanBlock('pricing', r'''
@[noinline] def clamp (x lo hi : Int64) : Int64 :=
  if x < lo then lo else if x > hi then hi else x

def percent (x : Int64) : Int64 := clamp x 0 100
''');

@LeanModel(refines: 'pricing.clamp')
int clamp(int x, int lo, int hi) {
  if (x < lo) return lo;
  return x > hi ? hi : x;
}
```

Mark a public top-level function with a body. A reference is `<block>.<definition>`.

- `@LeanModel(refines: 'pricing.clamp')` names the Lean function that the Dart function computes.
- `@LeanModel(requires: 'pricing.allowed')` names a Boolean precondition of the arguments. It can be next to `refines`.
- `@LeanEnsure('bounded', 'pricing.bounded')` adds a postcondition with a label. Its predicate takes the arguments followed by the result. A function can have several.

A contract needs `refines` or a `@LeanEnsure`. The parameters are positional and required, and their types select the types of the spec.

| Dart | Lean |
| --- | --- |
| `int`, `BigInt` | `Int64`, `Int` |
| `@leanNat int`, `@leanNat BigInt` | `Nat` |
| `bool`, `String` | `Bool`, `String` |
| `List<T>` | `List` |
| `LeanPair<A, B>` | `Prod` |
| `T?` | `Option` |
| `LeanUnit` | `Unit` |

A function with `LeanUnit` in its types can have a proof, but it does not replace its spec, because compiled Lean code drops such arguments.

Put `@leanNat` before a parameter of type `int` or `BigInt`, or before a function that returns `BigInt`.

The file of a marked function is closed: every name in it must have one meaning that the translation can see. The file may import only `package:leanfran/leanfran.dart`, `package:leanfran/testing.dart` and generated code. It cannot have a `part`, a conditional or deferred import, a `@dart` comment or a declaration with a name such as `int`, `BigInt` or `List`. A marked function can call the functions of its own file, but no generated code. Put other code into another file.

`scan` recognizes `@LeanModel`, `@LeanEnsure` and `LeanBlock` by name. Write them directly: a constant that holds the annotation, such as `const clampModel = LeanModel(refines: 'pricing.clamp');` with `@clampModel`, or a `typedef` for `LeanBlock` or an annotation class hides the function or the block from `sync`, `check` and `status`.

A model supports the operators of `int`, `BigInt` and `bool`, `abs`, `remainder`, `sign`, `isEven`, `isOdd`, `isNegative` and `BigInt.from`, the `length` and the tests for emptiness of strings and lists, `+` for strings and lists, list literals and reads by index, `??`, `!`, `?.`, local variables, `if`, the loops `for`, `while` and `do` with `break` and `continue`, `throw` and recursion of a function on itself. Arithmetic of `int` wraps at 64 bits, as on the VM.

### Obligations and proof status

Run `leanfran --lang dart check`. It translates the function and the functions that it calls and prints `lib/src/pricing.dart:clamp [refines]: missing`. The obligation states that the model returns the value of the spec without an exception. Prove it in `lean/Proofs/Pricing.lean`.

```lean
import LeanDartModels

namespace LeanDartModel.lib.src.pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp, LeanDartLib.Dart.lt, LeanDartLib.Dart.gt, decide_eq_true_eq]

end LeanDartModel.lib.src.pricing
```

Use `leanfran --lang dart check --require proved` as the proof gate, and run it before the build, for example as the first step in CI. The build itself does not read the proofs. A missing proof, `sorry`, an extra axiom, an unproved theorem of a Lean block and an `unextracted` function fail the gate. A function is `unextracted` when the translation does not support its code, and so are the functions that call it. The others keep their results.

After the proof of `refines`, `check` generates the Lean block again, and `Pricing.percent` calls the Dart function `clamp` in place of the Lean body. A function replaces its spec only if:

- it has at least one parameter and no `requires`;
- its types and those of the spec are the same. With a spec that takes or returns `Nat`, use `@leanNat`;
- the spec is a pure function whose types have no conditions to decide and no `Unit`.

The types without a model cannot be replaced: `double`, `LeanChar`, `LeanBytes`, `LeanExcept`, generated structures and inductive types, a `Subtype`, function arguments and `IO`.

The generated code keeps the original Lean body as a copy whose name has `_spec_`. It calls the copy when an argument is outside the range of the Dart type, such as a `Nat` above 2^63 - 1 for `@leanNat int`. The random tests also call it. `@[noinline]` keeps Lean from inlining the spec into its callers before the replacement.

A proof belongs to the hash of its function, which covers:

- the text of the function and of the functions of the same file that it reaches, without comments and white space;
- the `import`, `export`, `part` and `library` directives of the file, its `@dart` comment and the names of its top-level declarations;
- the SDK constraint and the language version of the package, from `environment.sdk` in `pubspec.yaml`;
- the version of the translator.

An edit of a function that the marked one does not reach changes nothing, and neither does a function with the same name in another file.

The replacement follows the proof:

1. After you change an input of the hash, the Lean spec or a proof, `status` reports `stale`. The generated code still calls the function, and neither the build nor the program detects this.
2. `sync` removes the stale replacement, and the generated code runs the Lean body again.
3. `check` with a valid proof enables the replacement again.

### Random tests

`sync` and `check` also write the class `LeanfranModelTests` to an `_lean/` directory of the project. `LeanfranModelTests.run()` tests the marked functions against their Lean definitions and returns `false` when one failed. Import the library in a test and call it.

```dart
void main() {
  if (!LeanfranModelTests.run()) throw StateError('a model test failed');
}
```

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 dart run test/models.dart
```

Without the variables, the settings are `LEANFRAN_RUNS=200` and `LEANFRAN_SEED=1`. The inputs include boundary values. An input that fails the precondition is discarded, and the test fails when the number of discarded inputs exceeds 100 times the requested run count. The result is compared with the original Lean body, even after a replacement, and then the postconditions are checked in order. The other functions are tested also after a failure.

A counterexample is made smaller without changing its label and reason. Changing `return lo` to `return hi` above prints:

```text
lib/src/pricing.dart:clamp [refines]: mismatch (seed 1, run 0)
  input: x=0, lo=1, hi=0
  expected: 1, got: 0
```

## Limits

- The runtime needs the 64-bit native Dart VM. Compilation to JavaScript or WebAssembly, 32-bit systems and Flutter are not supported.
- Recursion that is not a tail call uses the stack of the isolate, which leanfran cannot make larger. There is no `withStack` as in other languages. A call can nest about 10,000 to 57,000 frames, depending on the function and on whether the program is compiled ahead of time. A deeper one throws `StackOverflowError`. Use tail recursion or a fold in Lean.
- The transcendental functions of `Float` and `Float32`, such as `sin`, `exp`, `log` and `pow`, and `fma` are not in the runtime, because `dart:math` can give other results than Lean's C library. This concerns 42 symbols. Generation stops with 254 and names the missing extern when a function reaches one of them. `sqrt`, `floor`, `ceil`, `round` and `abs` are supported.
- A file with marked functions can import only the package and generated code. A function that needs another library of the project is `unextracted`.
- A model reads a `List` argument as a value that does not change. The proof does not cover an own class that implements `List` and returns other items at each read. Generated code always passes a list of its own.
- A loop or a recursion of a model ends after 100,000 steps with an error, so a proof of `refines` needs a bound of the steps. `for` over a list has no such limit.
- A model has no limit of the stack, so a proof of a recursive function does not show that the call fits on the stack of the VM. Use a loop when the depth can exceed about 10,000.
- A JSON text can nest 128 levels. A value of a recursive generated type can nest about 2,000 to 4,000 levels at a call, depending on the type and on whether the program is compiled ahead of time. A deeper one throws `StackOverflowError`.
- `System.FilePath.metadata` returns 1 as `numLinks`, because the `FileStat` of Dart does not have the number of links. It reports a device file as missing.
- A handle for `append` goes to the end of the file before each write, in two steps. Give a file only one writer at a time.
- A Lean block and a marked function must be in a library file, not in one with `part of`.
- Another package can import a generated library in `lib/_lean/`. Keep the Lean blocks below `lib/src/` to make it private.
- Tasks, threads and `IO.Process` are not supported.
- Generation skips functions with unsupported public types, such as function arguments and proof fields without a decision procedure.
- A proof covers the translated operations under the declared precondition. It relies on the translator, the compiler and the runtime. The random tests run the code of the project, so use them only on trusted projects.
