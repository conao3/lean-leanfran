using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Numerics;
using System.Runtime.CompilerServices;
using System.Text;
using System.Text.Json;

namespace Leanfran;

/// <summary>
/// Strict JSON. A value is <c>null</c>, a <c>bool</c>, a <c>string</c>, a <see cref="Number"/>,
/// a list or a dictionary.
/// </summary>
internal static class Json
{
    /// <summary>The token of a number. A <c>double</c> would lose digits and accept <c>1e0</c> as an integer.</summary>
    internal sealed record Number(string Text)
    {
        internal BigInteger? Integer => Text.AsSpan().ContainsAny(".eE") ? null : Json.Integer(Text);
    }

    private const int MaxDepth = 128;
    private const int MaxDigits = 4096;

    internal static BigInteger Integer(string digits) => BigInteger.Parse(digits, CultureInfo.InvariantCulture);

    internal static object? Parse(string text)
    {
        LeanPath path = new("$");
        if (text is null) throw path.Error("expected JSON, found null");
        try
        {
            Utf8JsonReader reader = new(RT.EncodeUtf8(text), new JsonReaderOptions { MaxDepth = MaxDepth });
            reader.Read();
            object? value = Value(ref reader, path);
            reader.Read();
            return value;
        }
        catch (JsonException e)
        {
            throw path.Error($"invalid JSON: {e.Message}");
        }
        catch (EncoderFallbackException)
        {
            throw path.Error("the text has an unpaired surrogate");
        }
    }

    private static object? Value(ref Utf8JsonReader reader, LeanPath path)
    {
        switch (reader.TokenType)
        {
            case JsonTokenType.Null: return null;
            case JsonTokenType.True: return true;
            case JsonTokenType.False: return false;
            case JsonTokenType.String: return Text(ref reader, path);
            case JsonTokenType.Number:
                if (reader.ValueSpan.Length > MaxDigits) throw path.Error("the number is too long");
                return new Number(Encoding.ASCII.GetString(reader.ValueSpan));
            case JsonTokenType.StartArray:
                List<object?> items = [];
                path.Enter(0);
                while (reader.Read() && reader.TokenType != JsonTokenType.EndArray)
                {
                    items.Add(Value(ref reader, path));
                    path.Leave();
                    path.Enter(items.Count);
                }
                path.Leave();
                return items;
            default:
                Dictionary<string, object?> fields = [];
                while (reader.Read() && reader.TokenType != JsonTokenType.EndObject)
                {
                    string name = Text(ref reader, path);
                    path.Enter(name);
                    if (fields.ContainsKey(name)) throw path.Error("duplicate key");
                    reader.Read();
                    fields[name] = Value(ref reader, path);
                    path.Leave();
                }
                return fields;
        }
    }

    private static string Text(ref Utf8JsonReader reader, LeanPath path)
    {
        try
        {
            return reader.GetString()!;
        }
        catch (InvalidOperationException)
        {
            throw path.Error("the string has an unpaired surrogate");
        }
    }

    internal static Dictionary<string, object?> Fields(object? json, LeanPath path, params string[] names)
    {
        if (json is not Dictionary<string, object?> fields) throw path.Error("expected an object");
        foreach (string name in names)
        {
            if (!fields.ContainsKey(name)) throw path.Enter(name).Error("missing field");
        }
        foreach (string name in fields.Keys)
        {
            if (!names.Contains(name)) throw path.Enter(name).Error("unexpected field");
        }
        return fields;
    }

    internal static void WriteString(string text, StringBuilder output)
    {
        output.Append('"');
        foreach (char c in text)
        {
            if (c is '"' or '\\') output.Append('\\').Append(c);
            else if (c < ' ') output.Append(CultureInfo.InvariantCulture, $"\\u{(int)c:x4}");
            else output.Append(c);
        }
        output.Append('"');
    }
}

public enum LeanKind
{
    Record,
    /// <summary>No constructor has fields. The JSON is the name of the constructor.</summary>
    Enumeration,
    /// <summary>The JSON has the keys <c>ctor</c> and <c>fields</c>.</summary>
    Sum,
}

