<p align="center">
  <img src="docs/assets/banner.svg" alt="leanfran — prove in Lean, run in your language" width="100%">
</p>

<p align="center"><strong>Write it in Lean. Prove it in Lean. Run it in your language.</strong></p>

<p align="center">
  <a href="https://github.com/conao3/lean-leanfran/tags"><img src="https://img.shields.io/github/v/tag/conao3/lean-leanfran?sort=semver&amp;label=release" alt="Latest release"></a>
  <a href="https://github.com/conao3/lean-leanfran/actions/workflows/ci.yml"><img src="https://github.com/conao3/lean-leanfran/actions/workflows/ci.yml/badge.svg?branch=master" alt="CI"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache--2.0-blue.svg" alt="License: Apache-2.0"></a>
  <a href="lean-toolchain"><img src="https://img.shields.io/badge/Lean-v4.35.0-0f4c81.svg" alt="Lean v4.35.0"></a>
  <a href="https://github.com/conao3/lean-leanfran/stargazers"><img src="https://img.shields.io/github/stars/conao3/lean-leanfran?style=flat" alt="GitHub stars"></a>
</p>

<p align="center">
  <a href="https://crates.io/crates/leanfran"><img src="https://img.shields.io/crates/v/leanfran?label=Rust" alt="Rust on crates.io"></a>
  <a href="https://pypi.org/project/leanfran/"><img src="https://img.shields.io/pypi/v/leanfran?label=Python" alt="Python on PyPI"></a>
  <a href="https://www.npmjs.com/package/leanfran"><img src="https://img.shields.io/npm/v/leanfran?label=TypeScript" alt="TypeScript on npm"></a>
  <a href="https://clojars.org/io.github.conao3/leanfran"><img src="https://img.shields.io/clojars/v/io.github.conao3/leanfran.svg?label=Clojure" alt="Clojure on Clojars"></a>
  <a href="https://packagist.org/packages/conao3/leanfran"><img src="https://img.shields.io/packagist/v/conao3/leanfran?label=PHP" alt="PHP on Packagist"></a>
  <a href="https://pkg.go.dev/github.com/conao3/leanfran-go"><img src="https://pkg.go.dev/badge/github.com/conao3/leanfran-go.svg" alt="Go on pkg.go.dev"></a>
  <a href="langs/C/README.md"><img src="https://img.shields.io/github/v/tag/conao3/lean-leanfran?sort=semver&amp;label=C" alt="C from Git tags"></a>
</p>

<p align="center">
  <a href="#quick-look">Quick look</a> |
  <a href="#get-started">Get started</a> |
  <a href="#lean-at-the-core">Languages</a> |
  <a href="#what-you-can-build">Features</a> |
  <a href="#documentation">Documentation &amp; examples</a> |
  <a href="#contribution">Contribution</a>
</p>

# leanfran

leanfran brings Lean 4 to Rust, Python, TypeScript, Clojure, PHP, Go, and C. Write functions and proofs together, compile them to your application's language, and call them through native types. The generated code runs with a small host-language runtime, or with Lean's runtime library for C; Lean is needed to check and generate code, not to run the result.

The name `leanfran` comes from *lingua franca* (a common language), shortened from *leanfranca* to reflect using Lean types and specifications as a common language across host languages.

## Quick look

Install the compiler `leanfran` and Lean 4.35.0, and start a project. The two install lines take the compiler and the Python package from `master`:

```console
$ nix profile install 'github:conao3/lean-leanfran#leanfran'
$ elan default leanprover/lean4:v4.35.0
$ uv init --lib myapp && cd myapp
$ uv add 'leanfran @ git+https://github.com/conao3/lean-leanfran#subdirectory=langs/Python'
```

Put a Lean function and its proof in a Python file:

```python
# src/myapp/arith.py
from leanfran import lean

arith = lean("arith", r"""
def double (n : Nat) : Nat := n + n

theorem double_eq (n : Nat) : double n = 2 * n := by
  unfold double; omega
""")
```

Generate the module and call it as Python:

