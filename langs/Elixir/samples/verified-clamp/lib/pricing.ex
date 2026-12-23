defmodule Pricing do
  use Leanfran
  use Leanfran.Verify

  lean :facts, ~S"""
  namespace facts
  @[noinline] def clamp (x lo hi : Int) : Int :=
    if x < lo then lo else if x > hi then hi else x
  def percent (x : Int) : Int := clamp x 0 100

  def small (n : Nat) : Bool := n ≤ 1000
  def sumTo : Nat → Nat
    | 0 => 0
    | n + 1 => sumTo n + (n + 1)
  end facts
  """

  model :clamp, params: [x: :int, lo: :int, hi: :int], returns: :int, refines: "facts.clamp"

  def clamp(x, lo, hi) do
    cond do
      x < lo -> lo
      x > hi -> hi
      true -> x
    end
  end

  model :sum_to,
    params: [n: :nat],
    returns: :nat,
    refines: "facts.sumTo",
    requires: "facts.small"

  def sum_to(0), do: 0
  def sum_to(n) when n > 0, do: n + sum_to(n - 1)

  @doc "Calls the Lean function `facts.percent`, whose generated code calls `clamp/3`."
  def percent(x), do: Facts.facts_percent(x)
end
