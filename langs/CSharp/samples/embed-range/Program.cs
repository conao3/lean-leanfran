using System;
using Leanfran;

Lean.Block("range_check", """
    def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    theorem includesLower : inRange 10 = true := by decide
    """);

if (!RangeCheck.InRange(10) || RangeCheck.InRange(21)) throw new InvalidOperationException("unexpected range");
Console.WriteLine("range passed");
