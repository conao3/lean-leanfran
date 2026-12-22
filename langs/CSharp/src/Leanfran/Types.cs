using System;
using System.Collections.Generic;
using System.Globalization;
using System.Numerics;

namespace Leanfran;

/// <summary>The only value of Lean's <c>Unit</c>. Its JSON is <c>null</c>.</summary>
public readonly record struct LeanUnit;

/// <summary>A natural number of any size.</summary>
public readonly record struct LeanNat : IComparable<LeanNat>
{
    private readonly BigInteger value;

    /// <exception cref="ValidationException">The number is negative.</exception>
    public LeanNat(BigInteger value) =>
        this.value = value.Sign >= 0 ? value : throw new ValidationException("$", "expected a natural number");

    public static implicit operator LeanNat(ulong n) => new(n);
    public static explicit operator LeanNat(BigInteger n) => new(n);
    public static implicit operator BigInteger(LeanNat n) => n.value;

    public static bool operator <(LeanNat a, LeanNat b) => a.value < b.value;
    public static bool operator >(LeanNat a, LeanNat b) => a.value > b.value;
    public static bool operator <=(LeanNat a, LeanNat b) => a.value <= b.value;
    public static bool operator >=(LeanNat a, LeanNat b) => a.value >= b.value;

    public int CompareTo(LeanNat other) => value.CompareTo(other.value);
    public override string ToString() => value.ToString(CultureInfo.InvariantCulture);
}

/// <summary>An integer of any size.</summary>
public readonly record struct LeanInt(BigInteger value) : IComparable<LeanInt>
{
    private readonly BigInteger value = value;

    public static implicit operator LeanInt(long n) => new(n);
    public static implicit operator LeanInt(BigInteger n) => new(n);
    public static implicit operator BigInteger(LeanInt n) => n.value;

    public static bool operator <(LeanInt a, LeanInt b) => a.value < b.value;
    public static bool operator >(LeanInt a, LeanInt b) => a.value > b.value;
    public static bool operator <=(LeanInt a, LeanInt b) => a.value <= b.value;
    public static bool operator >=(LeanInt a, LeanInt b) => a.value >= b.value;

    public int CompareTo(LeanInt other) => value.CompareTo(other.value);
    public override string ToString() => value.ToString(CultureInfo.InvariantCulture);
}

/// <summary>An immutable byte sequence, compared by content. Its JSON is standard Base64 with padding.</summary>
public sealed class LeanBytes(ReadOnlySpan<byte> bytes) : IEquatable<LeanBytes>
{
    private readonly byte[] bytes = bytes.ToArray();

    public int Length => bytes.Length;
    public ReadOnlySpan<byte> Span => bytes;
    public byte[] ToArray() => [.. bytes];
    public string ToBase64() => Convert.ToBase64String(bytes);

    /// <exception cref="ValidationException">The text is not the canonical Base64 of any bytes.</exception>
    public static LeanBytes FromBase64(string text) =>
        TryBase64(text) ?? throw new ValidationException("$", "expected canonical Base64");

    // Convert skips white space and ignores the unused bits of the last character, so the result is encoded again.
    internal static LeanBytes? TryBase64(string? text)
    {
        if (text is null) return null;
        byte[] buffer = new byte[text.Length / 4 * 3];
        if (!Convert.TryFromBase64String(text, buffer, out int size)) return null;
        LeanBytes result = new(buffer.AsSpan(0, size));
        return result.ToBase64() == text ? result : null;
    }

    public bool Equals(LeanBytes? other) => other is not null && Span.SequenceEqual(other.Span);
    public override bool Equals(object? obj) => Equals(obj as LeanBytes);
    public static bool operator ==(LeanBytes? a, LeanBytes? b) => a is null ? b is null : a.Equals(b);
    public static bool operator !=(LeanBytes? a, LeanBytes? b) => !(a == b);
    public override int GetHashCode()
    {
        HashCode hash = new();
        hash.AddBytes(bytes);
        return hash.ToHashCode();
    }
    public override string ToString() => ToBase64();
}

/// <summary>An option of any type, for the random tests.</summary>
internal interface ILeanOption
{
    /// <summary>The value, or <c>null</c> for <c>none</c>.</summary>
    object? Boxed { get; }
}

/// <summary>
/// Lean's <c>Option</c>. <c>default</c> is the only <c>none</c>, and options nest without losing a level.
/// Its JSON is <c>{}</c> or <c>{"value":x}</c>.
/// </summary>
public readonly struct LeanOption<T> : IEquatable<LeanOption<T>>, ILeanOption where T : notnull
{
    private readonly T value;

    internal LeanOption(T value) => (HasValue, this.value) = (true, value);

    public static LeanOption<T> None => default;

    public bool HasValue { get; }

    /// <exception cref="InvalidOperationException">The option is <c>none</c>.</exception>
    public T Value => HasValue ? value : throw new InvalidOperationException("the option has no value");

    object? ILeanOption.Boxed => HasValue ? value : null;

    public bool TryGetValue(out T result)
    {
        result = value;
        return HasValue;
    }

    public bool Equals(LeanOption<T> other) =>
        HasValue == other.HasValue && (!HasValue || EqualityComparer<T>.Default.Equals(value, other.value));
    public override bool Equals(object? obj) => obj is LeanOption<T> other && Equals(other);
    public static bool operator ==(LeanOption<T> a, LeanOption<T> b) => a.Equals(b);
    public static bool operator !=(LeanOption<T> a, LeanOption<T> b) => !a.Equals(b);
    public override int GetHashCode() => HasValue ? HashCode.Combine(true, value) : 0;
    public override string ToString() => HasValue ? $"Some({value})" : "None";
}

public static class LeanOption
{
    /// <exception cref="ArgumentNullException">The value is <c>null</c>.</exception>
    public static LeanOption<T> Some<T>(T value) where T : notnull
    {
        ArgumentNullException.ThrowIfNull(value);
        return new(value);
    }
}

/// <summary>Lean's <c>Prod</c>. Its JSON is <c>{"fst":a,"snd":b}</c>.</summary>
public sealed record LeanPair<A, B> where A : notnull where B : notnull
{
    public A Fst { get; }
    public B Snd { get; }

    public LeanPair(A fst, B snd) => (Fst, Snd) = (fst, snd);

    public void Deconstruct(out A fst, out B snd) => (fst, snd) = (Fst, Snd);
}

public static class LeanPair
{
    public static LeanPair<A, B> Of<A, B>(A fst, B snd) where A : notnull where B : notnull => new(fst, snd);
}

/// <summary>Lean's <c>Except</c>. Its JSON is <c>{"error":e}</c> or <c>{"value":a}</c>.</summary>
public abstract record LeanExcept<E, A> where E : notnull where A : notnull
{
    private LeanExcept() { }

    public sealed record Error : LeanExcept<E, A>
    {
        public E Value { get; }
        public Error(E value) => Value = value;
    }

    public sealed record Ok : LeanExcept<E, A>
    {
        public A Value { get; }
        public Ok(A value) => Value = value;
    }
}

/// <summary>A value that Lean would reject. <see cref="Path"/> starts at <c>$</c>, the root of the value.</summary>
public sealed class ValidationException(string path, string message) : Exception(message)
{
    public string Path { get; } = path;

    public override string ToString() => $"{Path}: {base.ToString()}";
}

/// <summary>The error of an <c>IO</c> action, with the message of <c>IO.Error.toString</c>.</summary>
public sealed class LeanIOException(string message) : Exception(message);

/// <summary>Generated code no longer matches the Lean block that it comes from.</summary>
public sealed class StaleException(string message) : Exception(message);
