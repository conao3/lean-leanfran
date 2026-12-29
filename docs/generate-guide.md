# Generate from `leanfran.toml`

`leanfran generate` compiles the modules of your Lake packages to every language you list in `leanfran.toml`. One command replaces a `leanfran --lang <language> module generate` command per module: it builds the packages, binds the types that the generated modules share, and writes the files.

```sh
leanfran generate [--check | --prune] [--only <lang> ...] [--jobs <N>] [--dir <dir>] [--output json|text]
```

`--dir` is the directory of `leanfran.toml` (default: the working directory). The paths in the file are relative to it. `lake` comes from `$LAKE`, then `PATH`.

- `--check` builds in a temporary copy of the project without touching `.lake` or output directories, prints `missing:`, `changed:`, and `orphan:` lines on standard error, and exits with `1` when any output differs.
- `--prune` removes orphan generated files from the configured `output-dir` directories after a successful run (`--check` and `--prune` cannot be combined).
- `--only <lang>` runs only the batches of the listed languages after checking all `[[generate]]` tables for conflicts.
- `--jobs <N>` sets the maximum number of concurrent language batches (default: `$JOBS` or `4`).

`leanfran generate` stages outputs before placement, keeps existing files untouched when their bytes do not change, and refuses to overwrite handwritten files (exit code `254`).

## The file

Each `[[generate]]` table compiles modules of one Lake package to one language and one directory. After building the packages and expanding globs, leanfran checks all tables for duplicate output paths before generating any files. Each Rust table needs its own directory for `mod.rs`.

```toml
[[generate]]
lang = "rust"
lake-dir = "lean"
output-dir = "src/gen"
path = "crate::generated"
modules = ["Shop.Cart", "Shop.Order"]

[generate.bind]
"Shop.Money" = "::money::generated::shop_money"

[[generate]]
lang = "python"
lake-dir = "lean"
output-dir = "python/shop/gen"
path = "shop.gen"
modules = [
  { name = "Shop.Cart", as = "cart" },
  { name = "Shop.Order", as = "order", bind = { "Shop.Money" = "money.gen.shop_money" } },
]
```

| Key | Required | Meaning |
|---|---|---|
| `lang` | yes | `rust`, `python`, `go`, `typescript`, `php`, `clojure`, `c`, `java`, `ruby`, `swift`, `csharp`, `elixir`, `kotlin`, `dart`, `zig`, `cpp`, `elisp`, `sql`, `verilog`, or `dynamodb` |
| `lake-dir` | yes | The Lake package that holds the modules |
| `output-dir` | yes | The directory of the generated code |
| `path` | Rust, Python, Go, PHP, Clojure, Java, Ruby, Swift, C#, Elixir, Kotlin, and C++ | The Rust module path, Python package, Go import path, PHP namespace, Clojure namespace prefix, Java package prefix, Ruby module prefix, Swift target module name, Elixir module prefix, C# namespace, Kotlin package, or C++ namespace. TypeScript, C, Dart, Zig, Emacs Lisp, SQL, Verilog, and DynamoDB tables reject it |
| `modules` | yes | The modules to compile: a module name, a glob, or a table |
| `bind` | no | Types defined outside the table: a Lean namespace and the path of its types in the language. C, Emacs Lisp, SQL, Verilog, and DynamoDB tables reject it |
| `target` | no | Clojure only. `"clj"` (default) or `"cljc"` for shared Clojure and ClojureScript output |
| `roots` | no | An array of fully qualified Lean definitions. A module's array replaces the table's array |
| `skipped` | no | `"report"` (default) or `"error"` to fail with exit code 254 when any definition or type is skipped |
| `dialect` | SQL | `"postgresql"` or `"sqlite"` |
| `mode` | no | SQL only. PostgreSQL supports `"function"` (default), `"expr"`, and `"check"`. SQLite supports `"expr"` (default) and `"check"` |
| `sequential` | no | Verilog only. An array of step functions of type `σ → ι → σ × ο` |
| `init` | with `sequential` | Verilog only. One initial state definition per step function, in the same order |
| `allow-comb-div` | no | Verilog only. Set to `true` to allow variable divisors wider than 16 bits. Defaults to `false` |
| `attrs` | DynamoDB | An array of the Lean parameters that are attributes of the stored item. A module's array replaces the table's array, and one of them is required |

An entry of `modules` is one of:

- a module name, `"Shop.Cart"`;
- a glob in Lake's notation: `"Shop.*"` is `Shop` and every module below it, `"Shop.+"` is every module below it. A glob matches the modules that `lake build` built in the package;
- a table `{ name = "Shop.Cart", as = "cart", bind = { ... }, roots = [...] }`. `as` names the generated code within `output-dir`. Use a relative name with no empty, `.`, or `..` components. `bind` and `roots` apply to this module only.

## Names and files