/// <summary>The JSON form of the values of a type.</summary>
public abstract class LeanShape
{
    internal abstract void Write(LeanVal value, StringBuilder output, LeanPath path);

    /// <summary>Checks a JSON value, including the invariants of its type.</summary>
    internal abstract LeanVal Decode(object? json, LeanPath path);

    internal void WriteField(string name, LeanVal value, StringBuilder output, LeanPath path)
    {
        Json.WriteString(name, output);
        output.Append(':');
        path.Enter(name);
        Write(value, output, path);
        path.Leave();
    }

    internal LeanVal DecodeField(string name, Dictionary<string, object?> fields, LeanPath path)
    {
        path.Enter(name);
        LeanVal value = Decode(fields[name], path);
        path.Leave();
        return value;
    }
}

internal sealed class IntegerShape(BigInteger? min, BigInteger? max) : LeanShape
{
    internal BigInteger? Min => min;
    internal BigInteger? Max => max;

    internal LeanVal Box(BigInteger n, LeanPath path) =>
        n < min || n > max ? throw path.Error("out of range") : min is null ? RT.Int(n) : RT.Nat(n);

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path) =>
        output.Append(CultureInfo.InvariantCulture, $"{(min is null ? RT.IntValue(value) : RT.NatValue(value))}");

    internal override LeanVal Decode(object? json, LeanPath path) =>
        Box((json as Json.Number)?.Integer ?? throw path.Error("expected an integer"), path);
}

/// <summary>A fixed-width integer, whose word has zeros above its width.</summary>
internal sealed class WordShape(int bits, bool signed) : LeanShape
{
    internal BigInteger Min => signed ? -(BigInteger.One << (bits - 1)) : 0;
    internal BigInteger Max => Min + (BigInteger.One << bits) - 1;

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path)
    {
        ulong word = value.Scalar << (64 - bits);
        if (signed) output.Append(CultureInfo.InvariantCulture, $"{(long)word >> (64 - bits)}");
        else output.Append(CultureInfo.InvariantCulture, $"{word >> (64 - bits)}");
    }

    internal override LeanVal Decode(object? json, LeanPath path)
    {
        BigInteger n = (json as Json.Number)?.Integer ?? throw path.Error("expected an integer");
        return n < Min || n > Max ? throw path.Error("out of range") : new((ulong)(n & (ulong.MaxValue >> (64 - bits))));
    }
}

internal sealed class BoolShape : LeanShape
{
    internal override void Write(LeanVal value, StringBuilder output, LeanPath path) => output.Append(value.Scalar != 0 ? "true" : "false");

    internal override LeanVal Decode(object? json, LeanPath path) => json is bool b ? LeanVal.Bool(b) : throw path.Error("expected a boolean");
}

internal sealed class StringShape : LeanShape
{
    internal static LeanVal Box(string text, LeanPath path)
    {
        try
        {
            return RT.String(text);
        }
        catch (EncoderFallbackException)
        {
            throw path.Error("the string has an unpaired surrogate");
        }
    }

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path) => Json.WriteString(RT.Text(value), output);

    internal override LeanVal Decode(object? json, LeanPath path) => json is string s ? Box(s, path) : throw path.Error("expected a string");
}

internal sealed class CharShape : LeanShape
{
    internal override void Write(LeanVal value, StringBuilder output, LeanPath path) =>
        Json.WriteString(new Rune((uint)value.Scalar).ToString(), output);

    internal override LeanVal Decode(object? json, LeanPath path) =>
        json is string s && Rune.TryGetRuneAt(s.Length > 0 ? s : "\0\0", 0, out Rune c) && c.Utf16SequenceLength == s.Length
            ? new((ulong)c.Value)
            : throw path.Error("expected a string of one character");
}

internal sealed class FloatShape(bool small) : LeanShape
{
    internal bool Small => small;

