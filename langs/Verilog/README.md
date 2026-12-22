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

The arguments are input ports and the result is `out`. A structure has one port for each field, so `p : Point` with the fields `x` and `y` becomes `p_x` and `p_y`, and nested fields add their names in the same way.

| Lean type | Ports |
| --- | --- |
| `Bool` | 1 bit |
| `UInt8` to `UInt64`, `Int8` to `Int64` | 8 to 64 bits; signed numbers are in two's complement |
| `BitVec n` | `n` bits, for a constant `n` of at most 64 |
| Enumeration | The number of the constructor in the fewest bits; an input must be the number of a constructor |
| `Option α` | `_valid` and the ports of `α` after `_payload` |
| Other inductive type without recursion | `_tag` with the number of the constructor, and the fields of every constructor after its name, such as `_error_0` and `_ok_0` for `Except` |
| Structure, product | The ports of each field after its name (`_fst` and `_snd` for a product) |
| `Unit`, `BitVec 0`, structure without fields | None |

A field without a name has its number in the constructor. The output ports of a constructor that the result does not have are 0. Two ports with one name, and a port or a module whose name is a reserved word of Verilog, stop the generator.

A clocked module has the input ports `clk`, `rst_n`, `en` and those of the input, and the registers `out` and `valid_out`. All of them change at a rising edge of `clk` only:

| `rst_n` | `en` | State | `out` | `valid_out` |
| --- | --- | --- | --- | --- |
| 0 | 0 or 1 | The constant of `--init` | 0 | 0 |
| 1 | 0 | Unchanged | Unchanged | 0 |
| 1 | 1 | The next state | The output of the step | 1 |

Helper functions are inlined, and a helper on `BitVec n` is specialized to the width of each call. Loops and recursion with constant bounds are unrolled. Division by 0 and shifts give the results of Lean. A number of type `Nat` or `Int` may occur inside a function when its size follows from the widths of the inputs and is at most 64 bits, as in `average`.

Other definitions stop with exit code 254 and a reason: unbounded recursion, a `BitVec` whose width is not constant, `Nat` and `Int` ports, arrays, lists and vectors, strings, functions as ports, floating point, `IO`, `sorry`, and structures with proofs. A variable divisor of more than 16 bits also stops the generator, because a combinational divider is slow and large; `--allow-comb-div` accepts it.

See the [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Verilog/samples) for an ALU with theorems by `bv_decide`, a traffic light controller and a saturating counter with their testbenches, and [Verilog development](https://github.com/conao3/lean-leanfran/blob/master/docs/verilog-development.md) for the design of the backend.
