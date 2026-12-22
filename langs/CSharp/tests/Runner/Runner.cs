using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Text;
using System.Threading.Tasks;
using Leanfran;

public static class Runner
{
    private static LeanVal Call(string name, params LeanVal[] args) => Methods.All[name](args);

    private static LeanVal Word(ulong n) => new(n);

    private static void Check(bool condition, string message)
    {
        if (!condition) throw new InvalidOperationException(message);
    }

    private static string List(IEnumerable<LeanVal> items) => $"[{string.Join(", ", items.Select(RT.NatValue))}]";

    private static string IntText(LeanVal x) => RT.Text(RT.lean_int_repr([x]));

    private static void Differential()
    {
        foreach (ulong i in new ulong[] { 0, 1, 17, 100 })
        {
            string[] counters = ["self", "mutualCount", "cps", "chain", "joined"];
            Console.WriteLine(List(counters.Select(name => Call(name, Word(i)))));
            // ST.Out is the value itself. EST.Out has the constructors ok and error.
            Console.WriteLine(Call("base", Word(i)).Scalar);
            try
            {
                Console.WriteLine($"ok {RT.Unwrap(Call("effect", Word(i))).Scalar}");
            }
            catch (LeanException e)
            {
                Console.WriteLine($"error {e.Payload.Scalar}");
            }
        }
        BigInteger wide = BigInteger.Parse("18446744073709551619");
        foreach (BigInteger x in new[] { -wide, -7, 0, 7, wide })
        {
            foreach (int y in new[] { -3, 0, 3 })
            {
                string[] divisions = ["trunc", "rem", "euclid", "modulus"];
                Console.WriteLine($"[{string.Join(", ", divisions.Select(name => IntText(Call(name, RT.Int(x), RT.Int(y)))))}]");
            }
            Console.WriteLine(RT.NatValue(Call("big", RT.Nat(BigInteger.Abs(x)))));
        }
        Console.WriteLine($"({IntText(Call("signed", RT.Int(long.MaxValue)))}, {Call("unsigned", Word(ulong.MaxValue)).Scalar})");
        ulong small = Call("rounded", Word(BitConverter.SingleToUInt32Bits(16777216)), Word(BitConverter.SingleToUInt32Bits(1))).Scalar;
        ulong large = Call("doubles", Word(BitConverter.DoubleToUInt64Bits(16777216)), Word(BitConverter.DoubleToUInt64Bits(1))).Scalar;
        Console.WriteLine($"({small}, {large})");
        Console.WriteLine(Call("triple", Word(4294967295)).Scalar);
        Console.WriteLine(Call("mix", Word(123), Word(ulong.MaxValue)).Scalar);
        Console.WriteLine(Call("atByte", RT.String("\u732b\U0001F34E"), Word(3)).Scalar);
        LeanVal literal = Call("literal");
        foreach (string s in new[] { "", "\u732b\U0001F34E", "abcdefgh", RT.Text(literal) })
        {
            Console.WriteLine(Call("stringHash", RT.String(s)).Scalar);
        }
        Console.WriteLine($"#[{string.Join(", ", RT.Utf8(literal).ToArray())}]");
        Console.WriteLine($"#{List(RT.Items(Call("aConstant")).ToArray())}");
        Console.WriteLine($"#{List(RT.Items(Call("grow", Word(5), RT.Array())).ToArray())}");
        Console.WriteLine($"#[{string.Join(", ", RT.ByteItems(Call("growBytes", Word(5), RT.Bytes([]))).ToArray())}]");
        Console.WriteLine(RT.Text(Call("repeatChar", Word(5), RT.String("a"))));
        List<LeanVal> values = [];
        LeanVal list = Call("reverse", Call("buildList", Word(5), default), default);
        for (; list.Obj is not null; list = list.Ctor.Fields[1]) values.Add(list.Ctor.Fields[0]);
        Console.WriteLine(List(values));
        foreach (string name in new[] {
            "int8Words", "int16Words", "int32Words", "int64Words", "isizeWords", "uint8Words", "uint16Words",
            "uint32Words", "uint64Words", "usizeWords", "natBits", "arrays", "strings", "positions", "slices",
            "arrayOps", "floats", "casts", "fields", "shapes", "effects", "names", "numbers", "signedNumbers",
            "bounded" })
        {
            Console.WriteLine(RT.Text(Call(name, Word(0))));
        }
        Console.WriteLine(List(new ulong[] { 0, 1, 2147483648, 4294967295 }.Select(n => Call("double", Word(n)))));
        BigInteger two = 2;
        LeanVal[] integers = new[] {
            -BigInteger.Pow(two, 100) - 7, -BigInteger.Pow(two, 64), -BigInteger.Pow(two, 64) + 1,
            -BigInteger.Pow(two, 63), -BigInteger.Pow(two, 32), -256, -255, -12, -3, -2, -1, 0, 1, 2, 3, 12, 255, 256,
            BigInteger.Pow(two, 32), BigInteger.Pow(two, 63) - 1, BigInteger.Pow(two, 64) - 1, BigInteger.Pow(two, 64),
            BigInteger.Pow(two, 100) + 5 }.Select(RT.Int).ToArray();
        foreach (LeanVal x in integers)
        {
            Func<LeanVal[], LeanVal>[] bitwise = [RT.lean_int_land, RT.lean_int_lor, RT.lean_int_xor];
            Console.WriteLine(string.Join(" ", integers.SelectMany(y => bitwise.Select(f => IntText(f([x, y]))))));
            Console.WriteLine(string.Join(" ", new ulong[] { 0, 1, 2, 3, 63, 64, 65 }.Select(n => IntText(RT.lean_int_pow([x, Word(n)])))));
        }
        LeanVal array = RT.Array(Word(4), Word(5), Word(6));
        ulong middle = RT.lean_array_uget_borrowed([array, Word(1)]).Scalar;
        ulong last = RT.lean_array_uget([array, Word(2)]).Scalar;
        string minusOne = IntText(RT.lean_int64_to_int([Word(ulong.MaxValue)]));
        Console.WriteLine($"[{RT.lean_array_sz([array]).Scalar}, {middle}, {last}, {minusOne}]");
    }

