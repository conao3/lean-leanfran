using System;
using System.Collections;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading;

namespace Leanfran;

/// <summary>An immutable list, compared by content. Every list of a generated type is one.</summary>
internal sealed class LeanList<T>(T[] items) : IReadOnlyList<T>
{
    private readonly T[] items = items;

    public int Count => items.Length;
    public T this[int index] => items[index];
    public IEnumerator<T> GetEnumerator() => ((IEnumerable<T>)items).GetEnumerator();
    IEnumerator IEnumerable.GetEnumerator() => items.GetEnumerator();
    public override bool Equals(object? obj) => obj is LeanList<T> other && items.AsSpan().SequenceEqual(other.items);

    public override int GetHashCode()
    {
        HashCode hash = new();
        foreach (T item in items) hash.Add(item);
        return hash.ToHashCode();
    }
    public override string ToString() => $"[{string.Join(", ", items)}]";
}

/// <summary>The position in a value that is being converted.</summary>
public sealed class LeanPath(string root)
{
    private readonly List<(string? Name, int Index)> steps = [];

    /// <summary>
    /// The value belongs to an object under construction. The values of named types inside it are
    /// immutable and passed their own checks, so only an invariant that reads them converts them.
    /// </summary>
    internal bool Shallow { get; set; }

    internal int Depth => steps.Count;

    internal LeanPath Enter(string name)
    {
        steps.Add((name, 0));
        return this;
    }
    internal void Enter(int index) => steps.Add((null, index));
    internal void Leave() => steps.RemoveAt(steps.Count - 1);

    public LeanVal Field<T>(string name, LeanCodec<T> codec, T value) where T : notnull
    {
        Enter(name);
        LeanVal result = codec.Box(value, this);
        Leave();
        return result;
    }

    internal ValidationException Error(string message) =>
        new(root + string.Concat(steps.Select(s => s.Name is null ? $"[{s.Index}]" : "." + s.Name)), message);
}

/// <summary>Converts between the C# type <typeparamref name="T"/> and Lean values, and checks what enters Lean.</summary>
public sealed class LeanCodec<T>(LeanShape shape, Func<T, LeanPath, LeanVal> box, Func<LeanVal, T> read) where T : notnull
{
    public LeanShape Shape { get; } = shape;

    /// <exception cref="ValidationException">Lean would reject the value.</exception>
    public LeanVal Box(T value, LeanPath path) => value is null ? throw path.Error("expected a value, found null") : box(value, path);

    public LeanVal Box(T value, string path) => Box(value, new LeanPath(path));

    public T Read(LeanVal value) => read(value);

    /// <summary>An argument of a random test, whose C# type can differ from <typeparamref name="T"/>.</summary>
    /// <exception cref="ValidationException">Lean would reject the value.</exception>
    public LeanVal Argument(object? value, string path) => Shape.Decode(Testing.ModelValue.Json(value), new LeanPath(path));

    /// <summary>Checks an object at the end of its constructor.</summary>
    public void Validate(T value) => Box(value, new LeanPath("$") { Shallow = true });

    public string ToJson(T value)
    {
        LeanPath path = new("$");
        StringBuilder output = new();
        Shape.Write(Box(value, path), output, path);
        return output.ToString();
    }

    public T FromJson(string json) => read(Shape.Decode(Json.Parse(json), new LeanPath("$")));

    public string JsonSchema(string target) => new JsonSchema(target).Render(Shape);
}

/// <summary>An invariant that a compiled <c>Decidable</c> instance checks.</summary>
/// <param name="owned">The arguments that <paramref name="decide"/> consumes.</param>
public sealed class LeanProof(string field, string message, Func<LeanVal[], LeanVal> decide, int[] owned)
{
    internal void Check(LeanVal[] args, LeanPath path)
    {
        foreach (int i in owned) RT.Inc(args[i]);
        if (decide(args).Scalar == 0) throw (field.Length == 0 ? path : path.Enter(field)).Error(message);
    }
}