```console
$ uv run leanfran --lang python sync
info: leanfran-python-workspace: no previous manifest, creating one from scratch
✔ [2/6] Built LeanPythonEmbed.myapp.arith.arith (402ms)
✔ [3/6] Built LeanPythonModels (471ms)
✔ [5/6] Built LeanPythonEmbed (359ms)
Build completed successfully (6 jobs).
leanfran: 1 blocks checked and generated
$ uv run python -c 'from myapp.arith import arith; print(arith.double(21))'
42
```

Change the theorem to `double n = 3 * n` and generation stops at the proof:

```console
$ uv run leanfran --lang python sync
✖ [4/6] Building LeanPythonEmbed.myapp.arith.arith (296ms)
src/myapp/arith.py:8:18: error: (lean block myapp.arith:arith, Lean 5:17) omega could not prove the goal:
a possible counterexample may satisfy the constraints
  a ≥ 1
where
 a := ↑n
Some required targets logged failures:
- LeanPythonEmbed.myapp.arith.arith
error: build failed
leanfran: lake build exited with 1
```

Every supported language embeds Lean the same way (see the table below). The output above is from the compiler and the Python package built from this repository with Lean 4.35.0.

## Lean at the core

leanfran compiles Lean's compiler IR into source code for the selected language. For C, it uses Lean's C emitter and adds headers, conversion code and link settings. You can generate code from a Lean project or embed Lean blocks directly in host-language source files. Proofs are checked by Lean during generation and erased from the executable code.

