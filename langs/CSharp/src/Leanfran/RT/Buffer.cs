using System;

namespace Leanfran;

/// <summary>A growable sequence whose capacity doubles, so that a push takes amortized constant time.</summary>
public abstract class LeanBuffer<T> : LeanObj
{
    private T[] data = [];

    public int Count { get; private set; }

    public Span<T> Items => data.AsSpan(0, Count);

    /// <summary>Opens a gap of <paramref name="size"/> items at the end and returns it.</summary>
    internal Span<T> Extend(int size)
    {
        int count = checked(Count + size);
        if (count > data.Length)
        {
            Array.Resize(ref data, (int)Math.Min(Math.Max(count, 2L * data.Length), Array.MaxLength));
        }
        Span<T> gap = data.AsSpan(Count, size);
        Count = count;
        return gap;
    }

    internal void Add(T item) => Extend(1)[0] = item;

    internal void Truncate(int count)
    {
        data.AsSpan(count, Count - count).Clear();
        Count = count;
    }
}

public sealed class LeanArray : LeanBuffer<LeanVal>
{
    internal LeanArray(ReadOnlySpan<LeanVal> items) => items.CopyTo(Extend(items.Length));

    internal override ReadOnlySpan<LeanVal> Children => Items;
    internal override void Clear() => Truncate(0);
    internal override LeanObj Copy()
    {
        foreach (LeanVal item in Items) RT.Inc(item);
        return new LeanArray(Items);
    }
}

/// <summary>A string as its valid UTF-8 encoding. A <c>String.Pos</c> is a byte offset.</summary>
public sealed class LeanString : LeanBuffer<byte>
{
    internal LeanString(ReadOnlySpan<byte> utf8) => utf8.CopyTo(Extend(utf8.Length));
    internal override LeanObj Copy() => new LeanString(Items);
}

public sealed class LeanByteArray : LeanBuffer<byte>
{
    internal LeanByteArray(ReadOnlySpan<byte> bytes) => bytes.CopyTo(Extend(bytes.Length));
    internal override LeanObj Copy() => new LeanByteArray(Items);
}

public static partial class RT
{
    public static LeanVal Array(params LeanVal[] items) => new(new LeanArray(items));

    public static LeanVal Bytes(ReadOnlySpan<byte> bytes) => new(new LeanByteArray(bytes));

    public static Span<LeanVal> Items(LeanVal array) => ((LeanArray)array.Obj!).Items;

    public static Span<byte> ByteItems(LeanVal bytes) => ((LeanByteArray)bytes.Obj!).Items;

    /// <summary>Consumes a reference and returns the object itself if it is exclusive, or a copy.</summary>
    private static T Own<T>(LeanVal x) where T : LeanObj
    {
        var o = (T)x.Obj!;
        if (o.Rc == 1) return o;
        var copy = (T)o.Copy();
        Dec(x);
        return copy;
    }

    /// <summary>The index as an <c>int</c>, or -1 when it is not below <paramref name="size"/>.</summary>
    private static int Index(LeanVal i, int size) => i.Obj is null && i.Scalar < (ulong)size ? (int)i.Scalar : -1;

    private static int Clamp(LeanVal i, int size) => i.Obj is null && i.Scalar < (ulong)size ? (int)i.Scalar : size;

