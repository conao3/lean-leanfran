using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Text;

namespace Leanfran.Testing;

/// <summary>A generator whose sequence depends only on the seed.</summary>
public sealed class ModelRandom(ulong seed)
{
    private ulong state = seed;

    /// <summary>SplitMix64.</summary>
    public ulong Next()
    {
        unchecked
        {
            ulong z = state += 0x9E3779B97F4A7C15;
            z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9;
            z = (z ^ (z >> 27)) * 0x94D049BB133111EB;
            return z ^ (z >> 31);
        }
    }

    internal int Below(int bound) => (int)(Next() % (ulong)bound);
}

/// <summary>The inputs of one parameter: the boundary values first, then random ones.</summary>
public sealed class Sampler<T>(Func<long, ModelRandom, T> sample, Func<T, IEnumerable<T>> shrink)
{
    internal T Sample(long run, ModelRandom random) => sample(run, random);

    /// <summary>The simpler values to try in place of a failing one, in a fixed order.</summary>
    internal IEnumerable<T> Shrink(T value) => shrink(value);
}

public static class Sampler
{
    public static readonly Sampler<sbyte> Int8 = Word(sbyte.MinValue, sbyte.MaxValue, n => (sbyte)n, n => n);
    public static readonly Sampler<short> Int16 = Word(short.MinValue, short.MaxValue, n => (short)n, n => n);
    public static readonly Sampler<int> Int32 = Word(int.MinValue, int.MaxValue, n => (int)n, n => n);
    public static readonly Sampler<long> Int64 = Word(long.MinValue, long.MaxValue, n => (long)n, n => n);
    public static readonly Sampler<byte> UInt8 = Word(0, byte.MaxValue, n => (byte)n, n => n);
    public static readonly Sampler<ushort> UInt16 = Word(0, ushort.MaxValue, n => (ushort)n, n => n);
    public static readonly Sampler<uint> UInt32 = Word(0, uint.MaxValue, n => (uint)n, n => n);
    public static readonly Sampler<ulong> UInt64 = Word(0, ulong.MaxValue, n => (ulong)n, n => n);

    private static readonly BigInteger Wide = System.Numerics.BigInteger.One << 64;
    public static readonly Sampler<BigInteger> BigInteger = Word(-Wide, Wide, n => n, n => n);
    public static readonly Sampler<LeanInt> Int = Word(-Wide, Wide, n => new LeanInt(n), n => n);
    public static readonly Sampler<LeanNat> Nat = Word(0, Wide, n => new LeanNat(n), n => n);

    public static readonly Sampler<bool> Bool = new((run, random) => run < 2 ? run == 1 : random.Next() >> 63 == 1, x => x ? [false] : []);

    private static readonly double[] Reals = [0, 1, -1, 0.5, double.MaxValue, double.Epsilon, -0.0];
    public static readonly Sampler<double> Float = new(
        (run, random) => run < Reals.Length ? Reals[run] : (long)random.Next() / 1024.0,
        x => x == 0 ? [] : [0, .. Math.Truncate(x) is var whole && whole != x ? [whole] : System.Array.Empty<double>()]);
    private static readonly float[] Singles = [0, 1, -1, 0.5f, float.MaxValue, float.Epsilon, -0.0f];
    public static readonly Sampler<float> Float32 = new(
        (run, random) => run < Singles.Length ? Singles[run] : (int)random.Next() / 1024f,
        x => x == 0 ? [] : [0, .. MathF.Truncate(x) is var whole && whole != x ? [whole] : System.Array.Empty<float>()]);

    private static readonly Rune[] Runes = [new('a'), new(0), new('"'), new(0xE9), new(0xFFFF), new(0x1F600), new(0x10FFFF)];
    public static readonly Sampler<Rune> Char = new(
        (run, random) => run < Runes.Length ? Runes[run]
            : Rune.TryCreate((uint)random.Below(random.Next() % 2 == 0 ? 0x80 : 0x110000), out Rune rune) ? rune : Runes[0],
        x => x == Runes[0] ? [] : [Runes[0]]);

