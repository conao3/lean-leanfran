using System;
using Example;
using Leanfran;

LeanNat total = SumTo.SumToFn(100_000);
if (total != 5_000_050_000) throw new InvalidOperationException($"unexpected total {total}");
Console.WriteLine(total);
