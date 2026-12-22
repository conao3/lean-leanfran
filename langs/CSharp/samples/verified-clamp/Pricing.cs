using System.Numerics;
using Leanfran;

namespace Shop;

public static class Pricing
{
    [LeanModel(Refines = "facts.clamp")]
    public static int Clamp(int x, int lo, int hi)
    {
        if (x < lo) return lo;
        return x > hi ? hi : x;
    }

    [LeanModel(Refines = "facts.sumTo")]
    public static BigInteger SumTo([LeanNatural] BigInteger n) => n * (n + 1) / 2;
}
