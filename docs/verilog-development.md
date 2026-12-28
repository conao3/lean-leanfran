# Verilog development

The [Verilog guide](verilog-guide.md) describes the types, ports, timing and limits for users.

## Layout

- `langs/Verilog/LeanVerilog/Netlist.lean` is the netlist: operations on nodes of a fixed width and signedness. It shares equal nodes and folds constants.
- `langs/Verilog/LeanVerilog/Analyze.lean` maps Lean types to hardware types and their ports, and gives the reasons for unsupported types.
- `Leanfran/Synth/Machine.lean` evaluates kernel expressions for Verilog, SQL and DynamoDB. `Leanfran/Synth/Audit.lean` checks the definitions against compiled Lean.
- `langs/Verilog/LeanVerilog/Eval.lean` supplies the machine with netlist primitives, branch conditions, multiplexers and rules for erased values.
- `langs/Verilog/LeanVerilog/EmitVerilog.lean` prints combinational and clocked modules, and `langs/Verilog/LeanVerilog/Cli.lean` holds the command line.
- `langs/Verilog/LeanVerilogTest/` has the test definitions (`Vectors.lean`, `Dividers.lean`, `Machines.lean`) with their helpers (`Operations.lean`), the rejected definitions (`Rejected.lean`), and the oracles (`Oracle.lean`, `OracleMain.lean`, `SamplesMain.lean`).
- `langs/Verilog/samples/` has a Lake package for each sample, with its testbench and the committed module in `generated/`.
- `maint/Verilog/` has the test scripts. `testbench.py` writes the testbenches that `simulate.sh` runs, `synth.sh` runs Yosys, `limits/` has the limits of cells and levels, and `invalid/` has modules that the synthesis checks must reject.

## Conventions

Synthesis reads `ConstantInfo.type` and `ConstantInfo.value?`. The IR has no width of a `BitVec n`, which is a `Nat` at run time, and it has the reference counting of structure updates. The evaluator is a lazy abstract machine on these expressions. It evaluates an argument when an operation or a match needs its value, so types and proofs are never evaluated. For a recursive function it uses the compiler's `_unsafe_rec` definition, whose calls are direct. It unfolds `WellFounded.fix` and recursors by their rules.

The value of a fixed-width integer, a `BitVec`, an enumeration, a `Decidable` and a bounded `Nat` is one node. A value of another inductive type has one alternative for each constructor that it may have, with a condition and the fields. `primitive?` lists the operations that become nodes: those of `Nat` and `BitVec`, the comparisons of the fixed-width integers, and the shifts of the signed ones. Every other function is evaluated from its definition, so `UInt16` shifts reach those of `BitVec 16` with an amount modulo 16. Add a primitive when the definition of a function needs a wider number than its result.

A match on an unknown constructor evaluates every branch and joins the results with multiplexers. The alternatives of a match and local functions are joins: a branch that calls one last records its condition and arguments, and the body is evaluated once with the joined arguments. A sequence of conditions therefore grows linearly. `Nat` operations widen their result to hold every value.

The limits are in the source: `maxWidth` (64 bits for a node that is not constant), `maxNodes`, `maxRecursion` (nested calls of one function, or iterations of a loop), `maxSteps`, and `maxDepth`. A definition that exceeds one is an error with exit code 254, as is any other definition outside the subset, also when `--roots` is absent. `maxDepth` bounds the stack, so raise it only with a test of a deep definition.

The output binds one operation to each wire. Pass operands of the documented width to the functions of `Build`, and give every wire and literal an explicit width. The operands of `/`, `%`, `<` and `>>>` on signed numbers are `wire signed`, and a multiplexer has values of one signedness, because one unsigned operand makes a Verilog expression unsigned. `Build` replaces the divisor by 1 when the result of the operator is not defined: for 0, and for the least number divided by -1.

The output has only `assign` and wire initializers outside the registers of a clocked module, so it has no latch. The registers have a synchronous reset to constants. The initial state is evaluated when the module is generated, because an initial state as an input would need registers with an asynchronous load for an asynchronous reset.

