import LeanCljModel.Search.Core

open LeanCljEmbed.Search.Core.Spec

namespace LeanCljModel.Search.Core

theorem sortedMember?_eq (x : Int) (xs : List Int) (h : xs.Pairwise (· ≤ ·)) :
    sortedMember? x xs = xs.contains x := by
  induction xs with
  | nil => simp [sortedMember?]
  | cons y t ih =>
    rw [List.pairwise_cons] at h
    rw [sortedMember?]
    simp
    by_cases hxy : x = y <;> by_cases hlt : x < y <;> simp_all <;> grind

theorem sortedMember?.proof.refines : sortedMember?.obligation.refines := by
  intro x xs h
  simp only [ascending, decide_eq_true_eq] at h
  exact sortedMember?_eq x xs h

end LeanCljModel.Search.Core
