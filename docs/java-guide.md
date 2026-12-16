# Java

leanfran compiles Lean 4 modules to Java 21. The generated code uses one runtime JAR with no dependencies outside `java.base`.

## Install

Use a checkout that includes the Java backend and the Lean toolchain selected by its `lean-toolchain`. From the repository root, run `make build BACKENDS=Java` to build `.lake/build/bin/leanfran` and `langs/Java/test-out/leanfran-java.jar`. For individual commands, `nix develop .#java` provides Lean and JDK 21.

Add the runtime JAR to your project's classpath, or install `io.github.conao3:leanfran-java` in your local Maven repository with `mvn -f langs/Java/pom.xml install`. The project version in the POM matches the compiler release. The artifact is not published to Maven Central.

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

Embedding a Lean block in Java source is not supported. Put Lean definitions in Lake modules instead. Java has no `[embed.java]` table, `sync`, `check` or `status` command, or `.leanfran/java/workspace`.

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
| `Option α` | `Optional<T>`, including nested options |
| `List α`, `Array α` | `List<T>` |
| `α × β`, `Except ε α` | `Pair<A, B>`, `Except<E, A>` |
| Structures, named subtypes | Records |
| All-nullary inductives | Enums |
| Other inductives | Sealed interfaces with record variants |
| Anonymous subtypes | The Java representation of the base type |

Primitive values are boxed in generic types. `ISize` and `USize` are 64-bit. A `Fin` bound must be a numeral; `Fin 0` accepts no values. Public methods and generated record constructors validate ranges and decidable invariants and erase proof fields. A `ValidationException` is an `IllegalArgumentException` whose `path()` identifies the invalid argument or field. Validation rejects `null` recursively, rejects lone UTF-16 surrogates, and measures string length in Unicode scalars. Inputs with a `BigInteger` subclass are normalized, and lists at the boundary are copied into immutable lists. Use `Optional.empty()` for `none` and `Optional.of(value)` for `some`.

## Generated code

Each output package holds a public facade with static methods and a separate source file for each public type. Internal classes are package-private. Compile the entire package together, not just the facade. The runtime exposes public types and annotations under `io.github.conao3.leanfran`; `io.github.conao3.leanfran.rt` supports the generated code and is not the application API. The runtime's automatic module name is `io.github.conao3.leanfran`.

Internal arrays and UTF-8 strings can update their exclusive buffers in place. Lean's reference-count rules determine when to copy a shared buffer; Java's garbage collector reclaims objects. Self-tail calls use loops and supported cross-function tail calls use a trampoline. API conversion still validates and copies input and output containers.

## Commands

For direct generation, run the compiler in the built Lake environment:

```sh
lake build
lake env leanfran --lang java module generate \
  --module-name Shop.Cart --java-package org.example.cart --output-dir gen/org/example/cart
```

`--java-package` sets the package; `--output-dir` is the directory into which the files themselves go. Override the default PascalCase facade name with `--facade CartApi`. Use `--type-module Shop.Money=org.example.money` to bind types from a Lean namespace to another Java package. `module generate --batch` accepts batch jobs. `leanfran --lang java --generator-version` reports the generator version. The low-level `obligations check` and `theorems check` commands inspect Lean declarations, not Java functions.

## Configuration

Use a `[[generate]]` table in the project file `leanfran.toml`. `path` is a required Java package prefix. The default package suffix is the module's last component in lower case; `{ name = "Shop.Cart", as = "basket" }` changes it. The compiler writes files under `output-dir` in directories matching the full package. `tag-key` is not a Java option.

Modules in one table share generated public types. To reuse types across tables, set `[generate.bind]` or a module's inline `bind` to map a Lean namespace to the package that defines its public types. For example, `"Shop.Money" = "org.example.money"` names a package, not a Java class. See [Generate from leanfran.toml](generate-guide.md) for globs, binding precedence, and `leanfran config check`.

## Verifying functions

Java-to-Lean verification and embedded proof gates are not supported.

### Marking a function

There is no Java directive that marks a method for translation to a Lean model.

### Obligations and proof status

A Java method cannot create an obligation, replace a Lean definition, or be recorded in a proof lock. Generation can use replacements defined in Lean, and Java boundaries can check decidable Lean invariants; neither verifies a user-written Java method.

### Random tests

There are no generated tests comparing user-written Java methods to Lean specifications.

## Limits

Public function types, `IO`, `ByteArray` and undecidable proof obligations in public types are not exported. The generator reports skipped definitions and their reasons. Some operations are supported internally without a public type mapping. A reachable unknown extern is a generation error. The backend does not emit JSON codecs or JSON Schema. The compiler refuses to overwrite files without its generated-code header.

Non-tail recursion uses the JVM stack. For a bounded computation needing a larger stack, call `Leanfran.withStack(bytes, () -> Cart.subtotal(price, quantity))`; the stack size is a JVM hint. Java methods have a limit of 255 parameter slots (254 for record constructors); `long` and `double` take two slots. Large IR bodies use helper methods, but extreme inputs can still exceed JVM class or method limits.
