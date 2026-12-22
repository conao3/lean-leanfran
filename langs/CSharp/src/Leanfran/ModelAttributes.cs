using System;

namespace Leanfran;

/// <summary>
/// Marks a public static method that <c>leanfran --lang csharp check</c> translates to Lean. A reference is the name of
/// a Lean block, as a path relative to the directory of the file, then a dot and the name of the Lean definition.
/// </summary>
[AttributeUsage(AttributeTargets.Method, Inherited = false)]
public sealed class LeanModelAttribute : Attribute
{
    /// <summary>The Lean function that the method computes.</summary>
    public string? Refines { get; set; }

    /// <summary>The Lean predicate that the arguments satisfy.</summary>
    public string? Requires { get; set; }
}

/// <summary>A Lean predicate of the arguments and the result of a <see cref="LeanModelAttribute"/> method.</summary>
/// <param name="label">A lowercase letter, then letters, digits and underscores.</param>
/// <param name="predicate">A reference like those of <see cref="LeanModelAttribute"/>.</param>
[AttributeUsage(AttributeTargets.Method, Inherited = false, AllowMultiple = true)]
public sealed class LeanEnsureAttribute(string label, string predicate) : Attribute
{
    public string Label { get; } = label;

    public string Predicate { get; } = predicate;
}

/// <summary>
/// The integer parameter of a <see cref="LeanModelAttribute"/> method is a <c>Nat</c> in Lean. Generated code calls the
/// method for the numbers that its type can hold, and the Lean definition for others.
/// </summary>
[AttributeUsage(AttributeTargets.Parameter, Inherited = false)]
public sealed class LeanNaturalAttribute : Attribute;

/// <summary>Like <see cref="LeanNaturalAttribute"/>, for an <c>Int</c> in Lean.</summary>
[AttributeUsage(AttributeTargets.Parameter, Inherited = false)]
public sealed class LeanIntegerAttribute : Attribute;