| Language | Default name of a module | Files | Path of the module's types |
|---|---|---|---|
| Rust | The module name in snake case, `Shop.Cart` → `shop_cart` | `<output-dir>/<name>.rs` and `<output-dir>/mod.rs`, which declares every module of the table | `<path>::<name>` |
| Python | The same as Rust | `<output-dir>/<name>.py` | `<path>.<name>` |
| Go | The last component in lower case, `Shop.Cart` → `cart` | The package `<name>` in `<output-dir>/<name>/` | `<path>/<name>` |
| TypeScript | Module components separated by slashes, `Shop.Cart` → `Shop/Cart` | `<output-dir>/<name>.ts` | A relative import between the generated files, including the `.ts` extension |
| PHP | The last component, `Shop.Cart` → `Cart` | PSR-4 classes in `<output-dir>/<name>/` | `<path>\<name>` |
| Clojure | Module components in kebab case, separated by dots, `Shop.LineItem` → `shop.line-item` | The namespace `<path>.<name>` in `<output-dir>`, `shop.gen.shop.line-item` → `<output-dir>/shop/gen/shop/line_item.clj` (or `.cljc` with `target = "cljc"`) | `<path>.<name>` |
| C | The last component in snake case, `Shop.LineItem` → `line_item`, used as the C prefix | `<name>.h`, `<name>.c`, and the other files of `leanfran --lang c module generate` in `<output-dir>/<name>/` | None: each module defines its own types |
| Java | The last component in lower case, `Shop.Cart` → `cart` | Java sources in `<output-dir>/<full package as directories>/`, with a facade and one file per public type | `<path>.<name>` |
| Ruby | The last component in snake case, `Shop.LineItem` → `line_item` | `<output-dir>/<name>.rb` | `<path>::LineItem` |
| Swift | The last component in PascalCase, `Shop.LineItem` → `LineItem` | `<output-dir>/<name>.swift` | `<path>.LineItem` |
| C# | The last component in PascalCase, `Shop.LineItem` → `LineItem` | `<output-dir>/<name>.g.cs` | `<path>.LineItem` |
| Elixir | The last component in snake case, `Shop.LineItem` → `line_item` | `<output-dir>/<name>.ex` | `<path>.LineItem` |
| Kotlin | The last component in PascalCase, `Shop.LineItem` → `LineItem` | `<output-dir>/<name>.kt` | `<path>.LineItem` |
| Dart | The last component in snake case, `Shop.LineItem` → `line_item` | `<output-dir>/<name>.dart` | A relative import between the generated files, including the `.dart` extension |
| Zig | The last component in snake case, `Shop.LineItem` → `line_item` | `<output-dir>/<name>.zig` | A relative import between the generated files, `<name>.zig` |
| C++ | The last component in snake case, `Shop.LineItem` → `line_item` | `<output-dir>/<name>.hpp` and `<output-dir>/<name>.cpp` | `<header>#<namespace>` (for example `../common/money.hpp#common::money`) |
| Emacs Lisp | Kebab case, `Shop.LineItem` → `shop-line-item` | `<output-dir>/<name>.el` | None |
| SQL | Snake case, `Shop.LineItem` → `shop_line_item` | `<output-dir>/<name>.sql` | None |
| Verilog | Snake case, `Chip.LineItem` → `chip_line_item` | `<output-dir>/<name>.v` | None |
| DynamoDB | Snake case, `Shop.LineItem` → `shop_line_item` | `<output-dir>/<name>.json` | None |

For PHP, map the `path` namespace to `output-dir` in Composer's PSR-4 configuration. Use a TOML literal string such as `path = 'App\Lean'` for the namespace. The module name in the table, after applying `as`, determines the subdirectory, namespace suffix, and facade name. Supply an `as` value with a valid PHP identifier when the default name cannot be used.

For Clojure, `output-dir` is a source directory on the classpath, and each module becomes the same file as `leanfran --lang clojure module generate --module-name <module> --clojure-namespace <path>.<name>` writes. Set `target = "cljc"` to emit `<name>.cljc` for shared JVM Clojure and ClojureScript namespaces (`--target cljc`). `as` replaces the name after `path` with dot-separated segments that start with a letter and contain letters, digits, `-`, and `_`. A table or module can bind external Lean namespaces with `bind = { "Shop.Money" = "common.money" }` so the generated namespace requires `common.money` for those types instead of registering duplicate descriptors.

