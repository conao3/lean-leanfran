# Leanfran mutation audit

Run the mutation audit from the repository root:

```sh
make audit
```

Or run Lake directly inside the compiler shell:

```sh
nix develop .#compiler -c lake -d audit build --wfail
```

Lake fetches the pinned packages on the first build. The relative symlinks let Leanassay locate the original Lean sources beside the `audit/` package when elaborating mutants. Lake builds each module under `Audit/` independently so generated sampler instances stay isolated per model.

## Coverage

The suite audits pure model and synthesis functions across 18 targets with Leanassay v0.4.0. Synthesis checks prove audit-local theorems for SQL conversions and character safety, DynamoDB comparison rewrites and range bounds, and Verilog width and operand rules. The SQL scalar sort check enumerates all five SQL scalar types.

| Model | Functions | Killed | Equivalent | Stillborn |
| --- | --- | ---: | ---: | ---: |
| SQL | wrapInt, isPlainChar, BoundaryScalar.sort | 33 | 0 | 0 |
| DynamoDB | negate, flip, below, atMost | 92 | 0 | 0 |
| Verilog | bitsFor, Op.operands | 12 | 0 | 0 |
| Clojure | range, range2, odd?, gt, ge | 15 | 0 | 0 |
| C# | checked, div | 12 | 0 | 0 |
| Dart | bigTdiv, bigRem, bigEmod, nullBang | 31 | 0 | 1 |
| Swift | checked, add, sub, mul | 13 | 0 | 0 |
| TypeScript | abs, range, mem | 12 | 2 | 1 |
| Zig | checked, uDiv, uMod | 16 | 0 | 2 |
| C | shiftCount, checkDivisor | 37 | 0 | 1 |
| C++ | shiftCount, checkDivisor | 31 | 0 | 1 |
| Elixir | div, rem, floorDiv, mod | 40 | 0 | 0 |
| Go | div, mod | 6 | 0 | 4 |
| Java | div, rem | 20 | 0 | 0 |
| Kotlin | I32.div, I32.rem | 28 | 0 | 0 |
| PHP | intdiv, checked | 25 | 0 | 3 |
| Python | floordiv, mod, range | 13 | 0 | 0 |
| Ruby | div, rem | 18 | 0 | 0 |
| Total | 51 functions | 454 | 2 | 13 |

All assays report zero holes, zero untested mutants, and zero timeouts. Equivalent mutants agree on all compared inputs, and stillborn mutants fail to elaborate at the required type.

Clojure, TypeScript `range` and `mem`, Dart integer division, and C# unsigned division theorems kill every generated mutant directly from the model libraries. For TypeScript `abs`, `Audit/TypeScript.lean` pairs `Ts.abs_nonneg` with `abs_magnitude` (`Ts.abs a = (a.natAbs : Int)`) so the audited contract specifies magnitude as well as sign. Dart null checks combine `some` and `none` in one theorem over optional integers. C# and Zig checked-conversion lemmas specialize generic bounds to bytes (`-1`, `0`, `255`, `256`) to test both endpoints and overflow on either side, and Swift arithmetic lemmas apply the model theorems to concrete `Int` operations.

C and C++ check both ends of the valid shift range and distinguish division by zero from signed overflow. PHP checks the signed 64-bit bounds and division of the minimum integer by `-1`. Go and Kotlin use local `Int32` generators. Java checks truncating division, Python and Ruby check floor division, and Elixir checks both rounding rules.
