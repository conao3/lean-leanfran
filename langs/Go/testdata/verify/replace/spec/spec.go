package spec

import "github.com/conao3/leanfran-go"

var _ = leanfran.Lean(`
def sumTo (n : UInt8) : UInt64 :=
  if n = 0 then 0 else sumTo (n - 1) + n.toUInt64
termination_by n.toNat
decreasing_by
  rename_i h
  have : n.toNat ≠ 0 := fun e => h (UInt8.toNat_inj.mp e)
  have hn := n.toNat_lt
  simp only [UInt8.toNat_sub, UInt8.reduceToNat]
  omega

def twice (n : UInt8) : UInt64 := sumTo n + sumTo n
def ten : UInt64 := twice 4

structure Pair where
  x : Int64
  y : Int64

@[noinline] def swap (p : Pair) (k : Int64) : Pair := ⟨p.y, k⟩
def swapTwice (p : Pair) (k : Int64) : Pair := swap (swap p k) k

def even (n : UInt8) : Bool := sumTo n % 2 == 0
`)
