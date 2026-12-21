import Foundation
import Leanfran

Leanfran.lean("range_check", #"""
  def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
  theorem includesLower : inRange 10 = true := by decide
  """#)

do {
  let inside = try RangeCheck.inRange(10)
  let outside = try RangeCheck.inRange(21)
  precondition(inside && !outside)
  print("range passed")
} catch let error as StaleError {
  FileHandle.standardError.write(Data("\(error)\n".utf8))
  exit(1)
}
