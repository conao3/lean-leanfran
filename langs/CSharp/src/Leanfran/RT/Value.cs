using System;
using System.Collections.Generic;
using System.Runtime.CompilerServices;
using System.Threading;

namespace Leanfran;

/// <summary>
/// A Lean value: a word, or a reference to a heap object. Scalars and constructors without
/// fields are words and allocate nothing.
/// </summary>
public readonly struct LeanVal
{
    public readonly LeanObj? Obj;
    public readonly ulong Scalar;

    public LeanVal(ulong scalar) => Scalar = scalar;

    public LeanVal(LeanObj obj) => Obj = obj;

    public LeanCtor Ctor => (LeanCtor)Obj!;

    internal static LeanVal Bool(bool b) => new(b ? 1UL : 0UL);
}

/// <summary>
/// A heap object. The garbage collector owns the memory; <see cref="Rc"/> is Lean's reference
/// count, which decides when an object can be updated in place. An object with count 0 is
/// persistent: its graph is immutable. Counts are not atomic, so an object with another count stays
/// in the call that made it, and only persistent graphs cross calls and threads.
/// </summary>
public abstract class LeanObj
{
    public int Rc { get; internal set; } = 1;

    /// <summary>The values that this object owns.</summary>
    internal virtual ReadOnlySpan<LeanVal> Children => default;

    /// <summary>Drops the owned values, whose counts the caller has released.</summary>
    internal virtual void Clear() { }

    /// <summary>An exclusive copy, which owns its children.</summary>
    internal virtual LeanObj Copy() => throw new InvalidOperationException($"{GetType().Name} is immutable");
}

public sealed class LeanCtor : LeanObj
{
    public ulong Tag;
    public LeanVal[] Fields = [];
    private byte[] scalars = [];

    internal void Init(ulong tag, LeanVal[] fields, int scalarSize)
    {
        Tag = tag;
        Fields = fields;
        if (scalars.Length == scalarSize) Array.Clear(scalars);
        else scalars = scalarSize == 0 ? [] : new byte[scalarSize];
    }

    // Offsets count from the first field, and each field takes 8 bytes.
    public LeanVal Load(int offset, int size)
    {
        ulong bits = 0;
        int start = offset - 8 * Fields.Length;
        for (int i = size - 1; i >= 0; i--) bits = bits << 8 | scalars[start + i];
        return new(bits);
    }

    public void Store(int offset, int size, LeanVal value)
    {
        int start = offset - 8 * Fields.Length;
        for (int i = 0; i < size; i++) scalars[start + i] = (byte)(value.Scalar >> 8 * i);
    }

    internal override ReadOnlySpan<LeanVal> Children => Fields;
    internal override void Clear() => Fields = [];
}

internal sealed class LeanClosure(Entry target, int arity, LeanVal[] captured) : LeanObj
{
    internal readonly Entry Target = target;
    internal readonly int Arity = arity;
    internal LeanVal[] Captured = captured;
    internal override ReadOnlySpan<LeanVal> Children => Captured;
    internal override void Clear() => Captured = [];
}

/// <summary>A mutable cell. Tasks share a persistent cell, whose contents are persistent too.</summary>
internal sealed class LeanRef(LeanVal value) : LeanObj
{
    private LeanVal value = value;
    private bool taken;

    internal LeanVal Get()
    {
        lock (this)
        {
            Await();
            return RT.Inc(value);
        }
    }

    /// <summary>Leaves the cell empty until the next <see cref="Put"/>, for which other threads wait.</summary>
    internal LeanVal Take()
    {
        lock (this)
        {
            Await();
            taken = true;
            return Exchange(default);
        }
    }

    internal LeanVal Swap(LeanVal next)
    {
        lock (this)
        {
            Await();
            return Exchange(next);
        }
    }

    internal LeanVal Put(LeanVal next)
    {
        lock (this)
        {
            taken = false;
            Monitor.PulseAll(this);
            return Exchange(next);
        }
    }

    private void Await()
    {
        while (taken && Rc == 0) Monitor.Wait(this);
    }

    private LeanVal Exchange(LeanVal next)
    {
        LeanVal old = value;
        value = Rc == 0 ? RT.Persistent(next) : next;
        return old;
    }

    internal override ReadOnlySpan<LeanVal> Children => new(in value);
    internal override void Clear() => value = default;
}

/// <summary>A thunk holds its closure until the first read, and the result after it.</summary>
internal sealed class LeanThunk(LeanVal content, bool forced) : LeanObj
{
    private LeanVal content = content;
    private volatile bool forced = forced;

