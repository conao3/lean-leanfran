//! The specs.

leanfran::lean! {
    #[lean(imports = ["Aeneas"])]
    pub mod specs;
    r#"
    open Aeneas Aeneas.Std

    @[noinline] def bigger (a b : Std.U32) : Std.U32 := if a.val ≤ b.val then b else a

    def biggest (a b c : Std.U32) : Std.U32 := bigger (bigger a b) c

    @[noinline, nospecialize] def applied (f : Std.U32 → Std.U32 → Std.U32) (a b : Std.U32) : Std.U32 := f a b

    def bigger_applied (a b : Std.U32) : Std.U32 := applied bigger a b

    def double (x : Std.U32) : Std.U32 := ⟨BitVec.ofNat 32 (x.val * 2)⟩

    def halved (x r : Std.U32) : Bool := decide (r.val ≤ x.val)

    def small (x : Std.U32) : Bool := decide (x.val < 1000)

    def positive (_x r : Std.U32) : Bool := decide (0 < r.val)

    def unchanged (x r : Std.U32) : Bool := r == x

    def all_zero (_v : alloc.vec.Vec Std.U32) (r : alloc.vec.Vec Std.U32) : Bool :=
      r.val.all (·.val == 0)

    @[noinline] def limit : Std.U32 := 100#u32

    def limits (x : Std.U32) : Std.U32 × Std.U32 × Std.U32 := (limit, x, limit)

    @[noinline] def halved_exactly (x : Std.U32) : core.result.Result Std.U32 Std.U32 :=
      if x.val % 2 = 0 then .Ok ⟨BitVec.ofNat 32 (x.val / 2)⟩ else .Err x

    def half_or_same (x : Std.U32) : Std.U32 :=
      match halved_exactly x with
      | .Ok y => y
      | .Err e => e

    /-- Its recursive calls stay calls of the spec in `__leanfran_spec`. -/
    def sum_to (n : Std.U32) : Std.U64 :=
      if n.val = 0 then 0#u64 else
        ⟨(sum_to ⟨BitVec.ofNat 32 (n.val - 1)⟩).bv + BitVec.ofNat 64 n.val⟩
      termination_by n.val
      decreasing_by
        show (BitVec.ofNat 32 (n.val - 1)).toNat < n.val
        rw [BitVec.toNat_ofNat]
        have := Nat.mod_le (n.val - 1) (2 ^ 32)
        omega

    def sum_to_twice (n : Std.U32) : Std.U64 := ⟨(sum_to n).bv + (sum_to n).bv⟩

    /-- Borrows its argument. -/
    @[noinline] def is_empty (v : alloc.vec.Vec Std.U64) : Bool := v.val.isEmpty

    /-- Keeps its argument. -/
    @[noinline] def kept (v : alloc.vec.Vec Std.U64) : alloc.vec.Vec Std.U64 := v

    def kept_twice (v : alloc.vec.Vec Std.U64) : alloc.vec.Vec Std.U64 × Bool × alloc.vec.Vec Std.U64 :=
      (kept v, is_empty v && is_empty (kept v), v)

    def digit (x r : Std.I32) : Bool := decide (r.val = x.val.tmod 10)

    def arr_sum (a : Std.Array Std.U32 3#usize) : Std.U64 := ⟨BitVec.ofNat 64 (a.val.map (·.val)).sum⟩

    def arr_fill (x : Std.U32) : Std.Array Std.U32 3#usize := Std.Array.repeat 3#usize x
    "#
}

leanfran::lean! {
    #[lean(imports = ["Aeneas", "LeanRustGen.Model.leanfran_verify_test.Types"])]
    pub mod counters;
    r#"
    open Aeneas Aeneas.Std leanfran_verify_test

    @[noinline] def reset (c : counter.Counter) : counter.Counter := { c with count := 0#u32 }

    def reset_and_kept (c : counter.Counter) : counter.Counter × counter.Counter := (reset c, c)

    @[noinline] def taken (c : counter.Counter) : Std.U32 × counter.Counter := (c.count, { c with count := 0#u32 })

    def taken_twice (c : counter.Counter) : Std.U32 × Std.U32 :=
      let (a, c) := taken c
      (a, (taken c).1)
    "#
}

leanfran::lean! {
    #[lean(imports = ["Aeneas", "LeanRustGen.Extern.leanfran_verify_test.effects"])]
    pub mod calls;
    r#"
    open Aeneas Aeneas.Std

    /-- Runs the Rust function `guarded`: `false` when it panics. -/
    def runs (x : Std.U32) : Bool :=
      match (leanfran_verify_test.effects.guarded.rs x).match with
      | .ok _ => true
      | _ => false
    "#
}

leanfran::lean! {
    #[lean(imports = ["Aeneas"])]
    pub mod generic_specs;
    r#"
    open Aeneas Aeneas.Std

    def max_ge {α : Type} [LinearOrder α] (a b r : α) : Bool := decide (a ≤ r ∧ b ≤ r)

    rust_instances max_ge [Std.U32, Std.I64]

    def larger {α : Type} [LinearOrder α] (a b : α) : α := max a b

    rust_instances larger [Std.U32, Std.I64]
    "#
}

leanfran::lean! {
    #[lean(imports = ["Aeneas", "LeanRustGen.Model.leanfran_verify_test.Types"])]
    pub mod pairs;
    r#"
    open Aeneas Aeneas.Std leanfran_verify_test

    def swapped (p : generic.Pair Std.U32) : generic.Pair Std.U32 := ⟨p.b, p.a⟩
    "#
}