    internal static double Double(LeanVal value) => BitConverter.UInt64BitsToDouble(value.Scalar);
    internal static float Single(LeanVal value) => BitConverter.UInt32BitsToSingle((uint)value.Scalar);

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path)
    {
        if (!double.IsFinite(small ? Single(value) : Double(value))) throw path.Error("JSON has no number for a non-finite value");
        if (small) output.Append(CultureInfo.InvariantCulture, $"{Single(value)}");
        else output.Append(CultureInfo.InvariantCulture, $"{Double(value)}");
    }

    internal override LeanVal Decode(object? json, LeanPath path)
    {
        if (json is not Json.Number number) throw path.Error("expected a number");
        // Parsing a double first would round a float twice.
        float single = small ? float.Parse(number.Text, CultureInfo.InvariantCulture) : 0;
        double value = small ? single : double.Parse(number.Text, CultureInfo.InvariantCulture);
        if (!double.IsFinite(value)) throw path.Error("out of range");
        return new(small ? BitConverter.SingleToUInt32Bits(single) : BitConverter.DoubleToUInt64Bits(value));
    }
}

internal sealed class UnitShape : LeanShape
{
    internal override void Write(LeanVal value, StringBuilder output, LeanPath path) => output.Append("null");

    internal override LeanVal Decode(object? json, LeanPath path) => json is null ? default : throw path.Error("expected null");
}

internal sealed class BytesShape : LeanShape
{
    internal override void Write(LeanVal value, StringBuilder output, LeanPath path) =>
        Json.WriteString(Convert.ToBase64String(RT.ByteItems(value)), output);

    internal override LeanVal Decode(object? json, LeanPath path) =>
        LeanBytes.TryBase64(json as string) is { } bytes ? RT.Bytes(bytes.Span) : throw path.Error("expected canonical Base64");
}

internal sealed class SequenceShape(LeanShape item, bool list) : LeanShape
{
    internal LeanShape Item => item;

    internal LeanVal Box<T>(IReadOnlyList<T> xs, Func<T, LeanPath, LeanVal> box, LeanPath path)
    {
        List<LeanVal> values = [];
        foreach (T x in xs)
        {
            path.Enter(values.Count);
            values.Add(box(x, path));
            path.Leave();
        }
        if (!list) return RT.Array([.. values]);
        LeanVal result = default;
        for (int i = values.Count - 1; i >= 0; i--) result = RT.Ctor(1, [values[i], result]);
        return result;
    }

    internal IEnumerable<LeanVal> Items(LeanVal value) => list ? Cells(value) : RT.Items(value).ToArray();

    private static IEnumerable<LeanVal> Cells(LeanVal value)
    {
        for (; value.Obj is not null; value = value.Ctor.Fields[1]) yield return value.Ctor.Fields[0];
    }

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path)
    {
        output.Append('[');
        int i = 0;
        foreach (LeanVal x in Items(value))
        {
            if (i > 0) output.Append(',');
            path.Enter(i++);
            item.Write(x, output, path);
            path.Leave();
        }
        output.Append(']');
    }

    internal override LeanVal Decode(object? json, LeanPath path) =>
        Box(json as List<object?> ?? throw path.Error("expected an array"), item.Decode, path);
}

internal sealed class OptionShape(LeanShape item) : LeanShape
{
    internal LeanShape Item => item;

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path)
    {
        output.Append('{');
        if (RT.Tag(value) != 0) item.WriteField("value", value.Ctor.Fields[0], output, path);
        output.Append('}');
    }

    internal override LeanVal Decode(object? json, LeanPath path) =>
        json is Dictionary<string, object?> { Count: 0 }
            ? default
            : RT.Ctor(1, [item.DecodeField("value", Json.Fields(json, path, "value"), path)]);
}

