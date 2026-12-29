# Zig

Compile a Lean block into Zig and call it from a Zig program. Lean and Lake run at build time.

## Install

Use Zig 0.17.1, Lean 4.37.1 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). The package supports x86_64 and aarch64 on Linux and macOS. Match its version to `leanfran --version`. This example targets 0.33.0.

```sh
zig init --minimal
zig fetch --save git+https://github.com/conao3/leanfran-zig#v0.33.0
```

`zig init --minimal` creates `build.zig` and `build.zig.zon`, and `zig fetch --save` writes the URL and the hash of the package to `build.zig.zon`. Leave out the first command in a project that has these files. Replace `build.zig`, or add the call of `setup` to yours.

```zig
const std = @import("std");
const leanfran_pkg = @import("leanfran");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const dep = b.dependency("leanfran", .{ .target = target, .optimize = optimize });
    const exe = b.addExecutable(.{ .name = "example", .root_module = b.createModule(.{
        .root_source_file = b.path("src/main.zig"),
        .target = target,
        .optimize = optimize,
    }) });
    leanfran_pkg.setup(b, dep, .{ .compile = &.{exe}, .modules = &.{exe.root_module} });
    b.installArtifact(exe);
    b.step("run", "Run the program").dependOn(&b.addRunArtifact(exe).step);
}
```