    public static LeanVal lean_array_push(LeanVal[] a)
    {
        LeanArray o = Own<LeanArray>(a[0]);
        o.Add(a[1]);
        return new(o);
    }
    public static LeanVal lean_array_pop(LeanVal[] a)
    {
        LeanArray o = Own<LeanArray>(a[0]);
        if (o.Count > 0)
        {
            Dec(o.Items[^1]);
            o.Truncate(o.Count - 1);
        }
        return new(o);
    }
    public static LeanVal lean_array_fset(LeanVal[] a)
    {
        LeanArray o = Own<LeanArray>(a[0]);
        ref LeanVal slot = ref o.Items[(int)a[1].Scalar];
        Dec(slot);
        slot = a[2];
        return new(o);
    }
    public static LeanVal lean_array_uset(LeanVal[] a) => lean_array_fset(a);
    public static LeanVal lean_array_set(LeanVal[] a)
    {
        if (Index(a[1], Items(a[0]).Length) >= 0) return lean_array_fset(a);
        throw new LeanPanicException("index out of bounds");
    }
    public static LeanVal lean_array_fswap(LeanVal[] a)
    {
        LeanArray o = Own<LeanArray>(a[0]);
        (int i, int j) = ((int)a[1].Scalar, (int)a[2].Scalar);
        (o.Items[i], o.Items[j]) = (o.Items[j], o.Items[i]);
        return new(o);
    }
    public static LeanVal lean_array_swap(LeanVal[] a)
    {
        int size = Items(a[0]).Length;
        return Index(a[1], size) < 0 || Index(a[2], size) < 0 ? a[0] : lean_array_fswap(a);
    }
    public static LeanVal lean_array_fget_borrowed(LeanVal[] a) => Items(a[0])[(int)a[1].Scalar];
    public static LeanVal lean_array_fget(LeanVal[] a) => Inc(lean_array_fget_borrowed(a));
    public static LeanVal lean_array_uget_borrowed(LeanVal[] a) => lean_array_fget_borrowed(a);
    public static LeanVal lean_array_uget(LeanVal[] a) => lean_array_fget(a);
    public static LeanVal lean_array_get_borrowed(LeanVal[] a)
    {
        Span<LeanVal> items = Items(a[1]);
        int i = Index(a[2], items.Length);
        return i >= 0 ? items[i] : throw new LeanPanicException("index out of bounds");
    }
    public static LeanVal lean_array_get(LeanVal[] a) => Inc(lean_array_get_borrowed(a));
    public static LeanVal lean_array_size(LeanVal[] a) => new((ulong)Items(a[0]).Length);
    public static LeanVal lean_array_get_size(LeanVal[] a) => lean_array_size(a);
    public static LeanVal lean_array_sz(LeanVal[] a)
    {
        LeanVal size = lean_array_size(a);
        Dec(a[0]);
        return size;
    }
    public static LeanVal lean_array_mk(LeanVal[] a)
    {
        LeanArray o = new([]);
        for (LeanVal xs = a[0]; xs.Obj is not null; xs = xs.Ctor.Fields[1]) o.Add(Inc(xs.Ctor.Fields[0]));
        Dec(a[0]);
        return new(o);
    }
    public static LeanVal lean_array_to_list(LeanVal[] a)
    {
        Span<LeanVal> items = Items(a[0]);
        LeanVal list = default;
        for (int i = items.Length - 1; i >= 0; i--) list = Ctor(1, [Inc(items[i]), list]);
        Dec(a[0]);
        return list;
    }
    public static LeanVal lean_mk_array(LeanVal[] a)
    {
        int size = Size(a[0]);
        LeanArray o = new([]);
        o.Extend(size).Fill(a[1]);
        if (size == 0) Dec(a[1]);
        else Inc(a[1], size - 1);
        return new(o);
    }
    public static LeanVal lean_mk_empty_array(LeanVal[] a) => Array();
    public static LeanVal lean_mk_empty_array_with_capacity(LeanVal[] a) => Array();
    public static LeanVal lean_array_mark_linear(LeanVal[] a) => a[0];
    public static LeanVal lean_array_propagate_mark(LeanVal[] a) => a[1];

    /// <summary>A length that .NET can allocate.</summary>
    private static int Size(LeanVal n) =>
        n.Obj is null && n.Scalar <= (ulong)System.Array.MaxLength ? (int)n.Scalar : throw new OutOfMemoryException();

    // A FloatArray holds the bit patterns of its elements as words.
    public static LeanVal lean_mk_empty_float_array(LeanVal[] a) => Array();
    public static LeanVal lean_float_array_mk(LeanVal[] a) => a[0];
    public static LeanVal lean_float_array_data(LeanVal[] a) => a[0];
    public static LeanVal lean_float_array_size(LeanVal[] a) => lean_array_size(a);
    public static LeanVal lean_float_array_push(LeanVal[] a) => lean_array_push(a);
    public static LeanVal lean_float_array_fget(LeanVal[] a) => lean_array_fget_borrowed(a);
    public static LeanVal lean_float_array_uget(LeanVal[] a) => lean_array_fget_borrowed(a);
    public static LeanVal lean_float_array_get(LeanVal[] a) => lean_array_get_borrowed([default, a[0], a[1]]);
    public static LeanVal lean_float_array_fset(LeanVal[] a) => lean_array_fset(a);
    public static LeanVal lean_float_array_uset(LeanVal[] a) => lean_array_fset(a);
    public static LeanVal lean_float_array_set(LeanVal[] a) => lean_array_set(a);

