using System;
using System.Collections.Generic;
using System.Linq;

namespace Leanfran;

/// <summary>What generated code needs to call a proved C# method in place of a Lean definition.</summary>
public static partial class RT
{
    /// <summary>
    /// Whether the build has the <c>CheckForOverflowUnderflow</c> that the proof is about. The generated file has
    /// <paramref name="next"/>, which adds 1, outside of its <c>unchecked</c> code.
    /// </summary>
    public static bool SameContext(Func<int, int> next, bool expected)
    {
        try
        {
            next(int.MaxValue);
            return !expected;
        }
        catch (OverflowException) { return expected; }
    }

    public static B[] HostArray<A, B>(IReadOnlyList<A> xs, Func<A, B> item) => [.. xs.Select(item)];

    public static LeanOption<B> HostOption<A, B>(LeanOption<A> x, Func<A, B> item) where A : notnull where B : notnull =>
        x.HasValue ? new(item(x.Value)) : default;
}