    private static readonly string[] Texts = ["", "a", "😀", "e\u0301", "\0\"\\"];
    public static readonly Sampler<string> String = new(
        (run, random) => run < Texts.Length ? Texts[run]
            : string.Concat(Enumerable.Range(0, random.Below(12)).Select(_ => Char.Sample(random.Below(20), random))),
        x => Shorter(x.EnumerateRunes().ToArray(), Char).Select(runes => string.Concat(runes)));

    public static Sampler<T[]> Array<T>(Sampler<T> item) => new(
        (run, random) =>
        {
            T[] items = new T[run < 2 ? run : random.Below(12)];
            for (int i = 0; i < items.Length; i++) items[i] = item.Sample(run < 20 ? run + i : random.Below(40), random);
            return items;
        },
        x => Shorter(x, item));

    public static Sampler<IReadOnlyList<T>> List<T>(Sampler<T> item)
    {
        Sampler<T[]> array = Array(item);
        return new((run, random) => array.Sample(run, random), x => array.Shrink([.. x]));
    }

    public static Sampler<LeanOption<T>> Option<T>(Sampler<T> item) where T : notnull => new(
        (run, random) => run == 0 || run > 8 && random.Next() % 4 == 0 ? default : LeanOption.Some(item.Sample(run - 1, random)),
        x => x.HasValue ? [default, .. item.Shrink(x.Value).Select(LeanOption.Some)] : []);

    /// <summary>The values of a number that are natural.</summary>
    public static Sampler<T> Natural<T>(Sampler<T> item) where T : INumber<T> => new(
        (run, random) =>
        {
            T value = item.Sample(run, random);
            return T.IsNegative(value) ? -(value + T.One) : value;
        },
        x => item.Shrink(x).Where(y => !T.IsNegative(y)));

    private static Sampler<T> Word<T>(BigInteger min, BigInteger max, Func<BigInteger, T> create, Func<T, BigInteger> read)
    {
        BigInteger[] edges = [.. ((BigInteger[])[0, 1, -1, min, max, min + 1, max - 1, 2, 255, 256]).Where(n => n >= min && n <= max)];
        BigInteger size = max - min + 1;
        return new(
            (run, random) =>
            {
                if (run < edges.Length) return create(edges[run]);
                // Half of the numbers are small, so that they meet the usual conditions.
                if (random.Next() % 2 == 0) return create(System.Numerics.BigInteger.Max(min, System.Numerics.BigInteger.Min(max, random.Below(401) - (min < 0 ? 200 : 0))));
                return create(min + (((BigInteger)random.Next() << 64) + random.Next()) % size);
            },
            x => Smaller(read(x)).Select(create));
    }

    /// <summary>0, then numbers that come closer to <paramref name="n"/> by half of the distance.</summary>
    private static IEnumerable<BigInteger> Smaller(BigInteger n)
    {
        if (n.IsZero) yield break;
        yield return 0;
        for (BigInteger delta = n / 2; !delta.IsZero; delta /= 2)
        {
            yield return n - delta;
            // A condition such as an even number can reject every one of the steps above.
            if (System.Numerics.BigInteger.Abs(delta) > 1) yield return n - delta + n.Sign;
        }
    }

    private static IEnumerable<T[]> Shorter<T>(T[] items, Sampler<T> item)
    {
        if (items.Length == 0) yield break;
        yield return [];
        if (items.Length > 3) yield return items[..(items.Length / 2)];
        for (int i = 0; i < items.Length; i++) yield return [.. items[..i], .. items[(i + 1)..]];
        for (int i = 0; i < items.Length; i++)
            foreach (T smaller in item.Shrink(items[i])) yield return [.. items[..i], smaller, .. items[(i + 1)..]];
    }
}