    public static LeanVal lean_mk_empty_byte_array(LeanVal[] a) => Bytes([]);
    public static LeanVal lean_byte_array_mk(LeanVal[] a)
    {
        LeanByteArray o = new([]);
        foreach (LeanVal item in Items(a[0])) o.Add((byte)item.Scalar);
        Dec(a[0]);
        return new(o);
    }
    public static LeanVal lean_byte_array_data(LeanVal[] a)
    {
        LeanArray o = new([]);
        foreach (byte item in ByteItems(a[0])) o.Add(new(item));
        Dec(a[0]);
        return new(o);
    }
    public static LeanVal lean_byte_array_push(LeanVal[] a)
    {
        LeanByteArray o = Own<LeanByteArray>(a[0]);
        o.Add((byte)a[1].Scalar);
        return new(o);
    }
    public static LeanVal lean_byte_array_size(LeanVal[] a) => new((ulong)ByteItems(a[0]).Length);
    public static LeanVal lean_byte_array_dec_lt(LeanVal[] a) =>
        LeanVal.Bool(ByteItems(a[0]).SequenceCompareTo(ByteItems(a[1])) < 0);
    public static LeanVal lean_byte_array_compare(LeanVal[] a) =>
        Ordering(ByteItems(a[0]).SequenceCompareTo(ByteItems(a[1])));
    public static LeanVal lean_sarray_size(LeanVal[] a) => lean_byte_array_size(a);
    public static LeanVal lean_byte_array_fget(LeanVal[] a) => new(ByteItems(a[0])[(int)a[1].Scalar]);
    public static LeanVal lean_byte_array_uget(LeanVal[] a) => lean_byte_array_fget(a);
    public static LeanVal lean_byte_array_get(LeanVal[] a) =>
        Index(a[1], ByteItems(a[0]).Length) >= 0
            ? lean_byte_array_fget(a)
            : throw new LeanPanicException("index out of bounds");
    public static LeanVal lean_byte_array_fset(LeanVal[] a)
    {
        LeanByteArray o = Own<LeanByteArray>(a[0]);
        o.Items[(int)a[1].Scalar] = (byte)a[2].Scalar;
        return new(o);
    }
    public static LeanVal lean_byte_array_uset(LeanVal[] a) => lean_byte_array_fset(a);
    public static LeanVal lean_byte_array_set(LeanVal[] a) =>
        Index(a[1], ByteItems(a[0]).Length) >= 0
            ? lean_byte_array_fset(a)
            : throw new LeanPanicException("index out of bounds");
    public static LeanVal lean_byte_array_hash(LeanVal[] a) => new(Hash(ByteItems(a[0])));
    public static LeanVal lean_sarray_dec_eq(LeanVal[] a) =>
        LeanVal.Bool(ByteItems(a[0]).SequenceEqual(ByteItems(a[1])));
    public static LeanVal lean_sarray_mark_linear(LeanVal[] a) => a[0];
    public static LeanVal lean_sarray_propagate_mark(LeanVal[] a) => a[1];

    // Arguments: src, srcOff, dest, destOff, len, exact. An offset past the end of dest appends.
    public static LeanVal lean_byte_array_copy_slice(LeanVal[] a)
    {
        int start = Clamp(a[1], ByteItems(a[0]).Length);
        int size = Clamp(a[4], ByteItems(a[0]).Length - start);
        if (size == 0) return a[2];
        // The source can be the destination itself, so read it before the write.
        byte[] slice = ByteItems(a[0]).Slice(start, size).ToArray();
        LeanByteArray o = Own<LeanByteArray>(a[2]);
        int at = Clamp(a[3], o.Count);
        if (at + size > o.Count) o.Extend(at + size - o.Count);
        slice.CopyTo(o.Items[at..]);
        return new(o);
    }
}