Verilog is a hardware synthesis target like Wasm, not a host language: it is not one of the `BACKENDS` of the root Makefile, it has no embedded blocks, `sync`, `check` and `status`, and it has no `[embed]` table in `leanfran.toml`; `[[generate]]` generates Verilog modules from a Lake package.

Raise `generatorVersion` in `Cli.lean` once between two releases when the generated code changes.

## Checking compiled definitions

`generateModule` checks each root and both the step and initial state of a clocked module. After evaluation succeeds, `Audit.check` walks the reachable definitions and every runtime argument, including unused ones. It rejects eliminators that would read erased proof data. A library module must have an `Init`, `Std` or `Lean` root and its resolved `.olean` must be in the toolchain.

User definitions with `@[extern]` or `@[implemented_by]` fail the check. The audit recognizes the generated `ctorIdx` implementation by its call to `getObjTagNat`. A recursion twin must be a partial definition in the same module, without a source range, external symbol or replacement implementation.

Global and scoped `csimp` entries identify the replaced constants. Lean does not retain local entries, so the audit checks equations between constants for untrusted implementations and proof dependencies.

The audit also follows calls in the compiler's base LCNF declarations, including compiler-generated helpers. A call to a user function outside the kernel definition's dependencies indicates a replacement. Only this check reads LCNF.

## Testing

Run these commands from the repository root.

```sh
make test-verilog
nix develop .#verilog -c make -C langs/Verilog test-generate
```

- `test-diff.sh` runs the modules in Verilator and compares them with Lean's C backend on every input when there are at most 16 bits, and otherwise on edge cases and random inputs. Clocked modules run with resets and idle cycles. `LEANFRAN_RUNS` sets the number of random inputs of each module. The vectors in `maint/Verilog/known.txt` are computed by hand, so they also check the oracle.
- `test-xz.sh` runs Icarus Verilog and requires outputs without `x` and `z` that equal the oracle's.
- `test-synth.sh` synthesizes each module with Yosys to generic gates and for iCE40, and rejects latches and registers with an asynchronous load. It proves that the generic netlist is equivalent to the module, and prints the cells and the longest topological path. It also requires that the modules in `maint/Verilog/invalid/` fail for these reasons.
- `test-reject.sh` checks exit code 254 and the diagnostic for rejected definitions, including replacements and proof erasure. It also checks that generated recursion and constructor indices succeed.
- `test-determinism.sh` compares two runs.

`make -j` runs these scripts at the same time; each one writes to its own directory in `langs/Verilog/test-out/`.

The files in `maint/Verilog/limits/` have the most cells and levels of a module for each synthesis target. A module with a line for `xilinx` is synthesized with `synth_xilinx` too. A line with `skip` leaves out a step that does not end in reasonable time: the equivalence of wide products, of dividers and of long chains of adders such as `isqrt`, and iCE40 netlists of wide dividers. The values of these modules are still compared with Lean by `test-diff.sh` and `test-xz.sh`. A line with `equiv miter` proves all outputs of a combinational module at once with a SAT solver, where Yosys does not prove them one by one. When the generated code or Yosys changes the numbers, check the reason before you change a limit.

Add a definition to `Vectors.lean`, `Dividers.lean` or `Machines.lean` and its line to `OracleMain.lean`; `simulate.sh` fails for a module without vectors. A clocked module also needs its name in `generate.sh` and an initial state with the suffix `Init`. Put a 64-bit division in a module of its own to keep the synthesis short.

`make -C langs/Verilog check-samples` runs the testbenches of the samples, compares the modules with Lean's C backend in both simulators, and synthesizes them for each target within their limits. `check-verify` builds their theorems and compares the committed files in `generated/` with the generator's output.

`docs/verilog-guide.md` shows generated code, simulator output and the report of `synth.sh`. No script compares them, so run its commands in a new directory when one of them changes. Its table of rejected definitions repeats the limits of the source.

## Publishing

The target is part of the leanfran compiler and has no package of its own, so `Release` sets no version for it and `Publish` has no job for it. A release of the compiler distributes it, and its version is that of `Leanfran/Version.lean`.
