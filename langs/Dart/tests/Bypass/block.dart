import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
abbrev Small := { x : Nat // x < 3 }

structure Interval where
  first : Nat
  last : Nat
  ordered : first ≤ last

inductive Color where
  | red | green

structure Spans where
  items : List Interval
  limit : Small
  byte : UInt8

def spans (x : Spans) : Spans := x
def color (x : Color) : Color := x
''');
