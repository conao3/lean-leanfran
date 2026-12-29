# Leanfran mutation audit

From the repository root, run the following commands with Lean 4.37.1 and
leanassay v0.4.0. In Codex Cloud, run `nix-cloud-inputs inputs` first.

```sh
nix develop .#compiler --command lake -d audit build --wfail
python3 maint/check-docs.py
```

Lake fetches the pinned packages on the first build. The relative symlinks
let Leanassay recover the original Lean sources beside the audit package
when it elaborates a mutant. Keep the links intact when checking out the
repository. Lake builds each module under `Audit/` independently because
generated sampler instances can have the same names across models.

## Finding in the TypeScript model

With only the model's own theorems, `#assay Ts.abs` reports one HOLE.
The mutant `fun _ => default` returns zero for every integer.
`Ts.abs_nonneg` requires only a nonnegative result, which zero satisfies
for every input. The reported witness is `a = 1`, where the model returns
one and the mutant returns zero. Of eight mutants, four were killed, two
were equivalent on the sampled inputs and one failed to elaborate.

`Audit/TypeScript.lean` proves `abs_magnitude` against `Int.natAbs`.
It specifies the magnitude for both signs and kills the constant-zero
mutant. To reproduce the baseline, run the following in a separate Lean
file in the audit package with `lake env lean`.

```lean
import Leanassay
import LeanTsLib.Ts

#assay Ts.abs
```

## Coverage and results

The suite covers selected pure functions in nine models. The synthesis
checks use audit-local theorems for SQL conversions and character safety,
DynamoDB comparison rewrites and range bounds, and Verilog width and
operand rules. The scalar sort check enumerates all five SQL scalar types.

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
| Total | 30 functions | 236 | 2 | 4 |

All 18 assays report zero holes, untested mutants and timeouts. All 58
clauses have at least one input satisfying their hypotheses. Equivalent
means agreement on the inputs compared. Stillborn mutants failed to
elaborate at the required type. Neither category counts as killed.

The existing Clojure, Dart integer division, TypeScript range and membership,
and C# unsigned division theorems alone kill every generated mutant for
those functions. For Dart, the two null checks are combined in one theorem
over optional integers. The original none case alone killed no mutant.

The C# and Zig success lemmas specialize the models' generic theorems to
bytes. The Swift arithmetic lemmas apply the model's theorems directly to
the concrete operations on Int. Using only the Arithmetic projections left
four mutants untested. For checked conversions, successful in-range samples
alone miss changes at the endpoints. The byte checks include -1, 0, 255 and
256 to cover both endpoints and overflow on either side.
