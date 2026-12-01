import LeanCljModel.Verified.Sort
import LeanCljEmbed.Verified.Sort.Proofs

open LeanCljEmbed.Verified.Sort

namespace LeanCljModel.Verified.Sort

theorem sortInts.proof.ascending : sortInts.obligation.ascending := by
  intro xs
  simpa [Spec.ascending] using Proofs.sortIntsSorted xs

end LeanCljModel.Verified.Sort
