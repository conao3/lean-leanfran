# Verilog development

## Layout

- `langs/Verilog/LeanVerilog/Analyze.lean` maps Lean types to hardware types, their ports and the fields of the run-time objects, and gives the reasons for unsupported types.
- `langs/Verilog/LeanVerilog/Circuit.lean` builds the graph of bit-vector operations. It shares equal nodes and folds constants.
- `langs/Verilog/LeanVerilog/Eval.lean` evaluates Lean IR on that graph. The operations of the fixed-width integers, `Nat` and `BitVec` are nodes; other functions are evaluated from their IR.
- `langs/Verilog/LeanVerilog/EmitVerilog.lean` prints combinational and clocked modules, and `langs/Verilog/LeanVerilog/Cli.lean` holds the command line.
- `langs/Verilog/LeanVerilogTest/` has the test definitions (`Vectors.lean`, `Machines.lean`), the rejected definitions (`Rejected.lean`) and the oracle (`OracleMain.lean`). The test scripts are in `maint/Verilog/`.

## Conventions

A node is a natural number below `2 ^ width`, so an integer, a `BitVec`, an enumeration and a bounded `Nat` have one representation, boxed or not. `Nat` operations widen their result to hold every value. Pass operands of the documented width to the functions of `Build`, and give every wire and literal an explicit width in the output.

A symbolic `case` evaluates every branch and joins the results with multiplexers. A join point and a self tail call are evaluated once for each iteration, with the joined arguments of all jumps, so the circuit grows linearly with the iterations. Constant folding ends loops with constant bounds; the limits in `Eval.lean` reject the others. `isShared` is true, so IR always takes the path that builds a new object.

The output has only `assign` and wire initializers outside the registers of a clocked module, so it has no latch. Guard an operator whose Verilog result can be `x`, such as division by 0. Read `lean.h` before adding an operation: the shift amounts of fixed-width integers are taken modulo the width, while those of `BitVec` are not.

The reset is synchronous because `init_state` is an input: an asynchronous reset would need registers with an asynchronous load. A definition outside the subset is an error with exit code 254, also when `--roots` is absent. Verilog is a hardware synthesis target like Wasm, not a host language: it is not one of the `BACKENDS` of the root Makefile, and it has no embedded blocks, `sync`, `check` and `status`, and `leanfran.toml` has no table for it.

Raise `generatorVersion` in `Cli.lean` once between two releases when the generated code changes.

## Testing

Run these commands from the repository root.

```sh
make test-verilog
nix develop .#verilog -c make -C langs/Verilog test-generate
```

- `test-diff.sh` runs the modules in Verilator and compares them with Lean's C backend on edge cases, all pairs of bytes for the 8-bit operations, random inputs and clocked runs with resets and idle cycles. `LEANFRAN_RUNS` sets the number of random inputs of each module. The vectors in `maint/Verilog/known.txt` are computed by hand, so they also check the oracle.
- `test-xz.sh` runs Icarus Verilog and requires outputs without `x` and `z` that equal the oracle's.
- `test-synth.sh` synthesizes each module with Yosys, rejects latches and registers with an asynchronous load, and prints the cells and the longest topological path. It also requires that the modules in `maint/Verilog/invalid/` fail for these reasons.
- `test-reject.sh` checks the exit code and the reason of each rejected definition, and `test-determinism.sh` compares two runs.

Add a definition to `Vectors.lean` or `Machines.lean` and its line to `OracleMain.lean`; `test-diff.sh` fails for a module without vectors. Icarus Verilog 13.0 computes a wrong quotient for the divisor 1 above 64 bits, so `vectorDivide70` avoids it. Put a 64-bit division in a module of its own to keep the synthesis short.

`make -C langs/Verilog check-samples` simulates and synthesizes the samples. `check-verify` builds their theorems and compares the committed files in `generated/` with the generator's output.

## Publishing

The target is part of the leanfran compiler and has no package of its own, so `Release` sets no version for it and `Publish` has no job for it. A release of the compiler distributes it, and its version is that of `Leanfran/Version.lean`.
