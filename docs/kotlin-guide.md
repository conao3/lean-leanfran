# Kotlin

Compile a Lean block into Kotlin and call it from a Kotlin/JVM project. Lean and Lake run at build time.

## Install

Use JDK 21 or later, Kotlin 2.5, the Lean toolchain with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Add `io.github.conao3:leanfran-kotlin` from Maven Central at the version that `leanfran --version` prints.

Gradle (`build.gradle.kts`):

```kotlin
repositories { mavenCentral() }
dependencies {
    implementation("io.github.conao3:leanfran-kotlin:0.33.0")
}
```

Maven (`pom.xml`):

```xml
<dependency>
  <groupId>io.github.conao3</groupId>
  <artifactId>leanfran-kotlin</artifactId>
  <version>0.33.0</version>
</dependency>
```

The JAR has the runtime of the generated code and the scanner of Lean blocks. It depends on `kotlin-stdlib` and on `leanfran-java` of the same version, and on nothing else.

`leanfran` runs the scanner from the two leanfran JARs, without Gradle or Maven. It finds them in `~/.m2/repository`. Gradle keeps its downloads elsewhere, so download them once with `mvn dependency:get -Dartifact=io.github.conao3:leanfran-kotlin:<version>`, or set `LEANFRAN_KOTLIN_CLASSPATH` to the paths of the `leanfran-kotlin` and `leanfran-java` JARs, separated by `:`.

To build the JARs from source, run this command in the root of the checkout that built the compiler. It writes `leanfran-kotlin.jar` and `leanfran-java.jar` to `langs/Kotlin/test-out/`.

```sh
nix develop .#kotlin -c make -C langs/Kotlin jar-bundle
```

## Quick start

Save the project file `leanfran.toml` in the root of a Kotlin project.

```toml
[embed.kotlin]
```

Save `src/main/kotlin/app/Main.kt`.

```kotlin
package app

import io.github.conao3.leanfran.kotlin.LeanBlock

@LeanBlock(
    "range_check",
    """
    def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    theorem includesLower : inRange 10 = true := by decide
    """,
)
private class Blocks

fun main() {
    println(RangeCheck.inRange(10u))
}
```

Generate the object `RangeCheck` and check the theorem.

```sh
leanfran --lang kotlin sync
leanfran --lang kotlin check --require proved
```

Then build and run the program with Gradle or Maven, or with the Kotlin command line tools. It prints `true`.

```sh
kotlinc -jvm-target 21 -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d classes src/main/kotlin
kotlinr -cp "classes:$LEANFRAN_KOTLIN_CLASSPATH" app.MainKt
```

The samples are complete projects:

- [embed-range](../langs/Kotlin/samples/embed-range) has two Lean blocks, where one uses a structure of the other.
- [pricing](../langs/Kotlin/samples/pricing) compiles a standalone Lake module with a proof field, and reads JSON.
- [sum-to](../langs/Kotlin/samples/sum-to) compiles a recursive function, which runs as a loop.
- [verified-clamp](../langs/Kotlin/samples/verified-clamp) proves a Kotlin function, which then replaces its Lean definition.

## Lean blocks

Put `@LeanBlock(name, source, uses = [])` on a top-level `class`, `object` or `interface` in a named package. A `private class Blocks` that holds nothing else is enough. Import `LeanBlock` by its name, not with `*`. The annotation is repeatable, so one class can have several blocks. `@file:LeanBlock` is not supported, because the compiler writes no class for a file without functions and properties.

- `name` starts with a lowercase letter, followed by lowercase letters, digits and underscores. The Lean block `range_check` of the package `app` has the id `app.range_check` and becomes the object `app.RangeCheck`.
- `source` is the Lean code.
- `uses` lists the blocks that this block imports: `"ranges"` in the same package, or `"app.shapes.ranges"` in another one.

```kotlin
package app

import io.github.conao3.leanfran.kotlin.LeanBlock

@LeanBlock("base", "def twice (n : UInt32) : UInt32 := n * 2")
@LeanBlock("answer", "def answer (n : UInt32) : UInt32 := twice n + 2", uses = ["base"])
private class Blocks
```

`Answer.answer(20u)` returns `42u`.

The source must be a single string literal in one of these four forms:

| Literal | `$` in the Lean code | Escapes such as `\n` |
| --- | --- | --- |
| `"..."` | Write `\$` in front of a letter, `_` or `{` | Yes |
| `"""..."""` | Not in front of a letter, `_` or `{` | No |
| `$$"..."` | One `$` is a character | Yes |
| `$$"""..."""` | One `$` is a character | No |

`scan`, the first step of `sync`, rejects templates, `+`, references to constants, `.trimIndent()` and `.trimMargin()`, with the position in the source. It removes the common indentation of a raw string itself, so no call is necessary. Errors of Lean have the line and the column of the Kotlin source.

A string constant of a class file has at most 65,535 bytes in modified UTF-8, where a character outside the Basic Multilingual Plane takes 6 bytes. `scan` rejects a longer block. Split it and import the first part with `uses`.

`sync` builds the blocks in the Lake workspace `.leanfran/kotlin/workspace`. An unfinished theorem gives a warning and does not stop the generation. Run the proof gate `check --require proved` separately.

### Stale blocks

The first call of a public function, a constructor or `fromJson` compares the hash of the compiled annotation with the hash in the generated code. The check is `Lean.ensureFresh`. It throws `StaleException` when you edited the block and built the project without `sync`. It needs no source files, and it does not run the initializer of the class that has the annotation. The generated code does not run the check in an initializer (`<clinit>`) either, so loading its classes does not fail.

With `LEANFRAN_AUTO_SYNC=1`, a stale block runs `sync` once instead, with `LEANFRAN_CLI` or the `leanfran` on `PATH`. The project is the nearest directory with `leanfran.toml` or `build.gradle.kts`, from the working directory upwards. The running process keeps the code that it was compiled with, so rebuild the project.

## Types

| Lean | Kotlin |
| --- | --- |
| `Nat`, `Int` | `@Nat BigInteger`, `BigInteger` |
| `UInt8`, `UInt16`, `UInt32`, `UInt64` | `UByte`, `UShort`, `UInt`, `ULong` |
| `Int8`, `Int16`, `Int32`, `Int64` | `Byte`, `Short`, `Int`, `Long` |
| `USize`, `ISize` | `@USize ULong`, `@ISize Long`, always with 64 bits |
| `Fin n` | `@Fin("n") Int` up to 2^31, `Long` up to 2^63, and `BigInteger` above |
| `Bool`, `Float`, `Float32` | `Boolean`, `Double`, `Float` |
| `String` | `String` without unpaired surrogates |
| `Char` | `LeanChar`, one Unicode scalar value |
| `ByteArray` | Immutable `LeanBytes` |
| `Unit`, `PUnit` | `kotlin.Unit` |
| `List α`, `Array α` | `List<T>`, copied at the boundary |
| `Option α` | `T?` |
| `Option (Option α)` | `LeanSome<T?>?` |
| `α × β` | `kotlin.Pair<A, B>` |
| `Except ε α` | `LeanExcept<E, A>`, which is `LeanExcept.Error` or `LeanExcept.Ok` |
| Structures, named subtypes | `class` with a checked constructor |
| Inductive types without fields | `enum class` |
| Other inductive types | `sealed interface` with a nested class for each constructor |
| Anonymous subtypes | The type of the value, checked at the boundary |
| `IO α` | A blocking function that returns `T` and throws `LeanIOException` |
| `BaseIO α`, `EIO Empty α` | A blocking function that returns `T` |

The annotations `@Nat`, `@Fin`, `@USize` and `@ISize` document the range, which the Kotlin type does not have. A value outside the range throws `ValidationException`. Its `path()` starts at `$` and names the argument or the field, as in `$.items[1].quantity`.

`null` is `none`. For an option whose value can be `null` itself, `LeanSome` keeps the levels apart: `null` is `none`, `LeanSome(null)` is `some none` and `LeanSome(x)` is `some (some x)`.

`kotlin.Char` is a UTF-16 unit, which cannot hold every Lean `Char`. Create a `LeanChar` with `LeanChar.of(0x1F600)` or `LeanChar.fromStringSingle("a")`, and read its `code`. `LeanBytes.copyOf(bytes)` copies a `ByteArray`, and `toByteArray()` returns a new copy.