`setup` adds the imports `leanfran` and `leanfran_testing` to each of `modules`, and makes each of `compile` depend on the check of the [Lean blocks](#lean-blocks). List every program and every test that contains generated code. `.root` names the directory of the project file when it is not that of `build.zig`. `setup` also adds the step `leanfran-cli`, which builds the program that `sync` runs.

To build from a source checkout, write the dependency by hand instead of running `zig fetch`:

```zig
.dependencies = .{ .leanfran = .{ .path = "../lean-leanfran/langs/Zig" } },
```

The path is relative to `build.zig.zon`. Build the compiler from the same checkout.

## Quick start

Save the project file `leanfran.toml` next to `build.zig`.

```toml
[embed.zig]
paths = ["src"]
```

Create `src/main.zig`.

```zig
const std = @import("std");
const leanfran = @import("leanfran");

pub const range_check = leanfran.lean(@import("_lean/range_check.zig"),
    \\def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    \\theorem includesLower : inRange 10 = true := by decide
);

pub fn main(init: std.process.Init) !void {
    const inside = try range_check.inRange(.{ .gpa = init.gpa }, 10);

    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    try stdout.interface.print("{}\n", .{inside});
}
```

Run these commands from the project root. The program prints `true`.

```sh
leanfran --lang zig sync
zig build run
leanfran --lang zig check --require proved
```

The repository has four samples. Run `make -C langs/Zig/samples test` in `nix develop .#zig` after `make build BACKENDS=Zig`.

| Sample | Subject |
| --- | --- |
| [sum-to](../langs/Zig/samples/sum-to) | A standalone Lake module and `leanfran generate`, with a tail call that becomes a loop |
| [pricing](../langs/Zig/samples/pricing) | A structure with a proof field, generated from a standalone Lake module |
| [embed-range](../langs/Zig/samples/embed-range) | A Lean block in a Zig source and the check in `build.zig` |
| [verified-clamp](../langs/Zig/samples/verified-clamp) | A proved Zig function that replaces its spec, and random tests |

## Lean blocks

A Lean block is a file-level `pub const` with a call of `leanfran.lean`. The first argument imports the generated code, and the second is a string literal with the Lean source. A multiline literal needs no escapes. Import the package with `const leanfran = @import("leanfran");` in the same file. A constant with the value of that constant, such as `const lf = leanfran;`, is an error.

The name of the constant is the name of the block. Its generated code is `_lean/<name in snake case>.zig` beside the source, and the `@import` must name that file. `leanfran.leanWith` names the blocks that a block uses:

```zig
pub const limits = leanfran.lean(@import("_lean/limits.zig"),
    \\def upper : UInt32 := 20
);

pub const range = leanfran.leanWith(@import("_lean/range.zig"), .{ .uses = &.{"limits"} },
    \\def below (n : UInt32) : Bool := n <= upper
);
```

A name in `.uses` is relative to the directory of the source, such as `"../shared/limits"`. It is the only way to import another block: the scan rejects `import LeanZigEmbed...` in the text of a block. The definitions of all blocks share one Lean namespace. An unfinished theorem does not stop `sync`, so run the proof gate separately.

Two checks find a block that was edited after the last `sync`:

- The build runs `leanfran-zig guard` through `setup`, before it compiles the programs. It compares every block of the project with the key in its generated code. The key covers the text, `.uses`, the name of the constant and the name of the file, so a renamed source needs a `sync` too.
- The compiler compares the text and the `.uses` of the block with the copy in the generated code. This check needs no `setup`.

Both stop with `the Lean block <name> is out of date; run 'leanfran --lang zig sync'`. With `LEANFRAN_AUTO_SYNC=1`, the first check runs `sync` once instead. It starts the compiler that `LEANFRAN_CLI` names, or `leanfran` on `PATH`. The built program needs neither the sources nor Lean.

## Types

| Lean | Zig |
| --- | --- |
| `Nat`, `Int` | `leanfran.Nat`, `leanfran.Int`, with any number of digits |
| `UInt8` to `UInt64`, `Int8` to `Int64` | `u8` to `u64`, `i8` to `i64` |
| `USize`, `ISize` | `u64`, `i64` |
| `Float`, `Float32` | `f64`, `f32` |
| `Bool`, `Unit` | `bool`, `void` |
| `String` | `[]const u8`, which must be UTF-8 |
| `Char` | `leanfran.Char`, an `enum(u21)` without surrogates |
| `ByteArray` | `leanfran.Bytes`, a struct with `data: []const u8` |
| `Fin n` | `leanfran.Fin(n)`, for a bound below 2^64 |
| `Array α`, `List α` | `[]const T` |
| `Option α` | `?T`; `Option (Option α)` is `??T` |
| `α × β` | The tuple `struct { A, B }` |
| `Except ε α` | `leanfran.Except(E, A)`, a union with `err` and `ok` |
| A structure | `struct` |
| An inductive type whose constructors have no fields | `enum` |
| Another inductive type | `union(enum)`, with one struct for the fields of each constructor |
| A subtype | The type of its value |

`Nat.fromU64` and `Int.fromI64` make small numbers, and `toU64` and `toI64` return null for one that does not fit. `parseDecimal` and `formatDecimal` convert decimal text. A field that contains its own type without a slice between them is a `*const T`:

```zig
// inductive Expr where | lit (n : Int) | neg (e : Expr)
const one: gen.Expr = .{ .lit = .{ .n = .fromI64(1) } };
const minus_one: gen.Expr = .{ .neg = .{ .e = &one } };
```

Fields and tags have the Lean names in snake case, so `unitPrice` is `unit_price`. Functions keep the Lean name. A name that Zig reserves needs quotes, such as `@"fn"`. JSON uses the Lean names.

### Validation and memory

Zig cannot stop a struct literal that breaks a proof field, so every call checks its arguments, and returns `error.Invalid` for one that Lean would reject. These functions work on every type of the table:

| Function | Effect |
| --- | --- |
| `leanfran.validate(cx, value)` | Checks a value without a call |
| `leanfran.toJson(cx, value)` | Returns the JSON text |
| `leanfran.fromJson(T, cx, text)` | Reads and checks a value |
| `leanfran.jsonSchema(T, gpa, target)` | Returns the JSON Schema |
| `leanfran.free(gpa, value)` | Frees a result |

`cx` is a `leanfran.Call`. The result of a call, of `toJson` and of `fromJson` is a copy in memory of `cx.gpa`, which the caller frees. Arguments stay with the caller.

`cx.diag` takes a pointer to a `leanfran.Diagnostics`. After a failure, `path()` is the place, such as `$.items[0].quantity`, and `message()` the reason. The path of an argument starts with its name, as in `$.items`, and a failed proof field adds the name of that field. Both texts are in fixed buffers of 256 and 512 bytes, and a longer text ends with `...`.

```zig
var diag: leanfran.Diagnostics = .{};
const cx: leanfran.Call = .{ .gpa = gpa, .diag = &diag };
const item = leanfran.fromJson(pricing.LineItem, cx, text) catch |err| {
    std.debug.print("{t} at {s}: {s}\n", .{ err, diag.path(), diag.message() });
    return err;
};
defer leanfran.free(gpa, item);
```

### JSON and JSON Schema

| Lean | JSON |
| --- | --- |
| Integers, `Fin n` | A number without a fraction and an exponent |
| `Float`, `Float32` | A number; `toJson` rejects infinity and NaN |
| `Unit` | `null` |
| `ByteArray` | A string in Base64 with padding |
| `Option α` | `{}` or `{"value": x}`, for each layer |
| `α × β` | `{"fst": a, "snd": b}` |
| `Except ε α` | `{"error": e}` or `{"value": a}` |
| A structure | An object with the Lean names of the fields |
| An `enum` | The Lean name of the constructor |
| A `union(enum)` | `{"ctor": "<name>", "fields": {...}}` |

`fromJson` rejects a missing, an unknown and a duplicate key, text after the value, and Base64 other than what `toJson` writes. Arrays and objects can nest 128 levels, and a number in the text can have 4096 characters. `toJson` writes numbers of any length.

The target of `jsonSchema` is `.draft_2020_12`, `.draft_07` or `.openapi_3_0`. A schema has the bounds of numbers and lengths. Other propositions have no keyword, so keep the check at run time. The definitions of recursive types are under `$defs` in `.draft_2020_12` and under `definitions` in the other two. A schema of `.openapi_3_0` is a document of its own with references such as `#/definitions/<name>`, as in the other backends.

## Generated code

A public function takes a context first. `leanfran.Call` is that of a pure function, and `leanfran.IoCall` that of a function in `IO`, `BaseIO` or `EIO Empty`, with a `std.Io` in the field `io`.

| Field | Default | Meaning |
| --- | --- | --- |
| `gpa` | none | The allocator of the call and of its result |
| `diag` | `null` | Where a failure writes its place and reason |
| `on_panic` | `.fail` | `.fail` returns `error.LeanPanic` for a Lean `panic!`. `.proceed` goes on with the default value, as compiled Lean does. Both record the first panic in `diag` |
| `stack_bytes` | `null` | The stack that the call may use, 384 KiB without a value. A call inside another call or in `callOnStack` keeps the limit around it |

The errors are `OutOfMemory`, `Invalid`, `LeanPanic` and `StackOverflow`. A function in `IO` also returns `error.LeanIo` for an `IO.Error`, with its text in `diag`.

A Lean value is one machine word `V`: a small number, or a pointer to an object with a reference count. Fixed-width integers and floats stay unboxed. Each call has its own `Heap`, and `defer h.deinit()` returns all its memory and closes the file handles that are still open, also after an error. An update of an array, a string or a byte array that nothing else refers to happens in place.

A constant of a module is evaluated at its first use and shared by all threads. Its memory is on the persistent heap, which takes pages from the system and lasts until the process ends, not from `gpa`, so `std.testing.allocator` reports no leak for it.

A self tail call is a loop, and mutual tail calls use a trampoline. The runtime frees a long list or a deep tree of Lean objects with a constant stack. Other recursion uses the stack of the thread: each function compares `@frameAddress()` with the limit of the call and returns `error.StackOverflow` before the stack ends. The default assumes that 384 KiB of the stack are free when the call starts. On a thread with less, pass a smaller `stack_bytes` or use `leanfran.callOnStack`, which runs a function on a new thread with a stack of the given size:

```zig
const total = try leanfran.callOnStack(64 << 20, deep.sum, .{ cx, items });
```

`callOnStack` keeps 128 KiB of that stack in reserve, and returns `error.StackOverflow` for a size that is not larger. `leanfran.free` recurses on the pointers of a public Zig value, except on the last one, so free a deeply nested value on a stack as large as that of the call that made it.

Public types and functions include each line of their Lean docstring as a `///` comment.

The first lines of a generated file name the generator and the module, turn off `zig fmt` with `// zig fmt: off`, and hold the key of the block in `// leanfran:key`. `raw` has the functions of the Lean IR for the runtime and the tests, and is no stable API. Do not edit these files.

## Commands

- `leanfran --lang zig sync` builds the Lean blocks in the Lake workspace `.leanfran/zig/workspace`, writes the generated code and updates `leanfran.manifest.json`.
- `leanfran --lang zig check` runs `sync`, checks the theorems and the obligations, and updates `leanfran.lock`. `--require proved` fails unless all are proved.
- `leanfran --lang zig status` compares the sources with the manifest, the generated code and the lock without Lean. `--output json` prints one object.
- `leanfran generate` compiles the standalone modules of the project file.
- `leanfran --lang zig module generate` compiles one module of the Lean search path. `--as` names the file in `--output-dir`.
- `leanfran --lang zig obligations check` and `leanfran --lang zig theorems check` judge modules of the search path. `check` runs them for you.

`sync`, `check` and `status` read the sources with the program `leanfran-zig` of the package. The first of these that is set applies:

1. The environment variable `LEANFRAN_ZIG_CLI`.
2. `cli` of `[embed.zig]`.
3. `.leanfran/zig/bin/leanfran-zig` in the project, when it has the version of the compiler.
4. A new build with `zig build leanfran-cli --prefix .leanfran/zig`, which writes that file. It runs beside the `build.zig.zon` found from the first of `paths` upwards, and needs the call of `setup` in `build.zig`.

A program of the first two that is missing or has another version is an error with exit code 255.

## Configuration

```toml
[embed.zig]
paths = ["src"]
cli = "tools/leanfran-zig"
```

| Key | Default | Meaning |
| --- | --- | --- |
| `paths` | `["src"]` | Directories to scan recursively for `.zig` files, or single files |
| `cli` | none | The program `leanfran-zig`, relative to the project root unless absolute |

The scan leaves out `_lean`, `zig-pkg`, `zig-out`, `.zig-cache`, `.leanfran`, `.lake` and `.git`. Without a project file, the project root is the nearest directory with `build.zig.zon`.

A `[[generate]]` table compiles modules of a Lake package without a Lean block:

```toml
[[generate]]
lang = "zig"
lake-dir = "."
output-dir = "src/generated"
modules = [{ name = "Shop.LineItem", as = "cart_item" }]

[generate.bind]
"Shop.Money" = "../common/money.zig"
```

This writes `src/generated/cart_item.zig`, which the program imports with `@import("generated/cart_item.zig")`. `as` is a snake_case name without the extension. A `bind` value is the operand of `@import` for a file or a module with the types of that namespace. The table needs no `path`. See the [generation guide](generate-guide.md#names-and-files).

## Verifying functions

### Marking a function

Replace `src/main.zig` of the quick start with this program.

```zig
const std = @import("std");
const leanfran = @import("leanfran");
const leanfran_model_tests = @import("_lean/leanfran_model_tests.zig");

pub const facts = leanfran.lean(@import("_lean/facts.zig"),
    \\@[noinline] def clamp (x lo hi : Int64) : Int64 :=
    \\  if x < lo then lo else if x > hi then hi else x
    \\def twice (x : Int64) : Int64 := 2 * clamp x 0 100
);

// leanfran:model refines=facts.clamp
pub fn clamp(x: i64, lo: i64, hi: i64) i64 {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

pub fn main(init: std.process.Init) !void {
    if (try facts.twice(.{ .gpa = init.gpa }, 5) != 10) return error.UnexpectedValue;
    if (!leanfran_model_tests.run(init.io, init.gpa)) return error.ModelTestsFailed;

    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    try stdout.interface.writeAll("verified clamp passed\n");
}
```

Put `// leanfran:model`, with two slashes, directly above a file-level `pub fn`. It takes these words, each on the same line:

| Word | Meaning |
| --- | --- |
| `refines=<block>.<name>` | The function returns the value of this Lean definition |
| `requires=<block>.<name>` | The precondition, a Boolean definition that takes the arguments |
| `ensures=<label>:<block>.<name>` | A postcondition, which takes the arguments and then the result. It may occur more than once with different labels |

A function needs `refines` or `ensures`. The translator reads the source with `std.zig.Ast` and runs no code of the project. It supports this subset of Zig:

- parameters, results and locals of the types `bool`, `u8`, `u16`, `u32`, `u64`, `i8`, `i16`, `i32` and `i64`, each with its type written out;
- `+`, `-` and `*`, which trap on overflow, the wrapping `+%`, `-%` and `*%`, and the saturating `+|`, `-|` and `*|`;
- `/` and `%` of unsigned integers, `@divTrunc`, `@divFloor`, `@mod`, `@rem`, `@min` and `@max`;
- `&`, `|`, `^`, `~`, and `<<` and `>>` by a literal or an `@intCast`;
- comparisons, `and`, `or`, `!`, `@as`, `@intCast` and `@truncate`;
- `const` and `var`, assignments, `if`, `return`, `@panic` and `unreachable`;
- `switch` on an integer as an expression or statement, with integer literals, grouped cases, inclusive ranges and a required `else`. A boolean switch can cover both `true` and `false` without an `else`. Only the selected arm runs;
- `?T` for the scalar types above maps to Lean `Option`. A payload becomes `some` and `null` becomes `none`. In `x orelse y`, only a null value evaluates `y`. Unwrapping a null value with `.?` traps;
- `while` with a step, `break` and `continue`, without labels. A loop that runs 2^64 times counts as a trap;
- calls of functions of the same file that are not recursive.

An expression whose type Zig infers from more than its operands is rejected, such as `@min(a, 10) * 2`. Write `@as(u32, @min(a, 10)) * 2`. An implicit widening is rejected too, so write `@as(u32, @intCast(x))` for an `x` of type `u8`.

### Obligations and proof status

The model of a function is its Lean translation, and an obligation is the statement that the model keeps one word of the contract. A trap makes the obligation false. Run `leanfran --lang zig check` to see the missing one, and save this proof as `lean/Proofs/Pricing.lean`. The namespace is `LeanZigModel` and the path of the source.

```lean
import LeanZigModels

namespace LeanZigModel.src.main

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]
  grind

end LeanZigModel.src.main
```

`leanfran --lang zig check --require proved` is the proof gate. It fails for a missing proof, a `sorry`, an axiom other than those of Lean's standard library, and an `unextracted` function. A function outside the subset is `unextracted` with the reason at its line, and so are the functions that call it. The others keep their results.

After a proof of `refines`, `check` writes a `@[csimp]` lemma, and the generated code of `twice` calls the Zig function `clamp`. The original Lean body stays in the generated code as `_spec_<name>`, such as `_spec_clamp`, which the random tests call. A function replaces its spec only when all of this holds:

- `refines` is proved and there is no `requires`, because the generated code cannot assume a precondition;
- the function has at least one parameter;
- the spec is pure and has exactly the types of the function, `Bool` and integers with a fixed width.

Other types, such as `Nat`, `String` and structures, cannot be replaced: a value of a Zig function would need memory and could be outside the range of the Lean type.

The check in a build compares the Lean blocks only: their text, `.uses` and file names. It does not see an edit of a Zig function that replaces its spec, and the program then calls the edited function without a proof. `status --require proved` and `check --require proved` find it, so let CI run this before the build:

```sh
leanfran --lang zig status --require proved
```

An edit of the function, of a function that it calls, of the block or of the proof makes the result `stale`. `sync` then removes the replacement, and `check` adds it again after the proof holds. Build the program again after both.

### Random tests

`sync` writes `_lean/leanfran_model_tests.zig` beside the sources of marked functions. `run(io, gpa)` tests each function against the Lean definitions, prints the counterexamples to standard error and returns whether all passed. The tests also run a function that the translator rejects, when its types are supported. A word of the contract that names a missing definition, or one with other types, is a failure of its function with the reason `the spec failed`.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 zig build run
```

`LEANFRAN_RUNS` is the number of accepted inputs for each function, 200 by default, and `LEANFRAN_SEED` the seed, 1 by default. The first inputs are boundary values. An input that fails `requires` is discarded, and the test fails if the total exceeds `100 * LEANFRAN_RUNS`. A test needs at least one function and a positive run count. The result is compared with the original Lean body, and then the postconditions are checked in the order of the source.

`leanfran_testing` runs each function in a process of its own with `fork`, so a `@panic`, an overflow or an endless loop is a failure of that function only, as `failed: <reason>`. A `SafeAllocator` finds memory that a call does not free. A step of a check that takes longer than 10 seconds ends the process, whatever the function prints. Call `run` while the program has a single thread, because the child of a `fork` has no other thread. A failing input shrinks while the label, the reason and the way in which the function failed stay the same, so a wrong result does not replace a panic:

```text
src/main.zig#clamp [refines]: mismatch (seed 1, run 3)
  input: x=0, lo=1, hi=0
  expected: 1, got: 0
```

The module needs the safety checks of Zig, so it does not compile with `-Doptimize=ReleaseFast` or `-Doptimize=ReleaseSmall` (`.fast` and `.small`). Import the tests in a program or a test that you build in Debug or ReleaseSafe.

## Limits

- The package needs Zig 0.17.1 and a 64-bit target with x86_64 or aarch64. Pull requests are checked on Linux x86_64. `CI (macOS)` runs the checks on macOS arm64 weekly, without the comparison of the model operations with Zig, which needs Linux.
- The runtime is written in Zig and does not call libc for `Float`. The results of functions such as `Float.sin` and `Float.exp` can differ from those of glibc in the last digits.
- A definition that reads the value of an `initialize` declaration has no counterpart in Zig. This includes a global `IO.Ref` and `IO.rand`.
- `Task`, `IO.getEnv`, processes and sockets have no runtime functions. Generation stops with the names of the externs that are not in `langs/Zig/LeanZig/RuntimeExterns.lean`, and exit code 254.
- A handle that is open in the mode `append` moves to the end of the file before each write. It does not use `O_APPEND`, so the writes of several processes can overlap.
- A definition with a function argument, a type parameter or a proposition that cannot be decided has no public function. The summary lists it as skipped with the reason.
- The verified subset has no floats, slices, pointers, structs, nested optionals, errors, `for` or `comptime` parameters. A proof covers the operations of the translation, with the safety checks of Debug and ReleaseSafe. An overflow in ReleaseFast is undefined behavior, which a proof of the obligation rules out for the inputs that `requires` accepts.
- `leanfran_testing` does not compile in ReleaseFast and ReleaseSmall.
- A proof relies on the translator, the emitter, the runtime and the Zig compiler.
