using System;
using System.Collections;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Numerics;
using System.Text;

namespace Leanfran.Testing;

/// <summary>The form of a value in which the types <c>int</c>, <c>LeanInt</c> and <c>BigInteger</c> have the same numbers.</summary>
internal static class ModelValue
{
    private static string? Integer(object? value) => value switch
    {
        sbyte or short or int or long or byte or ushort or uint or ulong or BigInteger or LeanNat or LeanInt =>
            Convert.ToString(value, CultureInfo.InvariantCulture),
        _ => null,
    };

    /// <summary>The value as <see cref="Leanfran.Json"/> parses it.</summary>
    internal static object? Json(object? value) => value switch
    {
        bool or string => value,
        Rune rune => rune.ToString(),
        double d => new Json.Number(d.ToString("R", CultureInfo.InvariantCulture)),
        float f => new Json.Number(f.ToString("R", CultureInfo.InvariantCulture)),
        ILeanOption option => option.Boxed is { } item ? new Dictionary<string, object?> { ["value"] = Json(item) } : new Dictionary<string, object?>(),
        IEnumerable items => items.Cast<object?>().Select(Json).ToList(),
        _ => Integer(value) is { } digits ? new Json.Number(digits)
            : throw new ArgumentException($"unexpected value of {value?.GetType().Name ?? "null"}"),
    };

    /// <summary>The text that shows and compares a value.</summary>
    internal static string Text(object? value)
    {
        switch (value)
        {
            case bool b: return b ? "true" : "false";
            case string s: return Quote(s);
            case Rune rune: return $"'{rune}'";
            case double d: return Real(d.ToString("R", CultureInfo.InvariantCulture));
            case float f: return Real(f.ToString("R", CultureInfo.InvariantCulture)) + "f";
            case ILeanOption option: return option.Boxed is { } item ? $"Some({Text(item)})" : "None";
            case IEnumerable items: return $"[{string.Join(", ", items.Cast<object?>().Select(Text))}]";
        }
        return Integer(value) ?? value?.ToString() ?? "null";
    }

    private static string Real(string text) => text.All(c => char.IsAsciiDigit(c) || c == '-') ? text + ".0" : text;

    private static string Quote(string text)
    {
        StringBuilder output = new();
        Leanfran.Json.WriteString(text, output);
        return output.ToString();
    }
}