    private static void Panics(string message, Func<LeanVal> call)
    {
        try
        {
            call();
        }
        catch (LeanPanicException e)
        {
            Check(e.Message == message, e.Message);
            return;
        }
        throw new InvalidOperationException($"expected the panic: {message}");
    }

    private static void Failures()
    {
        Panics("executed 'sorry'", () => RT.lean_sorry([default]));
        Panics("message", () => RT.lean_panic_fn([default, RT.String("message")]));
        Panics("index out of bounds", () => RT.lean_array_get([default, RT.Array(), Word(0)]));
    }

    private static void Concurrent(int i)
    {
        ulong n = (ulong)i + 2000;
        Check(Call("cps", Word(n)).Scalar == n, "cps");
        Check(Call("chain", Word(n)).Scalar == 3 * n, "chain");
        LeanVal literal = Call("literal");
        Check(literal.Obj!.Rc == 0, "a constant is persistent");
        Check(RT.Text(Call("shapes", Word(0))).Length > 0, "shapes");
    }

    private static void Depth()
    {
        const ulong n = 100_000;
        foreach ((string name, ulong expected) in new[] { ("self", n), ("mutualCount", 5 * n / 2), ("cps", n), ("chain", 3 * n) })
        {
            Check(Call(name, Word(n)).Scalar == expected, name);
        }
        LeanVal list = Call("buildList", Word(n), default);
        RT.Dec(list);
        Check(list.Ctor.Fields.Length == 0, "the last dec releases the list");
        LeanVal constant = RT.Persistent(Call("buildList", Word(n), default));
        for (LeanVal rest = constant; rest.Obj is not null; rest = rest.Ctor.Fields[1])
        {
            Check(rest.Obj.Rc == 0, "a persistent list has persistent nodes");
        }
        // The first readers race to build a constant and to force a shared thunk.
        LeanVal thunk = RT.Persistent(Call("slow", Word(1_000_000)));
        Task.WaitAll(Enumerable.Range(0, 64).Select(i => Task.Run(() =>
        {
            Concurrent(i);
            Check(RT.lean_thunk_get_own([thunk]).Scalar == 1_000_000_000_000, "thunk");
        })).ToArray());
    }

