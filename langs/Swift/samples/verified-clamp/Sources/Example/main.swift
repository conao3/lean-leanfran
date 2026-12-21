import Leanfran

Leanfran.lean("facts", #"""
  @[noinline] def clamp (x lo hi : Int) : Int :=
    if x < lo then lo else if x > hi then hi else x
  def twice (x : Int) := 2 * clamp x 0 100
  """#)

public enum Pricing {
  // leanfran:model refines=facts.clamp
  public static func clamp(_ x: Int, _ lo: Int, _ hi: Int) -> Int {
    if x < lo { return lo }
    if x > hi { return hi }
    return x
  }
}

let value = try Facts.twice(5)
precondition(value == 10)
precondition(LeanfranModelTests.run())
print("verified clamp passed")