### Structures and inductive types

A generated class is not a `data class`. Its constructor copies lists, checks the ranges and runs the Lean deciders of the proof fields, and its properties are read-only. `copy` calls the constructor, so it checks the new value. There are no `componentN` functions, and a destructuring declaration does not compile. `equals` and `hashCode` compare the fields. They treat `NaN` as equal to itself and `0.0` as different from `-0.0`.

```kotlin
package app

import io.github.conao3.leanfran.kotlin.LeanBlock
import io.github.conao3.leanfran.kotlin.ValidationException
import java.math.BigInteger

@LeanBlock(
    "shop",
    """
    structure LineItem where
      cents : Nat
      quantity : Nat
      positive : 0 < quantity

    inductive Discount where
      | none
      | percent (value : Fin 101)

    def total (items : List LineItem) : Nat :=
      items.foldl (fun sum item => sum + item.cents * item.quantity) 0
    """,
)
private class Blocks

fun main() {
    val item = Shop.LineItem.fromJson("""{"cents":125,"quantity":3}""")
    val other = item.copy(quantity = BigInteger.TWO)
    println(Shop.total(listOf(item, other)))
    println(other.toJson())
    println(Shop.Discount.Percent(5).toJson())
    try {
        Shop.LineItem.fromJson("""{"cents":100,"quantity":0}""")
    } catch (e: ValidationException) {
        println("${e.path()}: ${e.message}")
    }
}
```

The program prints:

```text
625
{"cents":125,"quantity":2}
{"ctor":"Percent","fields":{"value":5}}
$.positive: 0 < quantity
```

Kotlin does not smart cast a public property of a class from another module. When the generated code is in a Gradle module of its own, copy a property to a local variable before you test it for `null` or for its class:

```kotlin
val discount = order.discount
if (discount is Shop.Discount.Percent) println(discount.value)
```

### IO

A function in `IO` blocks the calling thread, is not a `suspend` function and has `@Throws(LeanIOException::class)`. `LeanIOException` is a `java.io.IOException` with the text of the Lean error. A function in `BaseIO` or `EIO Empty` has no error of Lean. The validation of the arguments and the check of the block can still throw for all of them.

### JSON and JSON Schema

Generated classes, enums and sealed interfaces have `toJson()`, `fromJson(text)` and `jsonSchema(target)`. Read a constructor of an inductive type through its sealed interface.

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

Functions accept `NaN` and infinities, but JSON has no number for them: `toJson` and `fromJson` throw `ValidationException`. `fromJson` also rejects duplicate, unknown and missing keys, unpaired surrogates, Base64 in another form, numbers out of range and values that a Lean decider rejects.

`jsonSchema()` returns a schema for Draft 2020-12. Pass `"draft-07"` for Draft 7 or `"openapi-3.0"` for OpenAPI 3.0. The schema has the ranges and the numeric and length bounds that follow from the proof fields. Use `fromJson` to enforce all other predicates.

## Generated code

Lean docstrings (`/-- ... -/`) on public functions and types appear as KDoc comments.

Each Lean module becomes one `.kt` file with one `public object`, which has the types and the functions as members. `sync` writes the file of a Lean block to `_lean/` beside the source, such as `src/main/kotlin/app/_lean/RangeCheck.kt`, in the package of the source. The build of the project compiles it like its other sources. Commit the generated files, `leanfran.manifest.json` and `leanfran.lock`.

The generated code does not depend on the settings and the names of your project. It imports every type under an alias with the prefix `Lf_`, so a class `String` or a function `require` in your package does not change it. It compiles without warnings with `explicitApi()`, `-Werror` and the language versions 2.3 to 2.5.

The runtime comes from `leanfran-java`, which `leanfran-kotlin` shares with the Java backend. Both must have the same version. The first call into a Lean block compares them and throws `IllegalStateException` when a dependency constraint selected another `leanfran-java`.

The generated code updates arrays, strings and byte arrays in place when nothing else refers to them. Self tail calls are loops, and mutual tail calls use a trampoline, so neither needs stack. Other recursion uses the JVM stack. Run a deep one with `Leanfran.withStack(512L * 1024 * 1024) { Shop.total(items) }`, which starts a thread with a larger stack. Every call checks and copies its arguments and its result, so pass a large list once instead of calling a function for each element.

