import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
@[noinline] def clamp (x lo hi : Int64) : Int64 :=
  if x < lo then lo else if x > hi then hi else x

def percent (x : Int64) : Int64 := clamp x 0 100

def ordered (_ lo hi : Int64) : Bool := lo ≤ hi

def inside (_ lo hi r : Int64) : Bool := lo ≤ r && r ≤ hi

@[noinline] def sumTo (n : Nat) : Nat := n * (n + 1) / 2

def triangles (n : Nat) : Nat := sumTo n + sumTo (n + 1)
''');

@LeanModel(refines: 'facts.clamp')
int clamp(int x, int lo, int hi) {
  if (x < lo) return lo;
  return x > hi ? hi : x;
}

@LeanModel(requires: 'facts.ordered')
@LeanEnsure('inside', 'facts.inside')
int limit(int x, int lo, int hi) {
  var result = x;
  if (result < lo) result = lo;
  if (result > hi) result = hi;
  return result;
}

@LeanModel(refines: 'facts.sumTo')
@leanNat
BigInt sumTo(@leanNat BigInt n) => n * (n + BigInt.one) ~/ BigInt.two;
