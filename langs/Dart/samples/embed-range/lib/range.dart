import 'package:leanfran/leanfran.dart';

const range = LeanBlock('range', r'''
structure Interval where
  first : Int
  last : Int
  ordered : first ≤ last

def inside (range : Interval) (x : Int) : Bool := range.first ≤ x && x ≤ range.last

theorem inside_first (range : Interval) : inside range range.first = true := by
  simp [inside, range.ordered]

theorem inside_last (range : Interval) : inside range range.last = true := by
  simp [inside, range.ordered]
''');