The internal functions and constants are in private objects of up to 200 declarations, because the JVM limits the size of a class file. A large Lean module can still take `kotlinc` a noticeable time. The file contains only the public definitions of the module and the functions that they reach, so mark helpers `private` in Lean and split unrelated definitions into several modules.

## Commands

- `leanfran --lang kotlin sync` generates the Kotlin files and updates `leanfran.manifest.json`.
- `leanfran --lang kotlin check` runs `sync`, translates the marked functions, checks theorems and obligations and updates `leanfran.lock`.
- `leanfran --lang kotlin status --output json` reports saved results and stale inputs. It needs Java and the two leanfran JARs, but no Lean, Lake or Kotlin compiler.
- `leanfran generate` builds standalone Lake modules from the project file.

`--dir <project>` selects another project directory. `check` and `status` accept `--require proved`.

`leanfran` exits with 1 for a stale block or an obligation that is stale, failed or `unextracted`, and with `--require proved` also for a missing one. It exits with 254 for a project error, such as a rejected literal, and with 255 for a missing tool or another version of the JARs.

`leanfran --lang kotlin module generate` writes the file of one compiled Lean module without a project file. See its `--help` for the options.

## Configuration

Every key of the table `[embed.kotlin]` in the project file is optional.

```toml
[embed.kotlin]
paths = ["src/main/kotlin"]
classpath = "lib/leanfran-kotlin.jar:lib/leanfran-java.jar"
compiler = "tools/kotlinc"
libraries = ["lib/money.jar"]
language-version = "2.5"
```