/// <param name="offset">The index of an object, or the byte offset of a scalar of <paramref name="size"/> bytes.</param>
/// <param name="size">0 for an object, and -1 for a value that the constructor does not store.</param>
public sealed class LeanField(string name, LeanShape shape, int offset, int size, params (string Name, string Value)[] bounds)
{
    internal string Name => name;
    internal LeanShape Shape => shape;
    internal int Offset => offset;
    internal int Size => size;
    internal (string Name, string Value)[] Bounds => bounds;
}

/// <summary>The layout of a constructor.</summary>
/// <param name="trivial">The field that represents the whole value, or -1.</param>
public abstract class LeanVariant(string name, ulong tag, int objects, int scalars, int trivial, LeanField[] fields, LeanProof[] proofs)
{
    internal string Name => name;
    internal ulong Tag => tag;
    internal LeanField[] Fields => fields;
    internal bool Proved => proofs.Length > 0;

    internal LeanVal Pack(LeanVal[] values, LeanPath path)
    {
        foreach (LeanProof proof in proofs) proof.Check(values, path);
        if (trivial >= 0) return values[trivial];
        if (objects == 0 && scalars == 0) return new(tag);
        LeanVal result = RT.Ctor(tag, new LeanVal[objects], scalars);
        for (int i = 0; i < fields.Length; i++)
        {
            if (fields[i].Size == 0) result.Ctor.Fields[fields[i].Offset] = values[i];
            if (fields[i].Size > 0) result.Ctor.Store(fields[i].Offset, fields[i].Size, values[i]);
        }
        return result;
    }

    internal LeanVal[] Unpack(LeanVal value)
    {
        LeanVal[] values = new LeanVal[fields.Length];
        if (trivial >= 0) values[trivial] = value;
        else
        {
            for (int i = 0; i < fields.Length; i++)
            {
                if (fields[i].Size == 0) values[i] = value.Ctor.Fields[fields[i].Offset];
                if (fields[i].Size > 0) values[i] = value.Ctor.Load(fields[i].Offset, fields[i].Size);
            }
        }
        return values;
    }

    internal static V Of<V>(V[] variants, LeanVal value) where V : LeanVariant =>
        variants[variants.Length == 1 ? 0 : RT.Tag(value)];
}

/// <summary>A constructor and the sealed class <paramref name="type"/> of its values.</summary>
public sealed class LeanVariant<T>(
    string name, ulong tag, int objects, int scalars, int trivial, LeanField[] fields, LeanProof[] proofs,
    Type type, Func<T, LeanPath, LeanVal[]> box, Func<LeanVal[], T> read)
    : LeanVariant(name, tag, objects, scalars, trivial, fields, proofs) where T : notnull
{
    internal Type Type => type;

    internal LeanVal Box(T value, LeanPath path)
    {
        bool shallow = path.Shallow;
        path.Shallow &= !Proved;
        LeanVal[] values = box(value, path);
        path.Shallow = shallow;
        return Pack(values, path);
    }

    internal T Read(LeanVal value) => read(Unpack(value));
}

public static class LeanCodec
{
    public static readonly LeanCodec<LeanNat> Nat = new(new IntegerShape(0, null), (x, _) => RT.Nat((BigInteger)x), x => (LeanNat)RT.NatValue(x));
    public static readonly LeanCodec<LeanInt> Int = new(new IntegerShape(null, null), (x, _) => RT.Int((BigInteger)x), x => RT.IntValue(x));
    public static readonly LeanCodec<bool> Bool = new(new BoolShape(), (x, _) => LeanVal.Bool(x), x => x.Scalar != 0);
    public static readonly LeanCodec<string> String = new(new StringShape(), StringShape.Box, RT.Text);
    public static readonly LeanCodec<Rune> Char = new(new CharShape(), (x, _) => new((ulong)x.Value), x => new((uint)x.Scalar));
    public static readonly LeanCodec<double> Float = new(new FloatShape(false), (x, _) => new(BitConverter.DoubleToUInt64Bits(x)), FloatShape.Double);
    public static readonly LeanCodec<float> Float32 = new(new FloatShape(true), (x, _) => new(BitConverter.SingleToUInt32Bits(x)), FloatShape.Single);
    public static readonly LeanCodec<LeanUnit> Unit = new(new UnitShape(), (_, _) => default, _ => default);
    public static readonly LeanCodec<LeanBytes> Bytes = new(new BytesShape(), (x, _) => RT.Bytes(x.Span), x => new(RT.ByteItems(x)));

