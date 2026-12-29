# frozen_string_literal: true

require 'leanfran'

RangeCheck = Leanfran.lean('range_check', <<~'LEAN')
  /-- Check whether the closed interval contains x. -/
  def inside (x lo hi : Int) : Bool := lo ≤ x && x ≤ hi
  theorem lower (lo hi : Int) (h : lo ≤ hi) : inside lo lo hi = true := by
    simp [inside, h]
LEAN

raise unless RangeCheck.inside(2, 2, 5)
raise if RangeCheck.inside(6, 2, 5)
