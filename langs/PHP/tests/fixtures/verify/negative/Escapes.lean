import LeanPhpModel.App.Negative

namespace LeanPhpModel.App.Negative

theorem afterOverflow.proof.one : afterOverflow.obligation.one := by
  intro x
  simp only [afterOverflow, Php.add, Php.checked]
  split <;> simp [Php.Ensures, bind, Except.bind, pure, Except.pure, LeanPhpEmbed.App.Calc.isOne]
  omega

theorem afterUndefined.proof.filled : afterUndefined.obligation.filled := by
  intro xs
  cases xs <;> simp [afterUndefined, Php.Ensures, Php.getItem, bind, Except.bind, LeanPhpEmbed.App.Calc.isFilled]

theorem endless.proof.refines : endless.obligation.refines := fun _ => rfl

end LeanPhpModel.App.Negative
