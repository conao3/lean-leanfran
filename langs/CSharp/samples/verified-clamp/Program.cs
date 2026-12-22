using System;
using Leanfran;

Lean.Block("facts", """
    @[noinline] def clamp (x lo hi : Int32) : Int32 :=
      if x < lo then lo else if x > hi then hi else x
    def percent (x : Int32) : Int32 := clamp x 0 100
    @[noinline] def sumTo (n : Nat) : Nat := n * (n + 1) / 2
    def triangles (n : Nat) : Nat := sumTo n + sumTo (n + 1)
    """);

if (Facts.Percent(250) != 100 || Facts.Percent(-3) != 0) throw new InvalidOperationException("unexpected clamp");
if (Facts.Triangles(4).ToString() != "25") throw new InvalidOperationException("unexpected sum");
if (!LeanfranModelTests.Run()) throw new InvalidOperationException("a model test failed");
Console.WriteLine("verified clamp passed");