    internal LeanVal Force()
    {
        if (forced) return content;
        // Threads share a persistent thunk, and its result joins the persistent graph.
        lock (this)
        {
            if (forced) return content;
            LeanVal result = RT.Apply(content, [default]);
            content = Rc == 0 ? RT.Persistent(result) : result;
            forced = true;
            return content;
        }
    }

    internal override ReadOnlySpan<LeanVal> Children => new(in content);
    internal override void Clear() => content = default;
}

public delegate TailCall Entry(LeanVal[] args);

/// <summary>
/// The result of one step of a function: a value, or the call that replaces the function's own
/// frame. <see cref="RT.Run"/> loops over the steps and keeps all of its state in locals.
/// </summary>
public readonly struct TailCall
{
    internal readonly LeanVal Value;
    internal readonly Entry? Target;
    internal readonly LeanVal[] Args;
    internal readonly LeanVal[] Borrowed;

    private TailCall(LeanVal value, Entry? target, LeanVal[] args, LeanVal[] borrowed) =>
        (Value, Target, Args, Borrowed) = (value, target, args, borrowed);

    public static TailCall Return(LeanVal value) => new(value, null, [], []);

    /// <summary>Calls <paramref name="target"/> and releases <paramref name="borrowed"/> after it.</summary>
    public static TailCall Next(Entry target, LeanVal[] args, LeanVal[] borrowed) =>
        new(default, target, args, borrowed);
}

/// <summary>The error of an <c>EIO</c> action.</summary>
public sealed class LeanException(LeanVal payload) : Exception("Lean action failed")
{
    public LeanVal Payload { get; } = payload;
}

/// <summary>Lean code reached a panic, a <c>sorry</c> or an unreachable branch.</summary>
public sealed class LeanPanicException(string message) : Exception(message);

public static partial class RT
{
    public static LeanPanicException Unreachable => new("unreachable code has been reached");

    public static ulong Tag(LeanVal x) => x.Obj is null ? x.Scalar : x.Ctor.Tag;
    public static LeanVal lean_obj_tag_nat(LeanVal[] a) => new(Tag(a[0]));

    public static LeanVal Shared(LeanVal x) => LeanVal.Bool(x.Obj?.Rc != 1);

    public static LeanVal Inc(LeanVal x, int n = 1)
    {
        if (x.Obj is { Rc: not 0 } o) o.Rc += n;
        return x;
    }

    public static void Dec(LeanVal x, int n = 1)
    {
        if (x.Obj is not { Rc: not 0 } root || (root.Rc -= n) != 0) return;
        Stack<LeanObj>? pending = null;
        LeanObj? o = root;
        do
        {
            foreach (LeanVal child in o.Children)
            {
                if (child.Obj is { Rc: not 0 } c && --c.Rc == 0) (pending ??= new()).Push(c);
            }
            o.Clear();
        } while (pending is not null && pending.TryPop(out o));
    }

    public static LeanVal Persistent(LeanVal x)
    {
        if (x.Obj is not { Rc: not 0 }) return x;
        Stack<LeanObj> pending = new([x.Obj]);
        while (pending.TryPop(out LeanObj? o))
        {
            if (o.Rc == 0) continue;
            o.Rc = 0;
            foreach (LeanVal child in o.Children)
            {
                if (child.Obj is { Rc: not 0 } c) pending.Push(c);
            }
        }
        return x;
    }

    public static LeanVal Ctor(ulong tag, LeanVal[] fields, int scalarSize = 0) =>
        Reuse(default, tag, fields, scalarSize);

    /// <summary>Releases the fields of an exclusive object and returns it as the token of a reuse.</summary>
    public static LeanVal Reset(LeanVal x, int n)
    {
        if (x.Obj is not LeanCtor { Rc: 1 } o)
        {
            Dec(x);
            return default;
        }
        foreach (LeanVal field in o.Fields.AsSpan(0, n)) Dec(field);
        o.Clear();
        return x;
    }

    public static LeanVal Reuse(LeanVal token, ulong tag, LeanVal[] fields, int scalarSize = 0)
    {
        LeanCtor o = token.Obj is null ? new() : token.Ctor;
        o.Init(tag, fields, scalarSize);
        return new(o);
    }

    public static LeanVal Closure(Entry target, int arity, LeanVal[] captured) =>
        new(new LeanClosure(target, arity, captured));

    public static LeanVal Run(TailCall step)
    {
        Stack<LeanVal>? borrowed = null;
        while (step.Target is not null)
        {
            foreach (LeanVal x in step.Borrowed) (borrowed ??= new()).Push(x);
            step = step.Target(step.Args);
        }
        if (borrowed is not null)
        {
            foreach (LeanVal x in borrowed) Dec(x);
        }
        return step.Value;
    }

