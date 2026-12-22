// The compiler rejects every way around the checks of a constructor. maint/CSharp/test-boundaries.sh
// compares its errors with the comments.
using Leanfran;
using Api = Example.Boundaries;

internal static class Bypass
{
    internal static object With(Api.Small x) => x with { Value = 3 }; // CS0200
    internal static object WithList(Api.Limits x) => x with { FromJson2 = [1, 2, 3] }; // CS0200
    internal static object WithVariant(Api.Tree.Leaf x) => x with { Data = new([]) }; // CS0200
    internal static object Initializer() => new Api.Small(1) { Value = 3 }; // CS0200
    internal static object NoArguments() => new Api.Small(); // CS7036
    internal static void Assignment(Api.Small x) => x.Value = 3; // CS0200
    internal static object Option() => new LeanOption<int>(1); // CS1729
    internal static object Negative() => (LeanNat)(-1); // CS0030
}

internal sealed record Derived : Api.Tree
{
    internal Derived() { } // CS7036
}