| Language   | Start here                                     | Package                                                                               | Integration                                    |
| ---------- | ---------------------------------------------- | ------------------------------------------------------------------------------------- | ---------------------------------------------- |
| Rust       | [Rust quick start](langs/Rust/README.md)             | [leanfran on crates.io](https://crates.io/crates/leanfran)                            | `lean!`, Rust types, Cargo build integration   |
| Python     | [Python quick start](langs/Python/README.md)         | [leanfran on PyPI](https://pypi.org/project/leanfran/)                                | `lean(...)`, pydantic models, Python modules   |
| TypeScript | [TypeScript quick start](langs/TypeScript/README.md) | [leanfran on npm](https://www.npmjs.com/package/leanfran)                             | `lean(...)`, TypeScript types, Standard Schema |
| Clojure    | [Clojure quick start](langs/Clojure/README.md)       | [io.github.conao3/leanfran on Clojars](https://clojars.org/io.github.conao3/leanfran) | `deflean`, Clojure values, JVM namespaces      |
| PHP        | [PHP quick start](langs/PHP/README.md)               | [conao3/leanfran on Packagist](https://packagist.org/packages/conao3/leanfran) | `#[Lean]`, `#[Model]`, `leanfran --lang php sync` |
| Go         | [Go quick start](langs/Go/README.md)                 | [leanfran-go on pkg.go.dev](https://pkg.go.dev/github.com/conao3/leanfran-go) | `go get github.com/conao3/leanfran-go`, embedded Lean, Go module tool |
| C          | [C quick start](langs/C/README.md)                   | [Git tags](https://github.com/conao3/lean-leanfran/tags), Nix flake output `#leanfran` | `leanfran:lean` comments, C headers, pkg-config, Make and CMake |

## What you can build

- **Proved Lean functions in your application.** Keep an algorithm and its correctness proof together in Lean, then call the function generated from it.
- **Validated data at the boundary.** Lean structures and inductive types map to host-language values. Supported proof fields become runtime checks for the invariants your proofs assume.
- **Specifications for host-language code.** Bind supported Rust, Python, TypeScript, Clojure, PHP, Go, or C functions to Lean specifications, translate them to Lean, and check proof obligations. Each language guide describes its supported subset and verification tools.

The backends share Lean's semantics and are tested against Lean's native C backend. Their supported types, externs and host-language integrations are documented in the [language guides](#documentation).

Proofs are theorems about Lean definitions. The code that runs is generated from those definitions, and tests cover the step from proof to running code: each backend's emitter and runtime (for C, Lean's own C emitter and runtime and leanfran's conversion code) is tested against Lean's native C backend. A proof about a host-language function is a theorem about its translation to Lean, so the translator is outside the proof. The [C proof scope](docs/c-guide.md#c-subset-and-proof-scope) and the [Go proof scope](docs/go-guide.md#go-subset-and-proof-scope) list what their proofs trust.

## Get started

Choose a language above and install its host package and the compiler. Lean 4.35.0 is required for generation and proof checking. One executable, `leanfran`, compiles to every language; `--lang` selects the language. With Nix, install the compiler of the release of your host package:

```sh
nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'
leanfran --lang python module generate --module-name MyModule --search-path .lake/build/lib/lean --output-file my_module.py
```

`--lang` takes `rust`, `python`, `typescript`, `clojure`, `php`, `go` or `c`. Take the compiler and the host package from the same release, or both from the same commit of `master`. The pages on `master` describe the commands of `master`: for a release, read the pages of its tag, such as [v0.15.0](https://github.com/conao3/lean-leanfran/tree/v0.15.0), and put the tag in the URL. Without `/v<version>`, the URL installs the compiler of `master`. The package also holds the Lean library of the Go backend and the C support files. The `#rust` package adds the Cargo CLI and the Aeneas verification tools to the compiler. Without Nix, build the compiler from a checkout of a release tag with `lake build leanfran`.

The Rust crates require Rust 1.88, and the Cargo CLI `cargo-leanfran` requires Rust 1.89.

To compile the modules of a Lake package to several languages, list them in the project file `leanfran.toml` and run `leanfran generate`. It binds the types the generated modules share. See the [generate guide](docs/generate-guide.md).

Follow the [Go quick start](langs/Go/README.md) to add the Go module and tool to your application, and the [C quick start](langs/C/README.md) to generate and link a C library. Follow the other language quick starts for their dependencies, project setup, and generation commands.

### Embedded Lean blocks

In all seven languages, Lean blocks live in your source files. The host package reads them, and the compiler builds and generates them with three commands:

| Command | Effect |
| --- | --- |
| `leanfran --lang <language> sync` | Builds every block with Lake, generates the host-language files, and records them in `leanfran.manifest.json`. |
| `leanfran --lang <language> check` | Runs `sync`, translates the functions bound to Lean specifications, checks their proofs, and records the results in `leanfran.lock`. |
| `leanfran --lang <language> status` | Compares the sources with `leanfran.manifest.json`, the generated files, and `leanfran.lock` without Lean or Lake. |

`leanfran sync`, `leanfran check` and `leanfran status` without `--lang` run the command for every `[embed.<language>]` table of `leanfran.toml` in their order, and exit with the largest code. The [settings of `sync`, `check` and `status`](docs/generate-guide.md#settings-of-sync-check-and-status) describe the tables and projects with several languages.

`--dir <dir>` selects the project directory and defaults to the working directory. The project root is the nearest directory from there upwards with `leanfran.toml`, or else with the package file of the language (`Cargo.toml`, `pyproject.toml`, `package.json`, `deps.edn`, `composer.json`, or `go.mod`). `leanfran --lang <language> <command> --help` lists the options of a command. Commit `leanfran.manifest.json` and `leanfran.lock`, which are at the project root, and the generated files; C keeps its output directory out of version control because its link settings hold absolute paths. `sync` keeps each language's Lake workspace in `.leanfran/<language>/workspace` and writes `.leanfran/.gitignore`, which excludes that workspace and the lock file `.leanfran/lock`; commit `.leanfran/.gitignore` too.

| Exit code | Meaning |
| --- | --- |
| 0 | Success. |
| 1 | `status` printed a `stale`, `missing`, or `removed` line, `check` or `status` found an `unextracted` or `failed` obligation, or an obligation is not `proved` under `--require proved`. |
| 252 | An argument is invalid. |
| 254 | The project has an error: a Lean error (reported at the line in your source file), a block the host package cannot read, or a file in the way that leanfran did not generate. |
| 255 | The environment has an error: the host package, `lake`, `lean`, clang, or `sha256sum` (`shasum` on macOS) is missing, or the compiler and the host package come from different releases. |

Use the compiler and the host package from the same release. When they come from different releases, `sync`, `check` and `status` exit with 255 and one line that names the release to install: the compiler reads the version of the installed host package before it runs it, and the host package stops when an older compiler passes it `sync`, `check` or `status`. `sync`, `check` and `status` run `sha256sum` on Linux and `shasum` on macOS and exit with 255 when that command is not on PATH, so CI jobs that run them need it.

### Upgrade from 0.14.0

Upgrade to 0.15.0 first, with the commands below, and then follow [Upgrade from 0.15.0](#upgrade-from-0150): later compilers do not recognize the files that 0.14.0 generated. Upgrade the compiler and the host package to the same release (a 0.15.0 compiler with a 0.14.0 host package, or the reverse, exits with 255 and names the release to install), then run the commands below of 0.15.0 once in each project and commit the result. `status` prints the files that `sync` will delete as `<path>: removed` lines. Delete `.leanfran/workspace/` and `.leanfran/sync.lock` if they are in the project.

| Language | Run once | Commit |
| --- | --- | --- |
| Python | `leanfran --lang python sync --package <dir>` for each package, then `check` for a package with `@model` functions | `leanfran.manifest.json`, `.leanfran/.gitignore`, `leanfran.lock` |
| TypeScript | `leanfran --lang typescript sync --package <dir>`, then `check` for a package with `model(...)` functions | the deletion of `.leanfran/blocks.json`, `leanfran.manifest.json`, `.leanfran/.gitignore`, `leanfran.lock` |
| PHP | `leanfran --lang php sync`, then `check` for a project with `#[Model]` functions | the deletion of each output directory's `leanfran.json`, `leanfran.manifest.json`, `.leanfran/.gitignore`, `leanfran.lock` |
| Go | `leanfran --lang go sync`, then `check` for a module with `//leanfran:model` functions | the deletion of each package's `leanfran.json`, `leanfran.manifest.json`, `.leanfran/.gitignore`, `leanfran.lock` |
| C | `leanfran --lang c sync`, then `check` for a project with `LF_MODEL` functions | `leanfran.manifest.json`, `.leanfran/.gitignore`, `leanfran.lock` |

`sync` deletes the files named in the deletions above. Commit after `check`: until then, `status` reports every function as `stale`, and in TypeScript the generated modules lack the calls into proved TypeScript functions. In C, `sync` also deletes `<out-dir>/leanfran.manifest.json`; if `.gitignore` lists `leanfran.lock`, remove that line so that the lock can be committed.

### Upgrade from 0.15.0

The options, commands, environment variables and exit codes of every language follow one form. The old names are gone: an old option or command exits with 252. Change the scripts and CI jobs that use them.

In each project:

1. Upgrade the compiler and the host package to the same release.
2. Move the settings to `leanfran.toml` as the [settings table](#settings-from-0150) says.
3. Rename the labels, options and theorems of the [source table](#sources-from-0150).
4. Follow the [Rust](#rust-from-0150) or [Clojure](#clojure-from-0150) migration if applicable. Run `leanfran --lang <language> sync`, then `check` for a project with verified functions, and commit the result. Until then, `status` reports the old entries as stale.
5. If you link `libleanfran.a` in C, link the implementations of any functions that replace proved specifications as well. Put implementation object files before `-lleanfran`, or a static library that holds them after it. For tests that need the original Lean definitions, use `LEANFRAN_SPEC_LDLIBS` from `leanfran.mk`, `leanfran-spec.pc` (pkg-config), or `leanfran::spec` (CMake) instead. See [C linking and replacement](docs/c-guide.md#replacing-a-proved-specification).

#### Settings from 0.15.0

| Language | 0.15.0 | Now |
| --- | --- | --- |
| All | The options of each language | One `leanfran.toml` at the project root with `[check]`, `[[require]]`, `[embed.<language>]` and `[[generate]]`. An unknown key or a value of another type exits with 254 and its position |
| All | The directory of `--dir` or `--package`, or the nearest package file | The project root is the nearest directory upwards with `leanfran.toml`, or else with the package file of the language. A directory with neither exits with 254 |
| Python | `--package <dir>` for each package | `paths` in `[embed.python]`, or the package `src/<name>` or `<name>` of the project name in `pyproject.toml`; a package removed from them loses its generated files |
| TypeScript | `"leanfran": { "tagKey", "option" }` of `package.json` | `tag-key` and `option` in `[embed.typescript]`. Only `status` detects a change of them; `lean(...)` at run time does not |
| PHP | `extra.leanfran.paths` and `extra.leanfran.require` of `composer.json` | `paths` in `[embed.php]`, and `[[require]]` |
| Go | `paths` and `require` of `leanfran.config.json` | `paths` in `[embed.go]`, and `[[require]]` |
| C | `sources`, `lean-files`, `cflags` and `out-dir` at the top level of `leanfran.toml` | `sources`, `lean-files`, `cflags` and `output-dir` in `[embed.c]` |
| Rust | `[package.metadata.leanfran] require` of `Cargo.toml`, `LEANFRAN_REQUIRE` | `[check] require = "proved"`. `LEANFRAN_REQUIRE` has no effect |
| Clojure | `deflean` generates the code when it expands, in `.leanfran/cache/` | `leanfran --lang clojure sync` generates the code in `_lean/` next to the namespace, and `deflean` reads it. Commit the code, and delete `cache/`, `out/` and the Lake files directly in `.leanfran/` |
| Clojure | No settings of `deflean` | `paths` in `[embed.clojure]`, and `[[require]]` |
| Clojure | `leanfran.typed/check` compares a function with its model | `leanfran.typed/check-translation`, which runs the model that `sync` generated, for the functions with marks and those that a block names in `(clojure f ...)`. `:at` metadata of the function lists the types of `:at`. `leanfran.typed/check` compares a function with the specifications of its marks `:refines`, `:requires` and `:ensures` |
| Clojure | The option `:throws` of `check` | Removed. A function that throws fails `check`, and passes `check-translation` |
| `[[generate]]` | `out-dir` | `output-dir` |

Settings left in an old place of TypeScript, PHP, Go, C or Rust exit with 254 and a message that names the new table.

#### Sources from 0.15.0

| Language | 0.15.0 | Now |
| --- | --- | --- |
| Clojure | `:use` of `deflean` | `:uses`. Another unknown key is an error |
| C | The line `imports: <name>, …` of a block | `uses: <name>, …` |
| TypeScript | The label `returnsNat` and the theorems `<function>.proof.returnsNat` | `returns_nat` |
| Every language with `ensures` | Also labels with other characters, such as `inRange` | A label matches `[a-z][a-z0-9_]*`. `refines` is reserved, and so is `returns_nat` in Python, TypeScript and Rust |
| Every generated file | A first line in the form of each language, none in Clojure and C | `Code generated by leanfran --lang <language> (generator <N>) from <Lean module>. DO NOT EDIT.` in a comment |
| Files that `sync` overwrites or deletes | Files with the header of leanfran | The files of the manifest, and those whose first line names the language and a Lean library of its workspace |
| Go and PHP `module generate --output-dir` | Deletes other generated files of the directory | Go deletes nothing. PHP deletes the files of an earlier run of the same module |
| C | A spec whose public C function has other types than the `LF_MODEL` function | `skipped:` in the model test, which passes | The test of the function fails with the types |
| C | A `typedef` of `size_t` in a signature, and a `typedef` as a result | `UInt64`, and a result `typedef` is `unextracted` | Its definition: `USize` for `size_t` |

#### Random tests from 0.15.0

| | 0.15.0 | Now |
| --- | --- | --- |
| Number of inputs | 256 in Rust, 100 in Clojure, 200 in the others | 200, or `LEANFRAN_RUNS` (1 to 2147483647), which counts the inputs that satisfy `requires` |
| Seed | The default of the library in Rust, Python, TypeScript and Clojure, 1 in the others | 1, or `LEANFRAN_SEED` (0 to 9223372036854775807) |
| Value out of range | Different in each language | `leanfran: <name> must be a decimal number between <least> and <most> (got <value>)` |
| Environment variable of proptest | `PROPTEST_CASES` | No effect |
| Failure | Different in each language | `<id> [refines]: mismatch (seed <seed>, run <n>)` or `<id> [<label>]: <spec> does not hold (seed <seed>, run <n>)`, then `input:` and `expected: …, got: …` or `result:` |
| Name of the specification | Different in each language | The name in the block, such as `atLeast` |
| A function or a specification that throws or panics | Different in each language | `failed: <exception>` as the value of the function, or `the spec failed` and `error: <exception>` |
| Few inputs satisfy `requires` | Different in each language | Fails with `<id>: only <n> of <m> inputs satisfied requires (seed <seed>)` after 100 discarded inputs per run |

With PHP, `Verify::checkModel` takes `?int $runs = null, ?int $seed = null`.

#### Calls to proved implementations

Generated code can call a host function in place of its Lean definition after `check` proves an eligible `refines` obligation. Random tests still compare the host function against the original Lean definition. How the generated code finds the host function depends on the language:

| Language | How it finds the host function | If the implementation is not present |
| --- | --- | --- |
| Rust | A direct call within the same crate | The implementation must be present at build time |
| Python | Looks up the function in its module when called | Uses the Lean definition if the module or function is not available |
| TypeScript | Imports the host module in the generated code | The host module must be present at import time |
| Clojure | Resolves the Var when called | Uses the Lean definition if the Var is unavailable or unbound |
| PHP | Looks up the function or loads its class when called | Uses the Lean definition if the function or class is not available |
| Go | Calls the function directly in the same package; other packages register the function when they load | Uses the Lean definition until the other package registers its function |
| C | Resolves the function when linking | Linking `libleanfran.a` fails if the definition is missing |

#### Rust from 0.15.0

| | 0.15.0 | Now |
| --- | --- | --- |
| `leanfran.lock` | TOML in the crate | The `rust` section of the JSON lock in the project root. Remove the TOML lock and regenerate it with `leanfran --lang rust check`; the compiler rejects a non-JSON lock with exit code 254 |
| Generated code of `lean!` | `.leanfran/cache/` | `.leanfran/rust/cache/`. Change `include` of `Cargo.toml` |
| Generated Lean package | `lean/lakefile.toml`, `lean/lean-toolchain` and `lean/LeanRustGen/` | Remove those generated files. The disposable workspace is `.leanfran/rust/workspace/`; move additional Lake dependencies into `[[require]]` and a shared package directory into `[lake] packages-dir` |
| Handwritten Lean | `lean/Proofs/`, `lean/External.lean`, `lean/ExternalTypes.lean` | Keep `lean/Proofs/` at the project root, move both external files into it and use the `Proofs.External` and `Proofs.ExternalTypes` imports |
| Function IDs and status rows | `crate::<module>::<function>`; function and obligation on separate lines | `<crate_name>::<module>::<function> [<label>]: <state>`, and `<id>: removed` for a function only in the lock |
| State of an unjudged obligation | `unchecked` | `stale` |
| Function without obligations | `model only` | No row |
| A proof file changed since `check` | Not detected | `status` reports `stale`. Put the proof gate in CI with `leanfran --lang rust check --require proved`; it does not run in `cargo build`, which also no longer shows proof warnings or proof status in rustdoc |
| Rust version | 1.88 | 1.88, and 1.89 for `cargo-leanfran` |
| A spec of other types than its function, a wrong label of `ensures`, a generic function without `instances` | A rustc error that stops the build | The crate builds. `check` and `status` give the state that Lean finds, `unextracted` for a wrong label, and only the test of the function fails ([Functions of other types than their specs](docs/generate-guide.md#functions-of-other-types-than-their-specs)) |

#### Clojure from 0.15.0

| | 0.15.0 | Now |
| --- | --- | --- |
| Workspace and output | `.leanfran/`, with cached Clojure in `.leanfran/cache/` | Remove the old generated Lake files and cache. Keep `.leanfran/clojure/workspace/` out of Git; commit the generated `_lean/` next to each namespace and the manifest and lock at the project root |
| Handwritten Lean | Lean sources alongside the old Lake workspace | Keep proofs in `lean/Proofs/` (module prefix `Proofs`); put reusable Lean modules in a separate Lake package and list it in `[[require]]` |
| Lock and function IDs | No lock-based proof status | The `clojure` section of `leanfran.lock` records function IDs as `<namespace>/<function>`, shown by `leanfran --lang clojure status` |

#### Commands, JSON, environment and exit codes from 0.15.0

| Commands and options | 0.15.0 | Now |
| --- | --- | --- |
| Project directory of `sync`, `check` and `status` in Python, TypeScript and PHP | `--package <dir>`, required in Python and TypeScript | `--dir <dir>`, the working directory by default |
| Rust embedded blocks and proof status | `cargo leanfran init`, `extract`, `check` and `status` | `leanfran --lang rust sync`, `check` and `status`. Install `cargo-leanfran` for the compiler to scan and translate Rust |
| Clojure embedded blocks and proof status | `deflean` generates the block on load | `leanfran --lang clojure sync`, `check` and `status`. `deflean` loads the generated code |
| Build a Lake package and generate its modules in Rust, TypeScript and Clojure | `project generate`, TypeScript `generate` | A `[[generate]]` table of `leanfran.toml` and `leanfran generate` |
| Rust proof check | `crate check --lake-dir <dir>` | `obligations check --lake-dir <dir>` |
| Clojure generation | `module generate-namespace --namespace <ns> --strip-namespace <Name>` | `module generate --clojure-namespace <ns> --namespace <Name>` |
| Clojure `ns` form | `--forms-only`, `--no-forms-only` | `--forms-only` |
| C generation | `generate --roots a,b --out-dir <dir>`, which builds the module with Lake | `lake build <Module>`, then `lake env leanfran --lang c module generate --roots a b --output-dir <dir>` |
| C library | `build --out-dir <dir>` | `build --output-dir <dir>` |
| Go package name of `module generate` | `--package <name>` | `--go-package <name>` |
| Types defined outside the module in Rust | `--type-path <Name>=<path>` | `--type-module <Name>=<path>` |
| Lean version of the compiler | `--lang go --lean-version` | `--version`, which prints `leanfran <version> (Lean <version>)` with and without `--lang` |
| Usage | `help`, `module help` | `--help` or `-h` after `leanfran`, after `--lang <language>` and after each command |
| Rust CLI version | `cargo leanfran --version` prints `cargo-leanfran <version>` | `leanfran --lang rust --version` prints `leanfran <version> (Lean <version>)` |
| Arguments of a command | Rust, Python, TypeScript and Clojure accept the options of another command, and the last value of a repeated option counts | An option that the command does not list, or a repeated one with a single value, exits with 252 |

| JSON of `module generate` | 0.15.0 | Now |
| --- | --- | --- |
| Name of the generated module in a job | `rust_path`, `python_path`, `go_path`, `php_namespace`, `ts_root` | `path` |
| Types defined outside the job | `type_paths` in Rust; `type_modules` with `module`, `php_namespace`, or strings | `type_modules`, an array of `{"namespace", "target"}` |
| Python models in a job | `"adopt": true` in `type_modules` | `model_modules`, an array of `{"namespace", "target"}` |
| A job with an unknown key | Ignored in Rust, Python, TypeScript, PHP and Go | Exits with 252 and names the job and the key |
| Summary | Counts or lists, different in each language | `module`, `files`, `functions`, `externs`, `skipped`, `data`, and `error` for a failed job |

| Environment variable | 0.15.0 | Now |
| --- | --- | --- |
| Automatic `sync` of the Python and TypeScript runtimes | `LEANFRAN_PYTHON_AUTO_SYNC`, `LEANFRAN_TS_AUTO_SYNC` | `LEANFRAN_AUTO_SYNC` |
| Clojure workspace | `LEANFRAN_CLJ_WORKSPACE` (earlier development builds: `LEANFRAN_CLOJURE_WORKSPACE`) | No workspace override; use `leanfran.toml` for the project and Lake settings |
| Rust build | `LEANFRAN_OFFLINE`, `LEANFRAN_REQUIRE` | No offline flag or build-time proof gate. The build uses the committed code; opt in to generation with `LEANFRAN_AUTO_SYNC=1` |
| Lake executable | `lake` on PATH for Rust `lean!` | `LAKE`, or `lake` on PATH |

| Exit code | 0.15.0 | Now |
| --- | --- | --- |
| `--lang <language>` without a command | 0, and the usage on standard output (252 in C) | 252, and the usage on standard error |
| `status` with a `failed` or `unextracted` function | 0 without `--require proved` | 1 |
| `--modules` or `--module-name` names a module that is not in the search path | 252 | 254 |
| A missing directory | 252 for `generate --dir` and the Rust `--lake-dir`, 255 for the C `build` | 254 |
| `leanfran generate` with a failed `lake build` | 255 | 254 |
| `leanfran generate` with an invalid `leanfran.toml` | 252 | 254 |
| Several failed `--batch` jobs | The first code in Python, TypeScript, PHP and Go | The largest code |
| An error such as an output file that cannot be written, in Clojure | 254 | 255 |
| Rust CLI with invalid arguments | `cargo leanfran` exits with 2 | `leanfran --lang rust` exits with 252 |
| Rust CLI with a project or environment error | `cargo leanfran` exits with 1 | `leanfran --lang rust` exits with 254 or 255 |
| Rust status with a `stale`, `failed`, `unextracted` or `removed` function | `cargo leanfran status` exits with 0 | `leanfran --lang rust status` exits with 1 |

Messages start with `leanfran: ` in every language, where 0.15.0 writes `leanfran --lang <language>: `, `leanfran-go: `, `cargo leanfran: ` and others. Errors with a position start with `<file>:<line>:<column>: error: `, also for a function that cannot be translated (`error: unextracted <id>: <message>`).

## Documentation

| Language   | Quick start                                   | Full guide                                                | Examples                                           |
| ---------- | --------------------------------------------- | --------------------------------------------------------- | -------------------------------------------------- |
| Rust       | [Setup and first block](langs/Rust/README.md)       | [Types, verification and CLI](docs/rust-guide.md)         | [Rust samples](langs/Rust/samples/README.md)             |
| Python     | [Setup and first block](langs/Python/README.md)     | [Models, verification and CLI](docs/python-guide.md)      | [Python samples](langs/Python/samples/README.md)         |
| TypeScript | [Setup and first block](langs/TypeScript/README.md) | [Schemas, verification and CLI](docs/typescript-guide.md) | [TypeScript samples](langs/TypeScript/samples/README.md) |
| Clojure    | [Setup and first block](langs/Clojure/README.md)    | [Types, verification and CLI](docs/clojure-guide.md)      | [Clojure samples](langs/Clojure/samples/README.md)       |
| PHP        | [Setup and first block](langs/PHP/README.md)       | [Embedding, types, verification and CLI](docs/php-guide.md)     | [PHP samples](langs/PHP/samples/README.md)               |
| Go         | [Setup and first block](langs/Go/README.md)         | [Embedding, types, verification and CLI](docs/go-guide.md) | [Go samples](langs/Go/samples/) |
| C          | [Setup and generation](langs/C/README.md)           | [Embedding, types, verification and linking](docs/c-guide.md) | [C samples](langs/C/samples/) |

## Contribution

New language support is welcome! Use the latest [Claude Opus](https://www.anthropic.com/claude/opus),
[OpenAI Sol](https://developers.openai.com/api/docs/models), or a model with a comparable
score on the [Artificial Analysis Intelligence Index](https://artificialanalysis.ai/models#intelligence),
and ask your coding agent to follow [this guide](docs/add-language.md):

```text
Read docs/add-language.md and add support for <LANGUAGE> to leanfran.
```

### Development

The repository has a shared Nix environment and Lean toolchain, with language-specific source and packages under `langs/`. Use `.#php` and `.#php85` for PHP 8.4 and 8.5, and `.#go` and `.#go126` for Go 1.27 and 1.26.

```sh
nix develop
make check
make check BACKENDS=Python
```

See [CONTRIBUTING.md](CONTRIBUTING.md) for build targets, formatting, packaging and the coordinated release process. Implementation notes live in [docs/](docs/); maintenance tools live in [maint/](maint/).

## License

[Apache-2.0](LICENSE).
