# Verilog

Generate synthesizable Verilog-2001 modules from Lean functions. The generated files need no runtime.

## Install

Install Lean 4.35.0 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Any Verilog-2001 tool reads the generated files. In a checkout of this repository, `nix develop .#verilog` provides Lean, Verilator, Icarus Verilog and Yosys.

## First Lean module

Create a Lake package with this `lakefile.toml`.

```toml
name = "blinker"
defaultTargets = ["Blinker"]

[[lean_lib]]
name = "Blinker"
```

Write the functions in `Blinker.lean`. `average` is a combinational circuit. `step` takes a state and an input, and returns the next state and an output.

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

end Blinker
```

Lean checks the theorems when Lake builds the package. Then generate both modules.

```sh
lake build
lake env leanfran --lang verilog module generate --module-name Blinker \
  --roots Blinker.average --sequential Blinker.step --output-file blinker.v
```

`--roots` names combinational modules and `--sequential` names clocked modules. Without both options, every public definition of the Lean module becomes a combinational module. The namespace of the Lean module is removed from the names, and `--namespace` selects another one.

## Next steps

The arguments are input ports and the result is `out`. A structure has one port for each field, so `s : State` becomes `s_count` and `s_lit`, and nested fields add their names in the same way.

| Lean type | Ports |
| --- | --- |
| `Bool` | 1 bit |
| `UInt8` to `UInt64`, `Int8` to `Int64` | 8 to 64 bits; signed numbers are in two's complement |
| `BitVec n` | `n` bits, for a constant `n` |
| Enumeration | The number of the constructor in the fewest bits; an input must be the number of a constructor |
| `Option α` | `_valid` and the ports of `α` after `_payload`, which are 0 in the output `none` |
| Structure, product | The ports of each field after its name (`_fst` and `_snd` for a product) |

A clocked module has the ports `clk`, `rst_n`, `init_state`, `valid_in`, those of the input and `out`. The reset is synchronous and active low: a rising edge of `clk` loads `init_state` while `rst_n` is 0. Otherwise the edge stores the next state when `valid_in` is 1. `out` depends combinationally on the current state and input, and has no defined value before the first reset.

Helper functions are inlined, and loops whose bounds are constant are unrolled. Division by 0 and shifts give the results of Lean. A natural number may occur inside a function when its size follows from the widths of the inputs, as in `average`. Other definitions stop with exit code 254 and a reason: unbounded recursion, `Nat` and `Int` ports, arrays, strings, closures, floating point, `IO`, and structures with proofs.

See the [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Verilog/samples) for an ALU and a traffic light controller with their theorems and testbenches, and [Verilog development](https://github.com/conao3/lean-leanfran/blob/master/docs/verilog-development.md) for the design of the backend.