    public static readonly LeanCodec<byte> UInt8 = Word<byte>(8, false, x => x, x => (byte)x);
    public static readonly LeanCodec<ushort> UInt16 = Word<ushort>(16, false, x => x, x => (ushort)x);
    public static readonly LeanCodec<uint> UInt32 = Word<uint>(32, false, x => x, x => (uint)x);
    public static readonly LeanCodec<ulong> UInt64 = Word<ulong>(64, false, x => x, x => x);
    public static readonly LeanCodec<sbyte> Int8 = Word<sbyte>(8, true, x => (byte)x, x => (sbyte)x);
    public static readonly LeanCodec<short> Int16 = Word<short>(16, true, x => (ushort)x, x => (short)x);
    public static readonly LeanCodec<int> Int32 = Word<int>(32, true, x => (uint)x, x => (int)x);
    public static readonly LeanCodec<long> Int64 = Word<long>(64, true, x => (ulong)x, x => (long)x);

    // Generated code assumes that USize has 64 bits.
    public static LeanCodec<nuint> USize => Native(NativeUnsigned);
    public static LeanCodec<nint> ISize => Native(NativeSigned);
    private static readonly LeanCodec<nuint> NativeUnsigned = Word<nuint>(64, false, x => x, x => (nuint)x);
    private static readonly LeanCodec<nint> NativeSigned = Word<nint>(64, true, x => (ulong)x, x => (nint)x);

    private static LeanCodec<T> Native<T>(LeanCodec<T> codec) where T : notnull =>
        Environment.Is64BitProcess ? codec : throw new PlatformNotSupportedException("USize and ISize need a 64-bit process");

    private static LeanCodec<T> Word<T>(int bits, bool signed, Func<T, ulong> box, Func<ulong, T> read) where T : notnull =>
        new(new WordShape(bits, signed), (x, _) => new(box(x)), x => read(x.Scalar));

    /// <summary>The natural numbers below <paramref name="bound"/>.</summary>
    public static LeanCodec<LeanNat> Fin(string bound)
    {
        IntegerShape shape = new(0, Json.Integer(bound) - 1);
        return new(shape, (x, path) => shape.Box(x, path), Nat.Read);
    }

    public static LeanCodec<IReadOnlyList<T>> List<T>(LeanCodec<T> item) where T : notnull => Sequence(item, true);

    public static LeanCodec<IReadOnlyList<T>> Array<T>(LeanCodec<T> item) where T : notnull => Sequence(item, false);

    private static LeanCodec<IReadOnlyList<T>> Sequence<T>(LeanCodec<T> item, bool list) where T : notnull
    {
        SequenceShape shape = new(item.Shape, list);
        return new(shape, (xs, path) => shape.Box(xs, item.Box, path),
            v => new LeanList<T>([.. shape.Items(v).Select(item.Read)]));
    }

    public static LeanCodec<LeanOption<T>> Option<T>(LeanCodec<T> item) where T : notnull => new(
        new OptionShape(item.Shape),
        (x, path) => x.HasValue ? RT.Ctor(1, [path.Field("value", item, x.Value)]) : default,
        v => RT.Tag(v) == 0 ? default : new(item.Read(v.Ctor.Fields[0])));