For C, each module becomes the same files as `leanfran --lang c module generate --module-name <module> --prefix <name> --output-dir <output-dir>/<name>` writes. Build its library in the Lake package with `leanfran --lang c build --output-dir <output-dir>/<name>`, as described in the [C guide](c-guide.md#module-generate-and-build). The table rejects `path`, because the name of a module is the prefix of its C names. `as` replaces the prefix with an ASCII identifier that starts with a letter, contains letters, digits, and `_`, and is neither `lf` nor `leanfran`. The names of a table differ in more than letter case.

A C module does not share types with the other modules of its table. Its header defines a C type with the module's prefix for each Lean type its functions use, so `Shapes.Point` is `area_shapes_point` in the `area` module and `report_shapes_point` in the `report` module. To pass a value from one module to another, encode it with the first module's `<type>_to_json` and decode it with the second module's `<type>_from_json`. A program can link the libraries of several modules of a package, as long as their prefixes differ and it links each Lean module once: two prefixes of the same Lean module define the same Lean initializer. Initialization of several libraries in one program follows [Call the generated API](c-guide.md#call-the-generated-api).

For Java, with `path = "org.example"` and `output-dir = "gen"`, `Shop.Cart` generates package `org.example.cart` under `gen/org/example/cart/`. The facade defaults to `Cart`. An `as` value overrides the last package segment, and must be a single valid non-reserved Java package identifier. `tag-key` is not supported. Use the full Java package as the value of a `bind` entry. See the [Java guide](java-guide.md#configuration).

For Ruby, use ASCII constant paths separated by `::` for `path` and `bind` values. A single snake_case `as` changes both the filename and the final constant. This example writes `lib/generated/cart_item.rb` and defines `Shop::Generated::CartItem`.

```toml
[[generate]]
lang = "ruby"
lake-dir = "lean"
output-dir = "lib/generated"
path = "Shop::Generated"
modules = [{ name = "Shop.LineItem", as = "cart_item" }]
```

Generated files use `require_relative` for dependencies in the same table. Load external bindings before using the module. See [Ruby configuration](ruby-guide.md#configuration).

For Swift, `path` names the Swift module. Set `as` to change both the filename and the public enum. This example writes `Sources/Shop/Generated/CartItem.swift`. A `bind` value names a Swift module and namespace. When the module uses a type from `Shop.Money`, the generated code imports `Common` and omits imports of its own module. See [Swift configuration](swift-guide.md#configuration).

```toml
[[generate]]
lang = "swift"
lake-dir = "lean"
output-dir = "Sources/Shop/Generated"
path = "Shop"
modules = [{ name = "Shop.LineItem", as = "CartItem" }]

[generate.bind]
"Shop.Money" = "Common.Money"
```

For C#, `path` is a namespace, and each module becomes a static class in it. Set `as` to change both the filename and the class. A `bind` value is the full name of a class, such as `Common.Money`. The first component of `path` and of a `bind` value cannot be `Leanfran` or `System`.

A C# class contains the types of the module, its functions in PascalCase, and the functions of the Lean IR as `f0`, `f1`, and so on. A function whose name is taken by a type or by the class gets the suffix `Fn`. Structures and constructors of inductive types are sealed records with read-only properties, whose constructors check the invariants. A `with` expression cannot set a property, so create a changed value with the constructor. `ToJson`, `FromJson`, and `JsonSchema(target)` convert each type, and a value that Lean would reject throws `ValidationException` with its `Path`. A JSON text can nest 128 levels, and a number in it can have 4096 characters. This example writes `Generated/CartItem.g.cs` with the class `Shop.CartItem`. See [C# configuration](csharp-guide.md#configuration).

```toml
[[generate]]
lang = "csharp"
lake-dir = "lean"
output-dir = "Generated"
path = "Shop"
modules = [{ name = "Shop.LineItem", as = "CartItem" }]

[generate.bind]
"Shop.Money" = "Common.Money"
```

For Elixir, `path` and the values of `bind` are module names, such as `Shop.Generated`. A single snake_case `as` changes both the filename and the last component of the module. This example writes `lib/generated/cart_item.ex` and defines `Shop.Generated.CartItem`:

```toml
[[generate]]
lang = "elixir"
lake-dir = "lean"
output-dir = "lib/generated"
path = "Shop.Generated"
modules = [{ name = "Shop.LineItem", as = "cart_item" }]

[generate.bind]
"Shop.Money" = "Common.Money"
```

An Elixir module contains the functions in snake case, and each public type is a module below it. A structure and a constructor with values are structs, and a constructor without values is an atom. The functions of the Lean IR are in the module `Internal`. A name that Elixir reserves gets the suffix `_`. Compile the files of a table together, in any order.

For Kotlin, `path` is a package, and each module becomes one file with one `object`. The files go directly into `output-dir`, without a directory for each part of the package. Set `as` to change both the filename and the object. A `bind` value is the full name of an object, such as `common.Money`. This example writes `generated/CartItem.kt` and defines `shop.generated.CartItem`:

```toml
[[generate]]
lang = "kotlin"
lake-dir = "lean"
output-dir = "generated"
path = "shop.generated"
modules = [{ name = "Shop.LineItem", as = "CartItem" }]

[generate.bind]
"Shop.Money" = "common.Money"
```

Add `output-dir` to the source directories of the build. See [Kotlin configuration](kotlin-guide.md#configuration).

For Dart, omit `path` (specifying `path` is an error with exit code 254). Each module becomes one library file `<output-dir>/<name>.dart` with an `abstract final class` named in PascalCase. A single snake_case `as` changes both the filename and the class name. Libraries in the same table import each other by relative URI, and a `bind` value is a `package:` URI or a relative `.dart` URI. This example writes `lib/src/generated/cart_item.dart` with the class `CartItem`:

```toml
[[generate]]
lang = "dart"
lake-dir = "lean"
output-dir = "lib/src/generated"
modules = [{ name = "Shop.LineItem", as = "cart_item" }]

[generate.bind]
"Shop.Money" = "package:common/money.dart"
```

See [Dart configuration](dart-guide.md#configuration).

For Zig, each module becomes one file directly in `output-dir`, and the table rejects `path`, because Zig imports files by their relative path. `as` is the filename without `.zig`. A `bind` value is the operand of `@import` in the generated file, such as a relative path with `/`. This example writes `src/generated/cart_item.zig`:

```toml
[[generate]]
lang = "zig"
lake-dir = "lean"
output-dir = "src/generated"
modules = [{ name = "Shop.LineItem", as = "cart_item" }]

[generate.bind]
"Shop.Money" = "../common/money.zig"
```

A file in `src/` uses it with `@import("generated/cart_item.zig")`, and generated files import each other as `@import("<name>.zig")`. The generated code imports the module `leanfran`, so give it to the program in `build.zig`. See [Zig configuration](zig-guide.md#configuration).

For C++, `path` is a C++ namespace, and each module becomes `<name>.hpp` and `<name>.cpp` directly in `output-dir` under `<path>::<name>`. The first component of `path` cannot be `std` or `leanfran`, and cannot start with `_`, which C++ reserves in the global namespace. Set `as` to a valid C++ identifier to change both the filename stem and the inner namespace. A `bind` value has the form `<header>#<namespace>`, such as `../common/money.hpp#common::money`. This example writes `generated/cart_item.hpp` and `generated/cart_item.cpp` defining `shop::generated::cart_item`:

```toml
[[generate]]
lang = "cpp"
lake-dir = "lean"
output-dir = "generated"
path = "shop::generated"
modules = [{ name = "Shop.LineItem", as = "cart_item" }]

[generate.bind]
"Shop.Money" = "../common/money.hpp#common::money"
```

Link the generated `.cpp` files against `leanfran::cpp` (`libleanfran_cpp.a`). See [C++ configuration](cpp-guide.md#configuration).

Emacs Lisp, SQL, Verilog, and DynamoDB reject `path`, `bind` (including module bindings), and `tag-key`. Set `as` to change the filename stem: SQL, Verilog, and DynamoDB accept ASCII letters, digits, underscores, and hyphens, while Emacs Lisp also accepts `+` and requires a letter first.

Each module needs a distinct destination. Emacs Lisp uses the Lean module name for the function prefix and the feature provided by the file.

For `postgresql`, SQL generates PostgreSQL functions (`mode = "function"`, the default), standalone expressions (`mode = "expr"`), or `CHECK` constraints (`mode = "check"`). For `sqlite`, select one definition per module for an expression (`mode = "expr"`, the default) or a Boolean definition for a `CHECK` constraint (`mode = "check"`). Without explicit roots, SQL uses the module's public definitions.

Verilog generates combinational modules for `roots` and clocked modules for `sequential`. When both arrays are empty, it uses all public definitions as combinational roots.

DynamoDB generates one JSON file per module with the conditions of `roots`, or of all public definitions with a `Bool` result. `attrs` names the parameters that are attributes of the stored item, and the others are parameters of the request. Each name in `attrs` must be a parameter of one of these definitions, so set `attrs` on a module whose names differ from those of the table.

```toml
[[generate]]
lang = "elisp"
lake-dir = "."
output-dir = "lisp"
modules = ["Shop.LineItem"]

[[generate]]
lang = "sql"
lake-dir = "."
output-dir = "postgres"
dialect = "postgresql"
roots = ["Shop.Cart.total"]
modules = ["Shop.Cart"]

[[generate]]
lang = "sql"
lake-dir = "."
output-dir = "sqlite"
dialect = "sqlite"
mode = "check"
modules = [{ name = "Shop.Cart", roots = ["Shop.Cart.valid"] }]

[[generate]]
lang = "verilog"
lake-dir = "."
output-dir = "rtl"
modules = ["Chip.Counter"]
roots = ["Chip.Counter.increment"]
sequential = ["Chip.Counter.step"]
init = ["Chip.Counter.zero"]
allow-comb-div = false

[[generate]]
lang = "dynamodb"
lake-dir = "."
output-dir = "conditions"
attrs = ["ops_count", "pk", "version"]
modules = ["Quota", { name = "Shop.Stock", as = "stock", attrs = ["reserved"], roots = ["Shop.Stock.canReserve"] }]
```

`leanfran.toml` also holds the [settings of `sync`, `check` and `status`](#settings-of-sync-check-and-status). `leanfran generate` runs only the `[[generate]]` tables. Keep the `output-dir` of each `[[generate]]` table out of the `sources` patterns of `[embed.c]` and `[embed.cpp]`, because `sync` scans every file that they match.

## Validate the project file

Run `leanfran doctor [--dir <dir>] [--output json|text]` to inspect the toolchain and project configuration: the versions of `leanfran`, `lean`, and `lake` (`$LAKE`, including the Lean version bundled with `lake`), `lean-toolchain`, the nearest `leanfran.toml` with its `[embed.<language>]` and `[[generate]]` tables, and pinned `leanfran` runtime versions in project lockfiles (`Cargo.lock`, `deps.edn`, `uv.lock`, `package-lock.json`, and `go.mod`). It exits with 255 when `lean` or `lake` cannot run, when a toolchain or runtime version does not match `leanfran`, or when `leanfran.toml` is invalid, and it builds and writes nothing.

Run `leanfran config check [--dir <dir>] [--output json|text]` to check the shared settings, `[embed.<language>]` tables, and `[[generate]]` entries without running Lake, loading any host-language packages, or writing generated files. Like `status`, it searches from `--dir` (default: the working directory) upwards for the nearest `leanfran.toml`. A configuration with no embed or generate entries is valid.

On success, JSON output includes the configured languages in file order, with one `generate` item per table: `{"embed":["python","typescript"],"generate":["go"]}`. A missing file exits with 252; an invalid file exits with 254 and prints a file, line, and column diagnostic on standard error. The normal `sync`, `check`, and `generate` commands still check that source paths and modules exist, that globs match, and that code can be generated.

## Settings of sync, check and status

The project file `leanfran.toml` has the settings of every language in the project.

```toml
[check]
require = "proved"

[[require]]
name = "mathlib"
scope = "leanprover-community"

[lake]
packages-dir = "../lake-packages"

[embed.python]
paths = ["src/myapp"]

[embed.typescript]
paths = ["src"]
tag-key = "ctor"
option = "null"

[embed.clojure]
paths = ["src"]
target = "clj"
tag-key = "kind"

[embed.php]
paths = ["src"]

[embed.go]
paths = ["."]

[embed.java]
paths = ["src/main/java"]
classpath = "lib/leanfran-java.jar"

[embed.ruby]
paths = ["lib"]

[embed.swift]
paths = ["Sources"]

[embed.csharp]
paths = ["."]
cli = "tools/Leanfran.Cli.dll"

[embed.elixir]
paths = ["lib"]
ebin = "_build/dev/lib/leanfran/ebin"

[embed.kotlin]
paths = ["src/main/kotlin"]
classpath = "lib/leanfran-kotlin.jar:lib/leanfran-java.jar"
compiler = "tools/kotlinc"
libraries = ["lib/money.jar"]
language-version = "2.5"

[embed.dart]
paths = ["lib"]
cli = "tools/leanfran.dart"

[embed.zig]
paths = ["src"]
cli = "tools/leanfran-zig"

[embed.c]
sources = ["src/*.c"]
lean-files = []
cflags = []
output-dir = "leanfran"

[embed.cpp]
sources = ["src/**/*.cpp", "src/**/*.hpp"]
output-dir = "leanfran-cpp"
namespace = "lean"
compile-commands = "compile_commands.json"
cxxflags = []
clang = "clang++"

[embed.rust]
```

| Key | Default | Meaning |
|---|---|---|
| `[check] require` | none | `"proved"` makes `check` and `status` work as with `--require proved` |
| `[[require]]` | none | A Lake dependency with the keys of Lake's `[[require]]`, for each language's workspace. `name` is required, and a relative `path` starts at the project root |
| `[lake] packages-dir` | none | The directory of the [Lake packages](#lake-packages) of the workspaces |
| `paths` of [`[embed.python]`](python-guide.md#configuration) | The package `src/<name>` or `<name>` of the project name in `pyproject.toml` | The packages |
| `paths` of [`[embed.typescript]`](typescript-guide.md#configuration) | `["src"]` | The directories to scan |
| `paths` of [`[embed.php]`](php-guide.md#configuration) | The `autoload.psr-4` directories of `composer.json` | The directories to scan |
| `paths` of [`[embed.go]`](go-guide.md#configuration) | `["."]` | The directories to scan |
| `paths` of [`[embed.ruby]`](ruby-guide.md#configuration) | `["."]` | Project directories to scan recursively for Ruby Lean blocks and models |
| `paths` of [`[embed.swift]`](swift-guide.md#configuration) | `["."]` | Directories to scan recursively for Swift Lean blocks and models |
| `paths` of [`[embed.csharp]`](csharp-guide.md#configuration) | `["."]` | Directories to scan recursively for `Lean.Block` calls, without `bin`, `obj` and `_Lean` |
| `cli` of `[embed.csharp]` | The CLI of the restored NuGet package | `Leanfran.Cli.dll`, relative to the project root unless absolute; `LEANFRAN_CSHARP_CLI` takes precedence |
| `paths` of [`[embed.elixir]`](elixir-guide.md#configuration) | `["lib"]` | Directories to scan recursively for `lean` and `model` calls in `.ex` files |
| `ebin` of `[embed.elixir]` | The compiled package in the Mix build directory | The directory of the compiled `leanfran` package, relative to the project root unless absolute; `LEANFRAN_ELIXIR_EBIN` takes precedence |
| `paths` of [`[embed.kotlin]`](kotlin-guide.md#configuration) | `["src/main/kotlin"]` | Directories to scan recursively for `.kt` files with `@LeanBlock`, `@Model` and `@Ensure` |
| `classpath` of `[embed.kotlin]` | Matching JARs in the local Maven repository | The `leanfran-kotlin` and `leanfran-java` JARs, relative to the project root unless absolute; `LEANFRAN_KOTLIN_CLASSPATH` takes precedence |
| `compiler` of `[embed.kotlin]` | The compiler of `KOTLIN_HOME`, `PATH` or the local Maven repository | The Kotlin compiler that `check` uses to translate functions; `LEANFRAN_KOTLIN_COMPILER` takes precedence |
| `libraries`, `language-version` of `[embed.kotlin]` | `[]`, `"2.5"` | JARs that the sources of marked functions need, and the Kotlin language version of the project |
| `paths` of [`[embed.dart]`](dart-guide.md#configuration) | `["lib"]` | Directories to scan recursively for `.dart` files with `LeanBlock`, `@LeanModel` and `@LeanEnsure` |
| `cli` of `[embed.dart]` | `bin/leanfran.dart` of `leanfran` in `.dart_tool/package_config.json` | The CLI script `bin/leanfran.dart`, relative to the project root unless absolute; `LEANFRAN_DART_CLI` takes precedence |
| `paths` of [`[embed.zig]`](zig-guide.md#configuration) | `["src"]` | Directories to scan recursively for `.zig` files with `leanfran.lean` calls and `leanfran:model` directives |
| `cli` of `[embed.zig]` | `.leanfran/zig/bin/leanfran-zig`, built from the package when needed | The program `leanfran-zig`, relative to the project root unless absolute; `LEANFRAN_ZIG_CLI` takes precedence |
| `paths` of [`[embed.java]`](java-guide.md#configuration) | `["src"]` if present, otherwise `["."]` | Directories containing Java sources with `@LeanBlock`, `@Model` and `@Ensure` |
| `classpath` of `[embed.java]` | Matching local Maven JAR | Java host classpath, relative to the project root unless absolute; `LEANFRAN_JAVA_CLASSPATH` takes precedence |
| `paths` of [`[embed.clojure]`](clojure-guide.md#configuration) | `["src"]` | The directories to scan |
| `target` of `[embed.clojure]` | `"clj"` | `"clj"` for `_lean/<block>.clj` or `"cljc"` for shared Clojure and ClojureScript forms in `_lean/<block>.cljc` |
| `tag-key` of `[embed.clojure]` | `"tag"` | The discriminant keyword name for generated Clojure sum-type maps |
| `tag-key`, `option` of `[embed.typescript]` | `"ctor"`, `"null"` | The form of the generated TypeScript |
| `sources` of [`[embed.c]`](c-guide.md#configuration) | `["**/*.c", "**/*.h"]` | The patterns of the C files to scan. The output directory and `.git`, `.lake` and `.leanfran` are left out |
| `lean-files`, `cflags`, `output-dir` of `[embed.c]` | `[]`, `[]`, `"leanfran"` | Lean files added as blocks, compiler flags, and the output directory |
| `sources` of [`[embed.cpp]`](cpp-guide.md#configuration) | `["**/*.cpp", "**/*.cc", "**/*.cxx", "**/*.hpp", "**/*.hh", "**/*.hxx"]` | The patterns of the C++ files to scan. The output directory and `.git`, `.lake` and `.leanfran` are left out |
| `output-dir`, `namespace` of `[embed.cpp]` | `"leanfran-cpp"`, `"lean"` | The output directory and the outer C++ namespace for embedded blocks |
| `compile-commands`, `cxxflags`, `clang` of `[embed.cpp]` | `"compile_commands.json"`, `[]`, `"clang++"` | Compilation database, fallback compiler flags, and Clang executable for `LEANFRAN_MODEL` |
| `paths` of [`[embed.rust]`](rust-guide.md#configuration) | `["."]` | The directories of the crates |
| `export-lean-dir` of `[embed.<language>]` | none | Directory inside the project where `sync` exports the generated Lean source (`<export-lean-dir>/<block-path>`) of each block and tracks its hash in `leanfran.manifest.json` |

For Java, `sync` compiles the annotated Lean modules with the matching JDK host JAR and emits Java sources under the block's package directory. `check` translates pure static `@Model` and `@Ensure` methods with the JDK compiler API, verifies their obligations and the blocks' Lean theorems, and records `@[csimp]` replacements for proved unconditional refinements.

For Swift, `sync` builds `leanfran-swift` from the package containing the first scan path unless `LEANFRAN_SWIFT_CLI` points to a matching executable. Generated files go in `_Lean/` beside the Swift source.

For C#, `sync` runs `Leanfran.Cli` of the NuGet package that `obj/project.assets.json` records, in the directory of a scan path or the nearest one above it. It does not run a restore. Generated files go in `_Lean/` beside the C# source.

For Elixir, `sync` starts `elixir` with the compiled package. It does not start `mix`, so run `mix deps.compile leanfran` first. Without `ebin`, it looks in `MIX_BUILD_PATH`, `MIX_BUILD_ROOT` and the `_build` directories of the project and its parents. Generated files go in `_lean/` beside the Elixir source.

For Kotlin, `sync` runs the host commands of the two JARs with `java`, and does not start Gradle, Maven or a Kotlin compiler. `check` starts a Kotlin compiler when the project has marked functions. Generated files go in `_lean/` beside the Kotlin source.

For Dart, `sync` and `check` run `bin/leanfran.dart` directly with `dart` on `PATH` and never start `pub` or run user code. Generated files go in `_lean/` beside the Dart source.

For Zig, `sync` runs `leanfran-zig`, which reads the sources without running them. Without `LEANFRAN_ZIG_CLI` and `cli`, it uses `.leanfran/zig/bin/leanfran-zig` of the project, and builds that file with `zig build leanfran-cli` when it is missing or has another version. Generated files go in `_lean/` beside the Zig source.

Every key is optional. C needs the file. An unknown key, a value of another type and a missing `name` of `[[require]]` are errors with exit code 254, such as `leanfran.toml:3:1: error: unknown key 'x'`.

### Lake packages

`sync` runs `lake update` in the workspace when the `[[require]]` tables or `packages-dir` change. When a package is, or depends on, Mathlib, it then runs `lake exe cache get`, which downloads the build cache of Mathlib; this needs `curl`, a C compiler and the `leantar` of the toolchain that elan installs, and a failure exits with 255. With `MATHLIB_NO_CACHE_ON_UPDATE=1`, `sync` does not run it.

The content of a package with a `path` is a part of the state of every block and function: after a change of one of its `.lean` files or of its `lakefile.toml`, `lakefile.lean` or `lake-manifest.json`, `status` prints `stale`. This leaves out directories whose name starts with a dot and directories with a lakefile of their own, such as a package that the package requires with a `path`.

The packages go to `.leanfran/<language>/workspace/.lake/packages`, for each language. `packages-dir` of `[lake]` puts them in one directory, relative to the project root, that languages and projects share. Projects that share a directory must select the same revisions of the packages. `packages-dir` is not a part of the state of the blocks.

### The cache of the support library

Models and some blocks import a Lean library that belongs to leanfran, such as `Clj` for Clojure. The first `sync` or `check` that needs the library builds it in a cache directory, and the workspaces of all projects get a copy of the result. Lake checks the copy by its traces and builds the library in the workspace if they do not match. The directory is `support/` in the first of these that is set:

| Variable | Directory |
|---|---|
| `LEANFRAN_CACHE_DIR` | `$LEANFRAN_CACHE_DIR` |
| `XDG_CACHE_HOME` | `$XDG_CACHE_HOME/leanfran` |
| `HOME` | `$HOME/.cache/leanfran` |

Each entry belongs to one language, one version of its library and one Lean toolchain. Several processes can use the directory at the same time, and it can be removed when none runs. With `LEANFRAN_NO_CACHE=1`, or when the directory is not writable and has no entry, Lake builds the library in each workspace. `--verbose` prints why the cache is not available.

### The project root

The project root is the nearest directory with `leanfran.toml`, from `--dir` (default: the working directory) upwards. Without one, it is the nearest directory with the package file of the language: `Cargo.toml`, `pyproject.toml`, `package.json`, `deps.edn`, `composer.json`, `go.mod`, `pom.xml`, `Gemfile`, `Package.swift`, `mix.exs`, `build.gradle.kts`, `CMakeLists.txt`, `pubspec.yaml`, `build.zig.zon` or a `.csproj` file. Several `.csproj` files in that directory are an error, and the project then needs a `leanfran.toml`. A directory with neither exits with 254. `leanfran.manifest.json`, `leanfran.lock`, `.leanfran/` and `lean/Proofs/` are in the project root; Rust's `.leanfran/rust/cache/` is in each crate.

A `leanfran.toml` in a directory above a project makes that directory the root. Give an independent project below it, such as a test fixture, its own `leanfran.toml`.

### Several languages in one project

`leanfran sync`, `leanfran check` and `leanfran status` without `--lang` run the command for each `[embed.<language>]` table in the order of the file. They run the next language after a failure and exit with the largest code. Without a `leanfran.toml` or an `[embed.<language>]` table they exit with 252. Every language has its own section in `leanfran.manifest.json` and `leanfran.lock`, and a command for one language keeps the bytes of the others.

### Theorems of the blocks

A proof with `sorry` in a Lean block gives a warning of `sync`, and the code is generated. `check` judges the theorems of every block and the proofs inside its definitions, and prints a row for each declaration that is not proved, before the rows of the functions:

```text
app.facts:facts [assumed]: axioms
app.facts:facts [unfinished]: sorry
```

| Status | Meaning |
|---|---|
| `sorry` | The declaration has a `sorry`, or is a theorem that rests on one |
| `axioms` | It is an `axiom` of the block, or rests on an axiom other than `propext`, `Quot.sound` and `Classical.choice` (`native_decide` adds one) |
| `replaced` | A definition in the block uses `@[implemented_by]`, unsafe recursion, or an `@[extern]` target for another language |
| `failed` | The kernel rejects the theorem or a declaration that it uses |
| `stale` | `status` only, as `<block> [theorems]: stale`: the block, a block that it uses, or a setting changed after the last `check` |

A definition is listed when its own value has a `sorry` or an axiom, or a proof that rests on one; a definition that calls it is not. An `axiom` that a block declares is listed even when no theorem uses it. An `example` is not a declaration, so it only gives the warning.

`check` writes the judged blocks and the rows to `blocks` and `theorems` of the language in `leanfran.lock`, and `status` prints them without running Lean. A `failed` or a `stale` row exits with 1, and with `--require proved` or `[check] require = "proved"` every row does. `status --require proved` also prints `stale` for the blocks of a project without a lock; without it, such a project has no rows. `status --require proved` is the gate for a CI job without Lean: it reads the committed `leanfran.manifest.json` and `leanfran.lock`, and exits with 1 unless the generated files are current and every theorem and obligation is recorded as `proved`. It trusts the committed lock, so run `check --require proved` in the job that has Lean to build the proofs again.

`leanfran --lang <language> theorems check --modules <Name> ...` judges Lean modules of the search path.

### Functions that a tool rejects

`check` judges each function apart from the others. A function is `unextracted` when the translation does not support its code, when its marks are wrong, when Lean rejects its translation (a wrong type, a recursion without a proof that it ends, a limit such as `maxHeartbeats`), or when a tool that the translation runs stops at it. A function that calls an `unextracted` function is `unextracted` too. The other functions keep their results, and `check` exits with 1. Each `unextracted` function has a line with its reason on standard error:

```text
src/calc.ts:24:10: error: unextracted src/calc.ts:power: the operator ** is outside the subset
src/calc.ts:28:8: error: unextracted src/calc.ts:cube: calls src/calc.ts:power, which is unextracted
src/calc.ts:33:8: error: unextracted src/calc.ts:label: Lean rejects the translation: Type mismatch
```

A function is also `unextracted` when a Lean block, or another module of the project that its translation imports, changes how Lean reads the translation:

- an instance on standard types, such as `instance : HMul UInt32 UInt32 UInt32`, that the translation uses;
- a macro or an elaborator for syntax of Lean, such as ``macro_rules | `($a - $b) => …``;
- a syntax or a notation that starts with a token of a syntax of Lean (`notation:65 a " + " b => …`), with an identifier or a term, or with a token such as `[[` that starts with a bracket. A notation of your own starts with a token of its own, such as `⊞`;
- an instance that replaces a coercion of Lean, such as `Coe Nat Int` or `Coe Bool Prop`.

Macros for tactics change proofs only, so they count for none of this.

In a proof file with errors, the proofs without errors count, and a proof with an error, or one that uses such a declaration, is `failed`. When Lean cannot read the imports of a file, or the file starts with `module`, all its proofs are `failed`.

When the source itself does not parse, compile or load, `check` judges no function: it prints `<file>:<line>:<column>: error: <message>`, exits with 254 and leaves `leanfran.lock` as it is.

### Functions of other types than their specs

A function and its spec have the same types when the Lean types of the model are those of the spec, up to `abbrev`. Functions of other types build, and `check`, `status` and the random test report them:

| Types | `check` and `status` | Random test |
| --- | --- | --- |
| Lean converts them with a coercion (a fixed-width integer for a spec of `Int`, `Option α` for `Option (Option α)`) | The state of the proof. A `proved` function does not replace its spec | Fails when the language cannot pass the argument to the spec, or when the result is not a value of the spec's type. In Python, TypeScript, PHP and Clojure, numbers that are equal are the same value |
| Lean does not convert them (a number for a spec of `String`, another number of arguments) | `unextracted`, exit code 1 | Fails |

The test of an argument that the spec does not take prints `<function> [<label>]: the spec failed` with the error, and that of a result of another type `<function> [refines]: mismatch`. The tests of other functions run:

```text
app::wrong::text [refines]: the spec failed (seed 1, run 0)
  input: x=0
  error: argument 1 has type u32, the spec expects String
app::wrong::words [refines]: mismatch (seed 1, run 0)
  input: x=0
  expected: "0", got: 0
```

A generated Clojure function does not check its arguments, so a spec that computes a value for an argument of another type returns it.

### Status as JSON

`status --output json` prints the rows as one JSON object on standard output, with the exit code of `--output text`, which is the default:

```json
{"blocks":[{"file":"src/app/_lean/arith.py","name":"app:arith","status":"missing"}],"functions":[{"id":"app:square","label":"refines","status":"proved"}],"theorems":[{"block":"app:arith","name":"unfinished","status":"sorry"}]}
```

A row of `blocks` has the status `stale` (with `"changed":true` when the content of the block differs, and without it when only a setting or a version does), `missing` (with the missing `file`) or `removed`. A row of `theorems` has a status of the [theorems](#theorems-of-the-blocks); a `stale` row has no `name`. A row of `functions` has a status of the lock, `stale` or `removed`; a removed function has no `label`, and a `proved` function whose `@[csimp]` replacement applies includes `"replaces":"<Name>"` (`(replaces <Name>)` in text output). `check --output json` runs `check` and prints the same JSON object, while `sync --output json` prints `{"blocks":0,"changed":0,"removed":0}` with the counts of the run. Without `--lang`, the output object has one entry for each configured language, as in `{"go":{"blocks":[],"functions":[],"theorems":[]}}`. A language whose command prints no rows because it fails has `{"error":{"code":255,"message":"..."}}` instead, with the exit code of its command and the last line of its message, so every `[embed.<language>]` table has a key.

### The proofs

The proofs of all languages are in `lean/Proofs/`. The `check` of a language does not build these files:

- a file that imports a Lean library of another language (such as `LeanPythonModel` or `LeanRustGen`), directly or through other proofs;
- a file that imports no library of this language, and that only files of the previous kind import, such as a lemma of a Rust proof that imports Mathlib;
- a file that imports no library of this language, that no proof of this language uses, and that imports a package which the Lean toolchain does not have. This applies when the lock has a section of another language and there is no `[[require]]`.

### Global state

Lean runs an `initialize` declaration once when a program starts. Generated modules have no such start, except in C, C++, Go and the programs that `--main` of TypeScript and PHP emits. Elsewhere, a definition that reads the value of an `initialize` declaration, such as a global `IO.Ref`, stops the generation with `<name> gets its value from an 'initialize' declaration, which the generated code does not run`. Pass the reference as an argument instead.

## Shared types

A `[[generate]]` table shares one definition of each supported Lean type, except in C, Emacs Lisp, SQL, Verilog, and DynamoDB. The module that declares a structure or inductive type without parameters generates its definition, even when the module has no public functions. A concrete type with parameters, such as `Packet Status`, goes in the first module that needs it. A type declared in a module outside the table follows the same rule.

The compiler generates modules in Lean's import order and uses the path and name of the definition already generated for each type. A module can use types from another module with a parent or child namespace. The module where Lean declares a type determines its ownership, regardless of the type's namespace.

Use `bind` to refer to types defined elsewhere, including types generated by another table. When a type matches a binding, the binding takes priority over the definition in the table. The longest matching namespace wins, and a module's `bind` overrides the table's binding for the same namespace.

TypeScript resolves relative `bind` specifiers from the generated file that imports them. Use module-level `bind` when files in different directories need different relative specifiers.

The summary lists the modules of each Lake package and language in their configured order after glob expansion. `--output text` prints one line per module, and `leanfran: skipped <name>: <reason>` on standard error for each definition or type without generated code. `--output json` prints one array for all languages, in the form that `module generate --output json` prints (`module`, `files`, `functions`, `externs`, `skipped`, `data`, and `error` for a module that failed) plus `lang` and the 1-based `table` index.

## Exit codes

`0` success; `1` `--check` found missing, changed, or orphan generated files; `252` a missing `leanfran.toml`, one without `[[generate]]`, or invalid parameters; `254` an error in the project, such as an invalid `leanfran.toml` (`leanfran.toml:<line>:<column>: error: <message>`), a missing `lake-dir`, a failed `lake build`, a skipped item under `skipped = "error"`, a handwritten destination file, or a module that cannot be converted; `255` other errors, such as a missing `lake` or a Lake package that uses another Lean version. The modules after a failed one are still generated, and the command exits with the largest code of its languages.