    private static int Size(LeanVal x) => x.Obj switch
    {
        LeanArray o => o.Count,
        LeanByteArray o => o.Count,
        LeanString o => o.Count / 3,
        _ => -1,
    };

    /// <summary>Bytes that the thread allocates in the call.</summary>
    private static long Allocated(Func<LeanVal> call, out LeanVal result)
    {
        long before = GC.GetAllocatedBytesForCurrentThread();
        result = call();
        return GC.GetAllocatedBytesForCurrentThread() - before;
    }

    private static void Complexity()
    {
        Check(System.Runtime.CompilerServices.Unsafe.SizeOf<LeanVal>() == 16, "a value has two words");
        const ulong n = 100_000;
        foreach ((string name, Func<LeanVal> empty) in new (string, Func<LeanVal>)[] {
            ("grow", () => RT.Array()), ("growBytes", () => RT.Bytes([])), ("repeatChar", () => RT.String("")) })
        {
            LeanVal initial = empty();
            Call(name, Word(1), empty());
            long half = Allocated(() => Call(name, Word(n / 2), empty()), out _);
            long full = Allocated(() => Call(name, Word(n), initial), out LeanVal result);
            Check(full < 3 * half, $"{name} allocates {half} bytes for half of the pushes and {full} for all");
            Check(ReferenceEquals(result.Obj, initial.Obj), $"{name} updates an exclusive object");
            LeanVal copy = Call(name, Word(n), RT.Inc(result));
            Check(!ReferenceEquals(copy.Obj, result.Obj), $"{name} copies a shared object");
            Check(Size(result) == (int)n && Size(copy) == 2 * (int)n, $"{name} leaves the shared object unchanged");
            RT.Dec(result);
            RT.Dec(copy);
        }
        // One copy for the shared prefix, then every push reuses its owner.
        LeanVal prefix = RT.Array(RT.String("shared"));
        LeanVal owned = RT.lean_array_push([RT.Inc(prefix), default]);
        LeanObj owner = owned.Obj!;
        for (int i = 0; i < 100_000; i++)
        {
            owned = RT.lean_array_push([owned, default]);
            Check(ReferenceEquals(owned.Obj, owner), "a push reuses its owner");
        }
        RT.Dec(owned);
        Check(RT.Items(prefix)[0].Obj!.Rc == 1, "the copy releases its children");
        RT.Dec(prefix);
        LeanVal cell = RT.Ctor(1, [RT.String("test")], 8);
        cell.Ctor.Store(8, 8, Word(7));
        LeanVal updated = RT.Reuse(RT.Reset(cell, 1), 2, [Word(3)], 8);
        Check(ReferenceEquals(updated.Obj, cell.Obj) && RT.Tag(updated) == 2, "reuse of an exclusive object");
        Check(updated.Ctor.Load(8, 8).Scalar == 0, "reuse clears the scalar fields");
        LeanVal other = RT.Reuse(RT.Reset(RT.Inc(updated), 1), 4, []);
        Check(!ReferenceEquals(other.Obj, updated.Obj) && RT.Tag(updated) == 2, "no reuse of a shared object");
    }

    public static int Main(string[] args)
    {
        Console.OutputEncoding = new UTF8Encoding(false);
        switch (args)
        {
            case ["diff"]: Differential(); Failures(); return 0;
            case ["depth"]: Depth(); return 0;
            case ["complexity"]: Complexity(); return 0;
            default: Console.Error.WriteLine("usage: Runner diff|depth|complexity"); return 2;
        }
    }
}