- `paths` lists the directories to scan recursively for `.kt` files. The default is `["src/main/kotlin"]`. The scan leaves out `.git`, `.gradle`, `.leanfran`, `build` and `target`, and does not follow symbolic links.
- `classpath` has the `leanfran-kotlin` and `leanfran-java` JARs, separated by `:`. `LEANFRAN_KOTLIN_CLASSPATH` takes precedence. When neither is set, `leanfran` uses the JARs of its version in `~/.m2/repository`.
- `compiler` selects the Kotlin compiler for the [verified functions](#verifying-functions): the directory of a distribution, its `lib` directory, or the JARs of a compiler.
- `libraries` lists JARs that the sources of verified functions need to compile.
- `language-version` is the Kotlin language version of the project, `"2.3"`, `"2.4"` or `"2.5"`. The default is `"2.5"`. Set it to the version of your build, since it changes how the compiler resolves a call.

Paths are relative to the project root.

Without a project file, the root is the nearest directory with `build.gradle.kts`, and the defaults apply. A project with `build.gradle` or `pom.xml` needs a `leanfran.toml`.

To compile a standalone Lake module, save the Lake package with `Pricing.lean` in the project directory and add a `[[generate]]` table.

```toml
[[generate]]
lang = "kotlin"
lake-dir = "."
output-dir = "generated"
path = "example"
modules = ["Pricing"]
```

`leanfran generate` writes `generated/Pricing.kt` with the object `example.Pricing`. Add `generated` to the source directories of the build.

- `path` is the Kotlin package. The files go directly into `output-dir`, not into a directory for each part of the package.
- `modules = [{ name = "Shop.LineItem", as = "CartItem" }]` sets the name of the object and of the file. The default is the last component of the module in PascalCase.
- `bind` maps a Lean namespace to an object that already has its types, such as `"Shop.Money" = "common.Money"`.

See the [generation guide](generate-guide.md) for globs and the order of the bindings.

## Verifying functions

`check` translates a marked Kotlin function into a Lean model, and states as an obligation that the model agrees with a Lean definition, its spec. You prove the obligation in Lean.

The translation runs a Kotlin compiler, but never your code. It uses the first compiler that is set or installed: `LEANFRAN_KOTLIN_COMPILER`, `compiler` of the project file, `KOTLIN_HOME`, the `kotlinc` on `PATH`, and `kotlin-compiler-embeddable` in `~/.m2/repository`. Kotlin 2.4 and 2.5 are supported, and another version exits with 255. A project without marked functions needs no compiler.

### Marking a function

Save `src/main/kotlin/shop/Clamp.kt`.

```kotlin
package shop

import io.github.conao3.leanfran.kotlin.LeanBlock
import io.github.conao3.leanfran.kotlin.Model

@LeanBlock(
    "facts",
    """
    @[noinline] def clamp (x lo hi : Int32) : Int32 :=
      if x < lo then lo else if x > hi then hi else x

    def percent (x : Int32) : Int32 := clamp x 0 100
    """,
)
private class Specs

@Model(refines = "clamp")
fun clamp(x: Int, lo: Int, hi: Int): Int {
    if (x < lo) return lo
    return if (x > hi) hi else x
}
```

Save `src/main/kotlin/shop/Main.kt`.

```kotlin
package shop

fun main() {
    check(Facts.percent(250) == 100)
    check(LeanfranModelTests.run()) { "a model test failed" }
    println("verified clamp passed")
}
```

Mark a top-level function, or a function of a top-level `object`. The annotations refer to definitions by their Lean names, with their namespace.

- `@Model(refines = "clamp")` names the Lean definition that the function computes.
- `@Model(refines = "clamp", requires = "ordered")` also names a precondition, a Boolean predicate of the arguments.
- `@Ensure(label = "bounded", pred = "isBounded")` adds a postcondition. Its predicate takes the arguments followed by the result. A function can have several, with different labels, and does not need `refines` then.

The types of the function select the types of the spec:

| Kotlin | Lean |
| --- | --- |
| `Byte`, `Short`, `Int`, `Long` | `Int8`, `Int16`, `Int32`, `Int64` |
| `UByte`, `UShort`, `UInt`, `ULong` | `UInt8`, `UInt16`, `UInt32`, `UInt64` |
| `BigInteger` | `Int` |
| `@Nat Int`, `@Nat Long`, `@Nat BigInteger` as a parameter | `Nat` |
| `Boolean`, `String`, `Unit` | `Bool`, `String`, `Unit` |
| `List<T>`, `Pair<A, B>`, `T?` | `List`, `Prod`, `Option` |

For a spec that returns `Nat`, return `BigInteger`. The obligation of a function with a `@Nat` parameter is for every `Nat`, and the model converts the argument to the Kotlin type first.

### Obligations and proof status

Run `leanfran --lang kotlin check`. It writes the model to the workspace and prints `shop.clamp [refines]: missing`. The model of `shop.clamp` is `LeanKotlinModel.shop.clamp`. When its operations can throw, such as a division, the obligation states that the model returns the value of the spec without an exception.

Prove the obligation in `lean/Proofs/Clamp.lean`.

```lean
import LeanKotlinModels

namespace LeanKotlinModel.shop

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp, decide_eq_true_eq]

end LeanKotlinModel.shop
```

Run `leanfran --lang kotlin check --require proved` as the proof gate, for example in CI. It exits with 1 unless every theorem of the blocks and every obligation is proved. A missing proof, `sorry`, an unexpected axiom or an `unextracted` function fails the gate. A function is `unextracted` when the translation does not support its code, and so are the functions that call it. The message has the reason and the line. Other functions keep their results.

Once the `refines` obligation is proved, `check` generates the Lean block again, and `Facts.percent` calls the Kotlin function `clamp` instead of the Lean body. The function replaces its spec only if:

- it has at least one parameter, no receiver, no overloads and no `requires`;
- it is `public` or `internal`, so that the generated code can call it;
- its types are those of the spec, up to `@Nat`;
- its model does not depend on another function that replaces its spec.

The spec must be a pure definition whose types are in the table above. A definition with a structure, an inductive type, `Array`, `Char`, `ByteArray`, `Float`, `Fin`, `USize`, `Except`, a nested `Option`, a subtype, a function argument or `IO` is never replaced. A function can still have a proof for a spec that it does not replace.

The generated code keeps the original Lean body of a replaced spec, in functions with the prefix `_spec_`. It calls this body when an argument is outside the range of the Kotlin type, such as a `Nat` above `Int.MAX_VALUE` for `@Nat Int`.

A build does not detect an edit of a verified function. After you edit it, a helper or a proof, run `sync`, which removes the stale replacement. Then run `check` to enable it again, and rebuild the project. The state of a function depends on all handwritten sources in `paths`, because a new overload in another file can change what a call means.

### Random tests

`sync` and `check` write the object `LeanfranModelTests` to `_lean/LeanfranModelTests.kt` in each package with marked functions. It is `internal`, so call `run()` from the same Gradle module, for example in a unit test. It tests every marked function of the package against the Lean definitions, including a function that is `unextracted`. It prints a counterexample to standard error, continues with the other functions, and returns `false` when one failed.

`run()` also returns `false` when it cannot call a marked function: one that is `private`, `suspend` or generic, has a `vararg` parameter, or has a parameter of a type without a Lean equivalent. It prints a line such as:

```text
app.hidden [model]: the random tests do not support a private function
```

Keep the marked functions of two packages in separate directories. Each package has its own `LeanfranModelTests.kt`, so `sync` exits with 254 when a directory would need two of them.

```sh
export LEANFRAN_RUNS=500 LEANFRAN_SEED=1
kotlinc -jvm-target 21 -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d classes src/main/kotlin
kotlinr -cp "classes:$LEANFRAN_KOTLIN_CLASSPATH" shop.MainKt
```

Without the variables, each function gets 200 accepted inputs with seed 1. The inputs include boundary values. An input that fails the precondition is discarded, and the test fails when the number of discarded inputs exceeds 100 times the requested run count. The result is compared with the original Lean body, even after the replacement, and then the postconditions are checked in the order of the source. A counterexample is shrunk without a change of its label and reason. An exception of the function appears as `failed: <reason>`. Changing `return lo` to `return hi` above prints:

```text
shop.clamp [refines]: mismatch (seed 1, run 0)
  input: x=0, lo=1, hi=0
  expected: 1, got: 0
```

## Limits

- The generated code runs on the JVM, with JDK 21 or later. It needs Kotlin 2.5 as the compiler of the project and one of the language versions 2.3 to 2.5. Android, Kotlin Multiplatform, Kotlin/Native and shrinking with R8 or ProGuard are not supported.
- The generated API is for Kotlin. Functions with `UInt` or `LeanChar` have mangled names that Java code cannot call. Use the [Java backend](java-guide.md) for Java.
- The translation sees the sources in `paths` and the JARs in `libraries`. When several modules share the package of a marked function, list their JARs in `libraries`: without them, the compiler could miss an overload and resolve a call to another function. A model can call only functions in the sources of `paths`, not those of a JAR.
- An unresolved import, or another error outside the body of a function, makes every marked function of the file `unextracted`. The compiler could otherwise resolve a call to a different function of the same package. Add the missing JAR to `libraries`, or move the function to a file without the import. When `libraries` is set, an error in any function body of the file has the same effect.
- A model supports local variables, `if`, `when`, `for` over ranges and lists, `while`, `do`, `break`, `continue`, `?.`, `?:`, `!!`, smart casts, string templates, `throw`, `require` and `check` without a message, self recursion, and calls of other pure functions. Loops and recursion get 100,000 steps, and a model that needs more has no proof of its result.
- A model does not support `Double`, `Float`, `Char`, classes, lambdas and functions that take one, `try`, jumps out of an inner loop, `vararg`, omitted default arguments, `suspend` and generic functions, mutual recursion, `assert`, mutable properties, and objects or files whose initialization may have effects.
- `String.length` counts UTF-16 units in Kotlin, while Lean counts characters. `"😀".length` is 2, and its Lean length is 1. A model translates `length` as the number of UTF-16 units.
- `IO` supports what the shared Java runtime supports: files, standard output and standard error, environment variables, the monotonic clock and references. A module that reaches tasks or processes, such as `IO.asTask` or `IO.Process.spawn`, does not generate, and `leanfran` exits with 254 and the names of the missing externs. A function with effects has no model.
- Generation skips functions with unsupported public types, such as function arguments and undecidable proof fields. `leanfran generate` prints the reason for each.
- A function or a constructor can have up to 255 JVM parameter slots, where `Long`, `ULong` and `Double` take two. `copy` needs some of them.
- A proof covers the translated operations under the declared precondition. It relies on the translator, the compiler and the runtime. The random tests execute project code, so run them only on trusted projects.
