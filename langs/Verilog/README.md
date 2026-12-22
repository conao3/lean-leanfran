# Verilog

Generate synthesizable Verilog-2001 modules from Lean functions. The generated files need no runtime.

## Install

Install Lean 4.35.0 with Lake and a [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started) newer than v0.26.0. Any Verilog-2001 tool reads the generated files. In a checkout of this repository, `nix develop .#verilog` provides Lean, Verilator, Icarus Verilog and Yosys, and `lake build leanfran` builds the compiler in `.lake/build/bin`.

## First Lean module

Create a Lake package with this `lakefile.toml`.

```toml
name = "blinker"
defaultTargets = ["Blinker"]

[[lean_lib]]
name = "Blinker"
```

Write the functions in `Blinker.lean`. `average` is a combinational circuit. `step` takes a state and an input, and returns the next state and an output, and `start` is the state after a reset.

```lean
namespace Blinker

def average (a b : UInt8) : UInt8 := ((a.toNat + b.toNat) / 2).toUInt8

theorem average_self (a : UInt8) : average a a = a := by
  simp [average, ← Nat.two_mul]

structure State where
  count : BitVec 4
  lit : Bool

def step (s : State) (enable : Bool) : State × Bool :=
  let next := if !enable then s
    else if s.count == 9 then {count := 0, lit := !s.lit}
    else {s with count := s.count + 1}
  (next, s.lit)

def start : State := {count := 0, lit := false}

end Blinker
```

Lean checks the theorems when Lake builds the package. Then generate both modules.

```sh
lake build
lake env leanfran --lang verilog module generate --module-name Blinker \
  --roots Blinker.average --sequential Blinker.step --init Blinker.start --output-file blinker.v
```

`--roots` names combinational modules. `--sequential` names clocked modules, and `--init` names their initial states in the same order. Without these options, every public definition of the Lean module becomes a combinational module. The namespace of the Lean module is removed from the names, and `--namespace` selects another one.

## Next steps

The [Verilog guide](https://github.com/conao3/lean-leanfran/blob/master/docs/verilog-guide.md) compares a module with a C reference model from the same Lean function, and describes the ports of each type, the timing of clocked modules, the definitions that stop with exit code 254, and the checks with Verilator, Icarus Verilog and Yosys.

The [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Verilog/samples) are an ALU with theorems by `bv_decide`, a traffic light controller and a saturating counter, each with a testbench. [Verilog development](https://github.com/conao3/lean-leanfran/blob/master/docs/verilog-development.md) covers the design of the backend.
