# Java

leanfran compiles Lean 4 modules to Java 21. The generated code uses a runtime that depends only on `java.base`. The same JAR includes a source scanner that needs a full JDK.

## Install

Install the `leanfran` compiler, the Lean toolchain selected by its `lean-toolchain` file and a full JDK 21 or later. In a checkout, `nix develop .#java` provides Lean and JDK 21. For a published compiler release, use `io.github.conao3:leanfran-java` from [Maven Central](https://central.sonatype.com/artifact/io.github.conao3/leanfran-java) at the same version as `leanfran --version`.

Maven (`pom.xml`):

```xml
<dependency>
  <groupId>io.github.conao3</groupId>
  <artifactId>leanfran-java</artifactId>
  <version>0.32.0</version>
</dependency>
```

Gradle (`build.gradle.kts`):

```kotlin
repositories { mavenCentral() }
dependencies {
    implementation("io.github.conao3:leanfran-java:0.32.0")
}
```

For a source checkout, `make build BACKENDS=Java` at the repository root builds `.lake/build/bin/leanfran` and `langs/Java/test-out/leanfran-java.jar` without Maven. Add the JAR to your classpath, or run `nix develop .#java -c mvn -f langs/Java/pom.xml install` to install the checkout's version locally.

For Lean blocks the compiler can find a matching JAR in the default local Maven repository. For Gradle or a JAR built from source, set `LEANFRAN_JAVA_CLASSPATH` to its absolute path. See [Configuration](#configuration) for the lookup order and [Publishing](java-development.md#publishing) for how releases reach Central.

## Quick start

In a Lake project, add `Shop/Cart.lean` to a library that Lake builds:

```lean
def subtotal (price quantity : Nat) : Nat := price * quantity
```

At the root of that project, write the project file `leanfran.toml`:

```toml
[[generate]]
lang = "java"
lake-dir = "."
output-dir = "gen"
path = "org.example"
modules = ["Shop.Cart"]
```

Run `leanfran config check` and `leanfran generate` with the compiled `leanfran` executable on your `PATH`. The public methods are in `gen/org/example/cart/Cart.java`. Create `App.java` in the Lake project directory:

```java
import java.math.BigInteger;
import org.example.cart.Cart;

public class App {
    public static void main(String[] args) {
        System.out.println(Cart.subtotal(BigInteger.valueOf(12), BigInteger.valueOf(3)));
    }
}
```

Set `LEANFRAN_JAR` to the runtime JAR's absolute path. Compile the whole generated package and run the program:

```sh
javac --release 21 -encoding UTF-8 -Xlint:all -Werror \
  -cp "$LEANFRAN_JAR" -d classes gen/org/example/cart/*.java App.java
java -cp "classes:$LEANFRAN_JAR" App
```

The program prints `36`. See the [pricing and sum-to samples](../langs/Java/samples) for complete projects and `make -C langs/Java/samples test` to run them from the checkout.

## Lean blocks

Put this in `src/app/Facts.java` in a Java project:

```java
package app;

import io.github.conao3.leanfran.LeanBlock;

@LeanBlock("""
    def twice (n : UInt32) : UInt32 := n + n
    theorem twice_two : twice 2 = 4 := by decide
    """)
public final class Facts {}
```

Add `[embed.java]` to the project file `leanfran.toml`, or run in a Maven project with a `pom.xml`. With the JAR path from Quick start:

```sh
export LEANFRAN_JAVA_CLASSPATH="$LEANFRAN_JAR"
leanfran --lang java sync
javac --release 21 -encoding UTF-8 -Xlint:all -Werror \
  -cp "$LEANFRAN_JAR" -d classes src/app/Facts.java src/app/facts/*.java
leanfran --lang java check --require proved
leanfran --lang java status
```

The block name is the annotated type's qualified name, `app.Facts`. The compiler builds `LeanJavaEmbed.app.Facts` in the Lake workspace `.leanfran/java/workspace` and installs the generated code next to the owner in `src/app/facts/`. Call `app.facts.Facts.twice(3)` to get `6L`. The [embed-range sample](../langs/Java/samples/embed-range) includes an application and its checked-in outputs.

On the first public call the facade compares the SHA-256 of the compiled annotation's UTF-8 value with its generated hash. A missing or changed block throws `IllegalStateException` before the method runs. Recompile the owner after editing it. With `LEANFRAN_AUTO_SYNC=1` the runtime can run `LEANFRAN_CLI` (default: `leanfran` on PATH) in a project identified by `leanfran.toml` or `pom.xml` in or above the working directory. This updates source, not loaded bytecode, and the runtime writes `leanfran: regenerated the Lean block <name>; the generated code takes effect when the program is built again` to the standard error. Recompile and restart to run the new implementation. A compiler version change alone makes the manifest stale without invalidating a dependency's runtime hash.

## Types

| Lean | Java |
| --- | --- |
| `Nat`, `Int` | `@Nat BigInteger`, `BigInteger` |
| `Int8`, `Int16`, `Int32`, `Int64`, `ISize` | `byte`, `short`, `int`, `long`, `@ISize long` |
| `UInt8`, `UInt16`, `UInt32` | `@UInt8 int`, `@UInt16 int`, `@UInt32 long` |
| `UInt64`, `USize` | `@UInt64 BigInteger`, `@USize BigInteger` |
| `Fin n` | `@Fin("n") int` for `n ≤ 2³¹`, `long` for `2³¹ < n ≤ 2⁶³`, and `BigInteger` above that |
| `Char`, `String` | `@LeanChar int` (Unicode scalar), `String` |
| `Bool`, `Float`, `Float32` | `boolean`, `double`, `float` |
| `Unit`, `PUnit` | `LeanUnit.INSTANCE` |
| `ByteArray` | Immutable `LeanBytes` |
| `IO α` | Return type of `α`, with `throws java.io.IOException` |
| `BaseIO α`, `EIO Empty α` | Return type of `α`, without a checked exception |
| `Option α` | `Optional<T>`, including nested options |
| `List α`, `Array α` | `List<T>` |
| `α × β`, `Except ε α` | `Pair<A, B>`, `Except<E, A>` |
| Structures, named subtypes | Records |
| All-nullary inductives | Enums |
| Other inductives | Sealed interfaces with record variants |
| Anonymous subtypes | The Java representation of the base type |

Primitive values are boxed in generic types. `ISize` and `USize` are 64-bit. A `Fin` bound must be a numeral; `Fin 0` accepts no values. Public methods and generated record constructors validate ranges and decidable invariants and erase proof fields. A `ValidationException` is an `IllegalArgumentException` whose `path()` identifies the invalid argument or field. Validation rejects `null` recursively, rejects lone UTF-16 surrogates, and measures string length in Unicode scalars. Inputs with a `BigInteger` subclass are normalized, and lists at the boundary are copied into immutable lists. Use `Optional.empty()` for `none` and `Optional.of(value)` for `some`.

Use `LeanBytes.copyOf(byteArray)` to take a snapshot. Its `toByteArray()` returns a fresh copy. Equality and hashing use byte contents, including in records and collections. The string representation is standard Base64.

An IO call runs the action once. Lean errors become `IOException` with the message from `IO.Error.toString`. Argument validation runs before the action. `IO Unit` returns `LeanUnit.INSTANCE`. The runtime supports environment lookup, monotonic milliseconds, references, stdout and stderr, and file reads and writes including UTF-8 text. Use pure specs for model testing and replacement.

### JSON

Call `value.toJson()` and `Type.fromJson(json)` on generated records, enums and sealed interfaces. For a variant, decode through its sealed interface. For example, a record with a `ByteArray` field named `data` and an `Option Unit` field named `flag` can encode as `{"data":"AP8=","flag":{"value":null}}`.

| Lean value | JSON |
| --- | --- |
| Record | Object with the Lean field names, omitting proofs |
| Enum | Generated Java constant name as a string |
| Sum | `{"ctor":"Variant","fields":{...}}` with the generated variant name |
| Integer types, `Fin`, `Char` | Integer literal, with the Unicode scalar number for `Char` |
| `Float`, `Float32` | Number preserving signed zero, or `"NaN"`, `"Infinity"`, `"-Infinity"` |
| `Bool`, `String`, `Unit` | Boolean, Unicode string, `null` respectively |
| `ByteArray` | Canonical standard Base64 string with padding when required |
| `List`, `Array` | Array |
| `none`, `some x` | `{}`, `{"value":x}` |
| Pair | `{"fst":x,"snd":y}` |
| `Except.error e`, `Except.ok x` | `{"error":e}`, `{"value":x}` |

Decoding rejects malformed JSON, trailing input, duplicate, extra or missing fields, invalid Unicode and noncanonical Base64. Integer fields reject decimal points and exponents. Constructors enforce all bounds and run Lean proof deciders. `ValidationException.path()` starts at `$` and includes field names, array indices and failed proof names, for example `$.items[1].positive`. Recursive codecs use the JVM stack.

### JSON Schema

Generated records, enums and sealed interfaces export a schema for their JSON values. A variant record exports its own tagged object. The sealed interface covers every constructor.

```java
String schema = Ticket.jsonSchema();                  // draft-2020-12
String legacy = Ticket.jsonSchema("draft-07");
String openApi = Ticket.jsonSchema("openapi-3.0");
```

`jsonSchema(String target)` also accepts `"draft-2020-12"`. Other targets throw `IllegalArgumentException`. Recursive types use package-qualified references under `$defs` for Draft 2020-12 and `definitions` for Draft 7 and OpenAPI 3.0. The OpenAPI output is a standalone schema with boolean exclusive bounds and a nullable single-value enum for `Unit`. When embedding recursive schemas in an OpenAPI document, move the definitions into `components.schemas` and adjust the references.

Every record field is required, including options. For `Option (Option Nat)`, the three shapes are `{}`, `{"value":{}}` and `{"value":{"value":n}}`. The schema includes integer ranges, canonical Base64, and numeric, string length and item count bounds from supported Lean comparisons. Use a validator that preserves large integers. Always call `fromJson` for token syntax, duplicate keys and Lean predicates such as `count ≠ 4` that the schema cannot enforce.

## Generated code

Lean docstrings (`/-- ... -/`) on public functions and types appear as Javadoc comments.

Each output package holds a public facade with static methods and a separate source file for each public type. Internal classes are package-private. Compile the entire package together, not just the facade. The runtime exposes public types and annotations under `io.github.conao3.leanfran`; `io.github.conao3.leanfran.rt` supports the generated code and is not the application API. The runtime's automatic module name is `io.github.conao3.leanfran`.

Internal arrays and UTF-8 strings can update their exclusive buffers in place. Lean's reference-count rules determine when to copy a shared buffer; Java's garbage collector reclaims objects. Self-tail calls use loops and supported cross-function tail calls use a trampoline. API conversion still validates and copies input and output containers.

## Commands

`leanfran --lang java sync` regenerates sources and updates `leanfran.manifest.json`. `check` also checks theorems and records results in `leanfran.lock`. `status` compares the project and saved state without rebuilding. Pass `--dir <project>` to any of these or `--output json` to `status`. Commit the generated files, manifest and lock together.

For direct generation, run the compiler in the built Lake environment:

```sh
lake build
lake env leanfran --lang java module generate \
  --module-name Shop.Cart --java-package org.example.cart --output-dir gen/org/example/cart
```

`--java-package` sets the package; `--output-dir` is the directory into which the files themselves go. Override the default PascalCase facade name with `--facade CartApi`. Use `--type-module Shop.Money=org.example.money` to bind types from a Lean namespace to another Java package. `module generate --batch` accepts batch jobs. `leanfran --lang java --generator-version` reports the generator version. The low-level `obligations check` and `theorems check` commands inspect Lean declarations, not Java functions.

## Configuration

For embedded blocks, both settings are optional:

```toml
[embed.java]
paths = ["src/main/java"]
classpath = "lib/leanfran-java.jar"

[check]
require = "proved"
```

The scanner reads Java sources under `src` by default, or the project directory if there is no `src`. Use `paths` for other project directories. Generated sources and `.git`, `.leanfran`, `build` and `target` directories are skipped. The compiler looks first at nonempty `LEANFRAN_JAVA_CLASSPATH`, then `classpath` (relative to the project root), then the matching JAR under `~/.m2/repository/io/github/conao3/leanfran-java/`. It never runs Maven.

For existing Lean modules, use a `[[generate]]` table in the project file `leanfran.toml`. `path` is a required Java package prefix. The default package suffix is the module's last component in lower case; `{ name = "Shop.Cart", as = "basket" }` changes it. The compiler writes files under `output-dir` in directories matching the full package. `tag-key` is not a Java option.

Modules in one table share generated public types. To reuse types across tables, set `[generate.bind]` or a module's inline `bind` to map a Lean namespace to the package that defines its public types. For example, `"Shop.Money" = "org.example.money"` names a package, not a Java class. See [Generate from leanfran.toml](generate-guide.md) for globs, binding precedence, and `leanfran config check`.

## Verifying functions

### Marking a function

Put a specification in a Lean block and the implementation in a public top-level type in a named package. Use Lean names, not the Java facade's camel-cased method names. For example, add this block in `src/app/Rules.java`:

```java
package app;
import io.github.conao3.leanfran.LeanBlock;

@LeanBlock("""
    namespace rules
    def next (x : Int32) : Int32 := x + 1
    def positive (x : Int32) : Bool := decide (x > 0)
    def changed (x y : Int32) : Bool := x != y
    end rules
    """)
public final class Rules {}
```

Write `src/app/Calc.java`:

```java
package app;
import io.github.conao3.leanfran.Ensure;
import io.github.conao3.leanfran.Model;

public final class Calc {
    @Model(refines = "rules.next", requires = "rules.positive",
           ensures = {@Ensure(name = "changed", value = "rules.changed")})
    public static int next(int x) { return x + 1; }
}
```

Use `refines`, one or more `ensures`, or both. A precondition takes the method arguments and returns a Lean `Bool`; each postcondition takes the arguments followed by the result and returns a `Bool`. Use distinct lowercase labels (letters, digits and underscores), excluding `refines` and `requires`. Use literal names. The method ID is `app.Calc#next`. Overloaded methods are not model targets.

### Obligations and proof status

Run `leanfran --lang java check` to generate the model in the workspace and see obligation labels. In `lean/Proofs/Next.lean`, import `LeanJavaModels` and prove the generated propositions. For example:

```lean
import LeanJavaModels

open LeanJavaModel.app.Calc

theorem LeanJavaModel.app.Calc.next.proof.refines : next.obligation.refines := by
  intro x _
  rfl

theorem LeanJavaModel.app.Calc.next.proof.changed : next.obligation.changed := by
  intro x _
  simp [next, rules.changed]
```

The model is a pure definition or an exception-returning `Java.M`. Refinement of a fallible method requires successful return of the spec value, not agreement only when the method succeeds. `Java.Ensures` likewise requires success. A precondition restricts both obligations. A block importing `LeanJavaModels` is built after translation and depends on the model hashes. Keep specs in the earlier blocks.

Use `check --require proved` for a proof gate. `sync` alone regenerates code, not proofs. `status` compares the current sources, helpers, blocks and proofs with the saved manifest and lock. `missing`, `sorry` and extra `axioms` are not proofs. Unsupported code or a rejected model yields `unextracted` for the method and its callers, without dropping independent proofs. Malformed source syntax stops scanning.

A proved, unconditional `refines` can replace a Lean definition via `@[csimp]` when all arguments and the result round-trip through the public Java API. The checker rejects coerced or partial signatures and dependencies on candidate replacements. Preconditions, inaccessible or overloaded methods, zero-argument constants, and types requiring invariant deciders do not qualify. The first eligible method by ID wins. The generated bridge decodes arguments, calls the static method, validates its result and re-encodes it. A parameter annotated `@Nat int` or `@Nat long` has a Lean `Nat` domain; the model converts the input to the corresponding signed word and the bridge falls back to the original Lean body above the positive signed maximum. Ordinary `int` and `long` always mean `Int32` and `Int64`. Check the [verified-clamp project](../langs/Java/samples/verified-clamp) for a complete example.

Changing a method does not rewrite existing generated calls. Run `sync` to drop stale replacements and recompile. Run `check` again to enable newly proved replacements. Commit the generated sources, proofs, manifest and lock together.

### Random tests

After `sync`, run this in the project root with only the runtime JAR and any required dependencies on the classpath:

```sh
java -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester
```

The tester compiles current source into a temporary directory under `.leanfran/java`; pass explicit source directories as arguments if they differ from the default. It rejects missing or changed blocks before calling the models. Set `LEANFRAN_AUTO_SYNC=1` to run the compiler and recompile first when necessary. This executes the project's Java methods, unlike source analysis. Use only trusted projects.

`LEANFRAN_RUNS` (default 200) counts accepted inputs per method. `LEANFRAN_SEED` defaults to 1. Inputs include boundary values. The runner fails if it finds no modeled methods or if failed preconditions discard more than 100 times the requested run count. Tests compare the host result with the original, unreplaced Lean body, then evaluate postconditions in declaration order. A failure retains its initial zero-based run number, label and reason while the tester shrinks the input. A host exception appears as `failed: …`; an incompatible argument gives `the spec failed` and a different result gives `mismatch`. The runner continues with the other methods and exits nonzero on any failure.

### Java subset and proof scope

- Model public static methods and their non-overloaded static helpers. Use primitive signed integers, booleans, floats, doubles, `BigInteger`, normalized strings, `List`, `Optional`, `Pair`, `Except`, `LeanUnit`, and generated record, enum, sealed and named subtype values. Use boxed types inside generics. Inputs are non-null, immutable values, not arbitrary mutable implementations or subclasses. Proof fields are erased at the boundary; read named subtypes through their value, but do not construct a proof-bearing value in a model.
- Signed arithmetic wraps. Binary numeric promotion, masked shifts, logical right shift, truncating integer division and remainder are explicit. Division by zero is an exception. Use `BigInteger` constants ZERO, ONE, TWO, TEN and `valueOf`, `add`, `subtract`, `multiply`, `divide`, `remainder`, `negate`, `abs`, `compareTo`, `signum` and `equals`. Floating arithmetic uses Lean's machine floats; floating remainder and narrowing conversions from floats are outside the subset.
- String `length` and `substring` use UTF-16 offsets, unlike Lean's scalar length. A split surrogate pair is outside the public domain and produces `invalidString`. Concatenation uses `concat` or `+`; compare with `equals`, not object identity. Lists support `of`, `size`, `isEmpty`, `get`. Options support `of`, `empty`, `isPresent`, `isEmpty`, `get`, `orElse`. Invalid indices and absent values are exceptional.
- Use initialized locals, local updates, if/else, ternaries, return, explicit throws of simple Java exceptions, arrow switch rules, binding patterns, generated constructors, accessors and generated spec calls. Single-level for/while loops with changing locals and guarded direct recursion use 100,000 units of fuel; exhaustion is an error, not a successful result. Mutual recursion, arbitrary fallthrough, I/O, reflection, synchronization, shared mutation, and unrecognized calls are rejected. Keep helpers free of class initialization effects.
- The proof concerns the translated, normalized value semantics. It does not establish JVM resource availability, stack depth, behavior of mutable aliases or malformed inputs. The translator, JDK compiler, generator, runtime and boundary conversions are trusted. Differential tests check these assumptions; random tests do not replace proofs.

## Limits

Use one literal string or text block on a public top-level type in a named package. Choose ASCII package and type names whose lowercased class name forms a valid, distinct package segment. Java constant references and nested owners are not supported. Blocks are Lean modules; avoid conflicting declarations across modules.

The generator skips function types, unsupported `EIO` error types and undecidable proof obligations in public types. The generator reports skipped definitions and their reasons. Some operations are supported internally without a public type mapping. A reachable unknown extern is a generation error. The compiler refuses to overwrite files without its generated-code header.

Non-tail recursion uses the JVM stack. For a bounded computation needing a larger stack, call `Leanfran.withStack(bytes, () -> Cart.subtotal(price, quantity))`; the stack size is a JVM hint. Java methods have a limit of 255 parameter slots (254 for record constructors); `long` and `double` take two slots. Large IR bodies use helper methods, but extreme inputs can still exceed JVM class or method limits.
