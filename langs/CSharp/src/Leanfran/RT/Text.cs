using System;
using System.Globalization;
using System.Numerics;
using System.Text;

namespace Leanfran;

public static partial class RT
{
    public static LeanVal String(ReadOnlySpan<byte> utf8) => new(new LeanString(utf8));

    // Encoding.UTF8 would replace an unpaired surrogate with U+FFFD.
    private static readonly UTF8Encoding StrictUtf8 = new(false, throwOnInvalidBytes: true);

    internal static byte[] EncodeUtf8(string text) => StrictUtf8.GetBytes(text);

    public static LeanVal String(string text) => String(EncodeUtf8(text));

    public static Span<byte> Utf8(LeanVal text) => ((LeanString)text.Obj!).Items;

    public static string Text(LeanVal text) => StrictUtf8.GetString(Utf8(text));

    private static bool IsContinuation(byte b) => (b & 0xc0) == 0x80;

    private static bool IsBoundary(ReadOnlySpan<byte> s, LeanVal pos) =>
        pos.Obj is null && (pos.Scalar == (ulong)s.Length || (Index(pos, s.Length) is >= 0 and int i && !IsContinuation(s[i])));

    private static int CharSize(byte lead) => lead < 0x80 ? 1 : lead < 0xe0 ? 2 : lead < 0xf0 ? 3 : 4;

    private static uint CharAt(ReadOnlySpan<byte> s, int i)
    {
        Rune.DecodeFromUtf8(s[i..], out Rune c, out _);
        return (uint)c.Value;
    }

    private static void AppendChar(LeanString o, LeanVal c)
    {
        Rune rune = new((uint)c.Scalar);
        rune.EncodeToUtf8(o.Extend(rune.Utf8SequenceLength));
    }

    /// <summary>MurmurHash64A with the seed 11.</summary>
    private static ulong Hash(ReadOnlySpan<byte> bytes)
    {
        const ulong m = 0xc6a4a7935bd1e995;
        ulong h = 11 ^ ((ulong)bytes.Length * m);
        for (; !bytes.IsEmpty; bytes = bytes[Math.Min(8, bytes.Length)..])
        {
            ulong k = 0;
            for (int i = Math.Min(8, bytes.Length) - 1; i >= 0; i--) k = k << 8 | bytes[i];
            if (bytes.Length >= 8)
            {
                k *= m;
                k = (k ^ k >> 47) * m;
            }
            h = (h ^ k) * m;
        }
        h = (h ^ h >> 47) * m;
        return h ^ h >> 47;
    }

    public static LeanVal lean_string_mk(LeanVal[] a)
    {
        LeanString o = new([]);
        for (LeanVal xs = a[0]; xs.Obj is not null; xs = xs.Ctor.Fields[1]) AppendChar(o, xs.Ctor.Fields[0]);
        Dec(a[0]);
        return new(o);
    }
    public static LeanVal lean_string_data(LeanVal[] a)
    {
        LeanVal list = default;
        Span<byte> s = Utf8(a[0]);
        for (int i = s.Length - 1; i >= 0; i--)
        {
            if (!IsContinuation(s[i])) list = Ctor(1, [new(CharAt(s, i)), list]);
        }
        Dec(a[0]);
        return list;
    }
    public static LeanVal lean_string_push(LeanVal[] a)
    {
        LeanString o = Own<LeanString>(a[0]);
        AppendChar(o, a[1]);
        return new(o);
    }
    public static LeanVal lean_string_append(LeanVal[] a)
    {
        LeanString o = Own<LeanString>(a[0]);
        // Extend can move the buffer, so the source is read after it.
        Span<byte> gap = o.Extend(Utf8(a[1]).Length);
        Utf8(a[1])[..gap.Length].CopyTo(gap);
        return new(o);
    }
    public static LeanVal lean_string_hash(LeanVal[] a) => new(Hash(Utf8(a[0])));
    public static LeanVal lean_string_length(LeanVal[] a)
    {
        ulong length = 0;
        foreach (byte b in Utf8(a[0])) length += IsContinuation(b) ? 0UL : 1UL;
        return new(length);
    }
    public static LeanVal lean_string_utf8_byte_size(LeanVal[] a) => new((ulong)Utf8(a[0]).Length);
    public static LeanVal lean_string_dec_eq(LeanVal[] a) => LeanVal.Bool(Utf8(a[0]).SequenceEqual(Utf8(a[1])));
    private static int CompareRanges(LeanVal[] a) =>
        Utf8(a[0]).Slice((int)a[2].Scalar, (int)a[4].Scalar)
            .SequenceCompareTo(Utf8(a[1]).Slice((int)a[3].Scalar, (int)a[4].Scalar));
    public static LeanVal lean_string_memcmp_lt(LeanVal[] a) => LeanVal.Bool(CompareRanges(a) < 0);
    public static LeanVal lean_string_memcmp_compare(LeanVal[] a) => Ordering(CompareRanges(a));

