import LeanVerilogTest.Oracle
import Alu
import Traffic
import Counter

/-! `verilog-samples-oracle <random inputs of each module>` prints the test vectors of the samples. -/

open Oracle

instance : Inhabited Alu.Op := ⟨.add⟩
instance : Wire Alu.Op := enumeration #[.add, .sub, .and, .xor, .shl, .sra]
instance : Result Alu.Result where
  ports x := Wire.ports (x.value, x.flags.zero, x.flags.negative)
instance : Result Traffic.Lamps where
  ports x := Wire.ports (x.red, x.amber, x.green)
instance : Result Counter.State where
  ports x := Wire.ports (x.count, x.saturated)
instance : Wire Counter.Input := via (fun x => (x.step, x.clear)) fun (step, clear) => {step, clear}

def main (args : List String) : IO Unit := do
  let count := (args.head?.bind String.toNat?).getD 1000
  test count "alu" fun (op, a, b) => Alu.alu op a b
  simulate count "controller" Traffic.controller Traffic.start
  simulate count "counter" Counter.counter Counter.start