    public static LeanCodec<LeanPair<A, B>> Pair<A, B>(LeanCodec<A> fst, LeanCodec<B> snd) where A : notnull where B : notnull => new(
        new PairShape(fst.Shape, snd.Shape),
        (x, path) => RT.Ctor(0, [path.Field("fst", fst, x.Fst), path.Field("snd", snd, x.Snd)]),
        v => new(fst.Read(v.Ctor.Fields[0]), snd.Read(v.Ctor.Fields[1])));

    public static LeanCodec<LeanExcept<E, A>> Except<E, A>(LeanCodec<E> error, LeanCodec<A> ok) where E : notnull where A : notnull => new(
        new ExceptShape(error.Shape, ok.Shape),
        (x, path) => x switch
        {
            LeanExcept<E, A>.Error e => RT.Ctor(0, [path.Field("error", error, e.Value)]),
            LeanExcept<E, A>.Ok a => RT.Ctor(1, [path.Field("value", ok, a.Value)]),
            _ => throw path.Error("unknown constructor"),
        },
        v => RT.Tag(v) == 0
            ? new LeanExcept<E, A>.Error(error.Read(v.Ctor.Fields[0]))
            : new LeanExcept<E, A>.Ok(ok.Read(v.Ctor.Fields[0])));

    public static LeanCodec<T> Refined<T>(LeanCodec<T> item, LeanProof proof, params (string Name, string Value)[] bounds) where T : notnull => new(
        new RefinedShape(item.Shape, proof, bounds),
        (x, path) =>
        {
            bool shallow = path.Shallow;
            path.Shallow = false;
            LeanVal value = item.Box(x, path);
            path.Shallow = shallow;
            proof.Check([value], path);
            return value;
        },
        item.Read);

    /// <summary>The variants are built on first use, so that types can refer to each other.</summary>
    public static LeanCodec<T> Named<T>(string name, LeanKind kind, Func<LeanVariant<T>[]> variants) where T : notnull
    {
        Lazy<LeanVariant<T>[]> cases = new(variants, LazyThreadSafetyMode.PublicationOnly);
        return new(
            new NamedShape(name, kind, () => cases.Value),
            (x, path) =>
            {
                RuntimeHelpers.EnsureSufficientExecutionStack();
                LeanVariant<T> variant = System.Array.Find(cases.Value, v => v.Type == x.GetType()) ?? throw path.Error("unknown constructor");
                if (path is { Shallow: true, Depth: > 0 }) return default;
                if (kind == LeanKind.Sum) path.Enter("fields");
                LeanVal value = variant.Box(x, path);
                if (kind == LeanKind.Sum) path.Leave();
                return value;
            },
            v =>
            {
                RuntimeHelpers.EnsureSufficientExecutionStack();
                return LeanVariant.Of(cases.Value, v).Read(v);
            });
    }
}

public static partial class RT
{
    // A constructor copies the lists in its arguments. A LeanList cannot change, and neither can its items.
    public static IReadOnlyList<T> Copy<T>(IReadOnlyList<T> xs) => xs is null or LeanList<T> ? xs! : new LeanList<T>([.. xs]);

    public static IReadOnlyList<T> Copy<T>(IReadOnlyList<T> xs, Func<T, T> item) =>
        xs is null or LeanList<T> ? xs! : new LeanList<T>([.. xs.Select(item)]);

    public static LeanOption<T> Copy<T>(LeanOption<T> x, Func<T, T> item) where T : notnull => x.HasValue ? new(item(x.Value)) : x;

    public static LeanPair<A, B> Copy<A, B>(LeanPair<A, B> x, Func<A, A> fst, Func<B, B> snd) where A : notnull where B : notnull =>
        x is null ? x! : new(fst(x.Fst), snd(x.Snd));

    public static LeanExcept<E, A> Copy<E, A>(LeanExcept<E, A> x, Func<E, E> error, Func<A, A> ok) where E : notnull where A : notnull => x switch
    {
        LeanExcept<E, A>.Error e => new LeanExcept<E, A>.Error(error(e.Value)),
        LeanExcept<E, A>.Ok a => new LeanExcept<E, A>.Ok(ok(a.Value)),
        _ => x,
    };
}