    // The index of the constructor of Ordering.
    private static LeanVal Ordering(int comparison) => new((ulong)(Math.Sign(comparison) + 1));

    public static LeanVal lean_string_dec_lt(LeanVal[] a) =>
        LeanVal.Bool(Utf8(a[0]).SequenceCompareTo(Utf8(a[1])) < 0);
    public static LeanVal lean_string_compare(LeanVal[] a) =>
        new((ulong)(Math.Sign(Utf8(a[0]).SequenceCompareTo(Utf8(a[1]))) + 1));
    // Arguments: two strings, the start in each and the length. The ranges are in bounds.
    public static LeanVal lean_string_memcmp(LeanVal[] a) =>
        LeanVal.Bool(Utf8(a[0]).Slice((int)a[2].Scalar, (int)a[4].Scalar)
            .SequenceEqual(Utf8(a[1]).Slice((int)a[3].Scalar, (int)a[4].Scalar)));
    public static LeanVal lean_string_to_utf8(LeanVal[] a)
    {
        LeanVal bytes = Bytes(Utf8(a[0]));
        Dec(a[0]);
        return bytes;
    }
    public static LeanVal lean_string_from_utf8_unchecked(LeanVal[] a)
    {
        LeanVal text = String(ByteItems(a[0]));
        Dec(a[0]);
        return text;
    }
    public static LeanVal lean_string_validate_utf8(LeanVal[] a)
    {
        ReadOnlySpan<byte> rest = ByteItems(a[0]);
        while (!rest.IsEmpty)
        {
            if (Rune.DecodeFromUtf8(rest, out _, out int size) != System.Buffers.OperationStatus.Done) return default;
            rest = rest[size..];
        }
        return new(1UL);
    }
    public static LeanVal lean_string_of_usize(LeanVal[] a) =>
        String(a[0].Scalar.ToString(CultureInfo.InvariantCulture));
    public static LeanVal lean_string_mark_linear(LeanVal[] a) => a[0];
    public static LeanVal lean_string_propagate_mark(LeanVal[] a) => a[1];

