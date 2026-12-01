//! Code that calls a block that imports the model of the crate.

pub mod report;

/// A counter that stops at `max`.
#[derive(Clone, Debug, PartialEq, Eq, leanfran::Model)]
pub struct Counter {
    pub count: u32,
    pub max: u32,
}

pub mod spec {
    leanfran::lean! {
        #[lean(imports = ["Aeneas", "LeanRustGen.Model.late.Types"])]
        pub mod counter;
        r#"
        open Aeneas Aeneas.Std late

        structure Report where
          left : UInt32
          full : Bool

        inductive Level where
          | low
          | high

        def left (c : Counter) : Std.U32 := ⟨c.max.bv - c.count.bv⟩

        def bounded (c : Counter) (r : Std.U32) : Bool := decide (r.val ≤ c.max.val)

        def report (c : Counter) : Report := ⟨c.max.val.toUInt32 - c.count.val.toUInt32, c.max == c.count⟩

        def level (c : Counter) : Level := if c.count.val < 10 then .low else .high
        "#
    }
}

/// The room of the counter, with a spec of the block.
#[leanfran::model(ensures(bounded = spec::counter::bounded))]
pub fn room(c: &Counter) -> u32 {
    if c.max >= c.count {
        c.max - c.count
    } else {
        0
    }
}

/// The room in the Lean specification.
pub fn room_of_spec(c: &Counter) -> u32 {
    spec::counter::left(c.clone())
}
