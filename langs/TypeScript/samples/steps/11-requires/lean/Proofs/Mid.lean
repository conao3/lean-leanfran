import LeanTsModel.mid

namespace LeanTsModel.mid

theorem midpoint.proof.between : midpoint.obligation.between := by
  intro lo hi hlo hhi h
  simp only [LeanTsEmbed.mid.spec.ordered, Bool.and_eq_true, decide_eq_true_eq] at h
  have hd : Ts.Safe (hi - lo) := by rw [Ts.safe_iff]; omega
  have hm : midpoint lo hi = Except.ok (lo + (hi - lo).fdiv 2) := by
    simp [midpoint, Ts.safe_ok hd, Ts.floorDiv]
    rfl
  rw [hm, Ts.holds_ok]
  intro _
  simp only [LeanTsEmbed.mid.spec.between, Bool.and_eq_true, decide_eq_true_eq]
  rw [Int.fdiv_eq_ediv]
  simp
  omega

end LeanTsModel.mid