    // A position outside the string or inside a character reads as the default character.
    public static LeanVal lean_string_utf8_get(LeanVal[] a)
    {
        Span<byte> s = Utf8(a[0]);
        int i = Index(a[1], s.Length);
        return new(i < 0 || IsContinuation(s[i]) ? 'A' : CharAt(s, i));
    }
    public static LeanVal lean_string_utf8_get_fast(LeanVal[] a) => new(CharAt(Utf8(a[0]), (int)a[1].Scalar));
    public static LeanVal lean_string_utf8_get_opt(LeanVal[] a) =>
        IsBoundary(Utf8(a[0]), a[1]) && Index(a[1], Utf8(a[0]).Length) >= 0
            ? Ctor(1, [lean_string_utf8_get(a)])
            : default;
    public static LeanVal lean_string_utf8_get_bang(LeanVal[] a) =>
        lean_string_utf8_get_opt(a).Obj is LeanCtor some
            ? some.Fields[0]
            : throw new LeanPanicException("invalid string position");
    public static LeanVal lean_string_utf8_next(LeanVal[] a)
    {
        Span<byte> s = Utf8(a[0]);
        int i = Index(a[1], s.Length);
        return i < 0 || IsContinuation(s[i]) ? lean_nat_succ([a[1]]) : lean_string_utf8_next_fast(a);
    }
    public static LeanVal lean_string_utf8_next_fast(LeanVal[] a) =>
        new(a[1].Scalar + (ulong)CharSize(Utf8(a[0])[(int)a[1].Scalar]));
    public static LeanVal lean_string_utf8_prev(LeanVal[] a)
    {
        Span<byte> s = Utf8(a[0]);
        if (a[1].Obj is not null || a[1].Scalar > (ulong)s.Length) return lean_nat_pred([a[1]]);
        int i = Math.Max((int)a[1].Scalar - 1, 0);
        while (i > 0 && IsContinuation(s[i])) i--;
        return new((ulong)i);
    }
    public static LeanVal lean_string_utf8_at_end(LeanVal[] a) =>
        LeanVal.Bool(Index(a[1], Utf8(a[0]).Length) < 0);
    public static LeanVal lean_string_is_valid_pos(LeanVal[] a) => LeanVal.Bool(IsBoundary(Utf8(a[0]), a[1]));
    public static LeanVal lean_string_get_byte_fast(LeanVal[] a) => new(Utf8(a[0])[(int)a[1].Scalar]);
    public static LeanVal lean_string_uget_byte_fast(LeanVal[] a) => lean_string_get_byte_fast(a);
    public static LeanVal lean_string_utf8_set(LeanVal[] a)
    {
        Span<byte> s = Utf8(a[0]);
        int i = Index(a[1], s.Length);
        if (i < 0 || IsContinuation(s[i])) return a[0];
        byte[] tail = s[(i + CharSize(s[i]))..].ToArray();
        LeanString o = Own<LeanString>(a[0]);
        o.Truncate(i);
        AppendChar(o, a[2]);
        tail.CopyTo(o.Extend(tail.Length));
        return new(o);
    }
    // A start inside a character gives "". An end inside a character or past the string extends to the end.
    public static LeanVal lean_string_utf8_extract(LeanVal[] a)
    {
        Span<byte> s = Utf8(a[0]);
        int start = Index(a[1], s.Length);
        if (start < 0 || !IsBoundary(s, a[1]) || lean_nat_dec_lt([a[1], a[2]]).Scalar == 0) return String([]);
        return String(s[start..(IsBoundary(s, a[2]) ? (int)a[2].Scalar : s.Length)]);
    }
    public static LeanVal lean_string_utf8_extract_fast(LeanVal[] a) =>
        String(a[1].Scalar < a[2].Scalar ? Utf8(a[0])[(int)a[1].Scalar..(int)a[2].Scalar] : []);

    // A slice has the fields str, startInclusive and endExclusive.
    private static Span<byte> Slice(LeanVal slice)
    {
        LeanVal[] fields = slice.Ctor.Fields;
        return Utf8(fields[0])[(int)fields[1].Scalar..(int)fields[2].Scalar];
    }
    public static LeanVal lean_slice_hash(LeanVal[] a) => new(Hash(Slice(a[0])));
    public static LeanVal lean_slice_dec_lt(LeanVal[] a) =>
        LeanVal.Bool(Slice(a[0]).SequenceCompareTo(Slice(a[1])) < 0);

    /// <summary>
    /// The format <c>%f</c> of C: six exact decimals, with ties to even. .NET rounds ties away from zero.
    /// </summary>
    private static string Decimal(double x)
    {
        if (double.IsNaN(x)) return "NaN";
        if (double.IsInfinity(x)) return x > 0 ? "inf" : "-inf";
        ulong bits = BitConverter.DoubleToUInt64Bits(x);
        int exponent = (int)(bits >> 52 & 0x7ff);
        BigInteger scaled = bits & (1UL << 52) - 1 | (exponent == 0 ? 0 : 1UL << 52);
        int shift = Math.Max(exponent, 1) - 1075;
        scaled *= 1_000_000;
        if (shift >= 0) scaled <<= shift;
        else
        {
            BigInteger unit = BigInteger.One << -shift;
            BigInteger floor = BigInteger.DivRem(scaled, unit, out BigInteger rest);
            int half = (rest << 1).CompareTo(unit);
            scaled = half > 0 || (half == 0 && !floor.IsEven) ? floor + 1 : floor;
        }
        string digits = scaled.ToString("D7", CultureInfo.InvariantCulture);
        return (double.IsNegative(x) ? "-" : "") + digits[..^6] + "." + digits[^6..];
    }
    public static LeanVal lean_float_to_string(LeanVal[] a) => String(Decimal(F64(a[0])));
    public static LeanVal lean_float32_to_string(LeanVal[] a) => String(Decimal(F32(a[0])));
}