internal sealed class PairShape(LeanShape fst, LeanShape snd) : LeanShape
{
    internal LeanShape Fst => fst;
    internal LeanShape Snd => snd;

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path)
    {
        output.Append('{');
        fst.WriteField("fst", value.Ctor.Fields[0], output, path);
        output.Append(',');
        snd.WriteField("snd", value.Ctor.Fields[1], output, path);
        output.Append('}');
    }

    internal override LeanVal Decode(object? json, LeanPath path)
    {
        Dictionary<string, object?> fields = Json.Fields(json, path, "fst", "snd");
        return RT.Ctor(0, [fst.DecodeField("fst", fields, path), snd.DecodeField("snd", fields, path)]);
    }
}

internal sealed class ExceptShape(LeanShape error, LeanShape ok) : LeanShape
{
    internal LeanShape Error => error;
    internal LeanShape Ok => ok;

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path)
    {
        output.Append('{');
        if (RT.Tag(value) == 0) error.WriteField("error", value.Ctor.Fields[0], output, path);
        else ok.WriteField("value", value.Ctor.Fields[0], output, path);
        output.Append('}');
    }

    internal override LeanVal Decode(object? json, LeanPath path)
    {
        bool failed = json is Dictionary<string, object?> fields && fields.ContainsKey("error");
        return failed
            ? RT.Ctor(0, [error.DecodeField("error", Json.Fields(json, path, "error"), path)])
            : RT.Ctor(1, [ok.DecodeField("value", Json.Fields(json, path, "value"), path)]);
    }
}

internal sealed class RefinedShape(LeanShape item, LeanProof proof, (string Name, string Value)[] bounds) : LeanShape
{
    internal LeanShape Item => item;
    internal (string Name, string Value)[] Bounds => bounds;

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path) => item.Write(value, output, path);

    internal override LeanVal Decode(object? json, LeanPath path)
    {
        LeanVal value = item.Decode(json, path);
        proof.Check([value], path);
        return value;
    }
}

internal sealed class NamedShape(string name, LeanKind kind, Func<LeanVariant[]> variants) : LeanShape
{
    internal string Name => name;
    internal LeanKind Kind => kind;
    internal LeanVariant[] Variants => variants();

    internal override void Write(LeanVal value, StringBuilder output, LeanPath path)
    {
        RuntimeHelpers.EnsureSufficientExecutionStack();
        LeanVariant variant = LeanVariant.Of(Variants, value);
        if (kind == LeanKind.Enumeration)
        {
            Json.WriteString(variant.Name, output);
            return;
        }
        if (kind == LeanKind.Sum)
        {
            output.Append("{\"ctor\":");
            Json.WriteString(variant.Name, output);
            output.Append(",\"fields\":");
            path.Enter("fields");
        }
        LeanVal[] values = variant.Unpack(value);
        output.Append('{');
        for (int i = 0; i < values.Length; i++)
        {
            if (i > 0) output.Append(',');
            variant.Fields[i].Shape.WriteField(variant.Fields[i].Name, values[i], output, path);
        }
        output.Append('}');
        if (kind == LeanKind.Sum)
        {
            output.Append('}');
            path.Leave();
        }
    }

    internal override LeanVal Decode(object? json, LeanPath path)
    {
        if (kind == LeanKind.Record) return Fields(Variants[0], json, path);
        if (kind == LeanKind.Enumeration) return new(Variant(json, path).Tag);
        Dictionary<string, object?> fields = Json.Fields(json, path, "ctor", "fields");
        path.Enter("ctor");
        LeanVariant variant = Variant(fields["ctor"], path);
        path.Leave();
        path.Enter("fields");
        LeanVal value = Fields(variant, fields["fields"], path);
        path.Leave();
        return value;
    }

    private LeanVariant Variant(object? json, LeanPath path) =>
        Variants.FirstOrDefault(v => json is string s && s == v.Name) ?? throw path.Error("unknown constructor");

    private static LeanVal Fields(LeanVariant variant, object? json, LeanPath path)
    {
        Dictionary<string, object?> fields = Json.Fields(json, path, [.. variant.Fields.Select(f => f.Name)]);
        return variant.Pack([.. variant.Fields.Select(f => f.Shape.DecodeField(f.Name, fields, path))], path);
    }
}