    public static TailCall TailApply(LeanVal fn, LeanVal[] args)
    {
        // Every recursion through closures and thunks passes here.
        RuntimeHelpers.EnsureSufficientExecutionStack();
        ReadOnlySpan<LeanVal> rest = args;
        while (true)
        {
            var f = (LeanClosure)fn.Obj!;
            foreach (LeanVal x in f.Captured) Inc(x);
            int missing = f.Arity - f.Captured.Length;
            LeanVal[] all = [.. f.Captured, .. rest[..Math.Min(missing, rest.Length)]];
            Dec(fn);
            if (rest.Length < missing) return TailCall.Return(Closure(f.Target, f.Arity, all));
            TailCall step = TailCall.Next(f.Target, all, []);
            if (rest.Length == missing) return step;
            fn = Run(step);
            rest = rest[missing..];
        }
    }

    public static LeanVal Apply(LeanVal fn, LeanVal[] args) => Run(TailApply(fn, args));

    /// <summary>
    /// The value of an <c>EST.Out</c>, whose constructor 0 is <c>ok</c> and 1 is <c>error</c>.
    /// An <c>ST.Out</c> is the value itself and needs no unwrapping.
    /// </summary>
    public static LeanVal Unwrap(LeanVal result)
    {
        bool failed = Tag(result) != 0;
        LeanVal payload = Inc(result.Ctor.Fields[0]);
        Dec(result);
        return failed ? throw new LeanException(payload) : payload;
    }

    public static LeanVal lean_sorry(LeanVal[] a) => throw new LeanPanicException("executed 'sorry'");
    public static LeanVal lean_panic_fn(LeanVal[] a) => throw new LeanPanicException(Text(a[^1]));
    public static LeanVal lean_panic_fn_borrowed(LeanVal[] a) => lean_panic_fn(a);

    public static LeanVal lean_st_mk_ref(LeanVal[] a) => new(new LeanRef(a[0]));
    public static LeanVal lean_st_ref_get(LeanVal[] a) => ((LeanRef)a[0].Obj!).Get();
    public static LeanVal lean_st_ref_swap(LeanVal[] a) => ((LeanRef)a[0].Obj!).Swap(a[1]);
    public static LeanVal lean_st_ref_take(LeanVal[] a) => ((LeanRef)a[0].Obj!).Take();
    public static LeanVal lean_st_ref_put(LeanVal[] a)
    {
        Dec(((LeanRef)a[0].Obj!).Put(a[1]));
        return default;
    }
    public static LeanVal lean_st_ref_ptr_eq(LeanVal[] a) => LeanVal.Bool(ReferenceEquals(a[0].Obj, a[1].Obj));

    public static LeanVal lean_void_mk(LeanVal[] a) => default;

    public static LeanVal lean_mk_thunk(LeanVal[] a) => new(new LeanThunk(a[0], false));
    public static LeanVal lean_thunk_pure(LeanVal[] a) => new(new LeanThunk(a[0], true));
    public static LeanVal lean_thunk_get_own(LeanVal[] a) => Inc(((LeanThunk)a[0].Obj!).Force());

    public static LeanVal lean_strict_and(LeanVal[] a) => new(a[0].Scalar & a[1].Scalar);
    public static LeanVal lean_strict_or(LeanVal[] a) => new(a[0].Scalar | a[1].Scalar);
    public static LeanVal lean_runtime_mark_persistent(LeanVal[] a) => Persistent(a[0]);
    public static LeanVal lean_system_platform_nbits(LeanVal[] a) => new(64UL);

    // Constructors: anonymous, str prefix string and num prefix nat. The hash is a scalar field.
    public static LeanVal lean_name_eq(LeanVal[] a)
    {
        (LeanVal x, LeanVal y) = (a[0], a[1]);
        while (!ReferenceEquals(x.Obj, y.Obj))
        {
            if (x.Obj is null || y.Obj is null || Tag(x) != Tag(y)) return default;
            (LeanVal p, LeanVal q) = (x.Ctor.Fields[1], y.Ctor.Fields[1]);
            LeanVal same = Tag(x) == 1 ? lean_string_dec_eq([p, q]) : lean_nat_dec_eq([p, q]);
            if (same.Scalar == 0) return default;
            (x, y) = (x.Ctor.Fields[0], y.Ctor.Fields[0]);
        }
        return new(1UL);
    }
}
