# Leanfran mutation audit

Run the mutation audit from the repository root:

```sh
make audit
```

Or run Lake directly inside the compiler shell:

```sh
nix develop .#compiler -c stdbuf -oL lake -d audit build -v --wfail
```

Lake fetches the pinned packages on the first build. The relative symlinks let Leanassay locate the original Lean sources beside the `audit/` package when elaborating mutants. Lake builds each module under `Audit/` independently so generated sampler instances stay isolated per model.

## Coverage

The suite audits pure model and synthesis functions across eighteen targets. Synthesis checks prove audit-local theorems for SQL conversions and character safety, DynamoDB comparison rewrites and range bounds, and Verilog width and operand rules. The SQL scalar sort check enumerates all five SQL scalar types.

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
| Python | floordiv, mod, abs, range | 18 | 2 | 1 |
| Go | div, mod | 6 | 0 | 4 |
| PHP | intdiv, mod, checked | 29 | 0 | 3 |
| C | checked, shiftCount | 26 | 0 | 0 |
| C++ | checked, shiftCount | 23 | 0 | 0 |
| Java | div, rem, compare | 32 | 0 | 1 |
| Kotlin | I32.div, I32.rem, U32.div, U32.rem | 56 | 0 | 0 |
| Ruby | div, rem, nat | 29 | 0 | 0 |
| Elixir | div, rem, floorDiv, mod | 40 | 0 | 0 |
| Total | 57 functions | 495 | 4 | 13 |

Across 512 mutants, the assays report zero holes, zero untested mutants, and zero timeouts. Equivalent mutants agree on all compared inputs, and stillborn mutants fail to elaborate or run.

Division in Python and Ruby rounds down, while division in Java and PHP truncates toward zero. The assays check the quotient and remainder for nonzero divisors and the error for zero. PHP also checks the overflow case when dividing the minimum signed 64-bit integer by `-1`. Go uses `UInt32` for its generic division and remainder operations. C and C++ check signed byte conversions at both limits and just outside them, and reject negative shift counts and counts at least as large as the operand width.

Kotlin uses an audit-local `Int32` sampler for signed division and remainder. Elixir covers both truncating and floor division with their corresponding remainders.

Clojure, TypeScript `range` and `mem`, Dart integer division, and C# unsigned division theorems kill every generated mutant directly from the model libraries. For TypeScript `abs`, `Audit/TypeScript.lean` pairs `Ts.abs_nonneg` with `abs_magnitude` (`Ts.abs a = (a.natAbs : Int)`) so the audited contract specifies magnitude as well as sign. Dart null checks combine `some` and `none` in one theorem over optional integers. C# and Zig checked-conversion lemmas specialize generic bounds to bytes (`-1`, `0`, `255`, `256`) to test both endpoints and overflow on either side, and Swift arithmetic lemmas apply the model theorems to concrete `Int` operations.
