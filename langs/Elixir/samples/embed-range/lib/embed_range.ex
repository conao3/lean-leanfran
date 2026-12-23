defmodule EmbedRange do
  use Leanfran

  lean :range_check, ~S"""
  def inside (x lo hi : Int) : Bool := lo ≤ x && x ≤ hi
  theorem lower (lo hi : Int) (h : lo ≤ hi) : inside lo lo hi = true := by
    simp [inside, h]
  """

  def main do
    true = RangeCheck.inside(2, 2, 5)
    false = RangeCheck.inside(6, 2, 5)
    IO.puts("2 is inside of 2..5, and 6 is not")
  end
end
