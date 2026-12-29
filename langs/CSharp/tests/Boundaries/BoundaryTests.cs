using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Numerics;
using System.Reflection;
using System.Reflection.Emit;
using System.Text;
using System.Threading;
using Leanfran;
using Leanfran.Testing;
using Api = Example.Boundaries;

/// <summary>A user can derive a record through the protected copy constructor of the base.</summary>
internal sealed record Foreign(Api.Tree Original) : Api.Tree(Original);

internal static class BoundaryTests
{
    private static readonly LeanBytes Data = new([0, 255]);

    private static void Check(bool condition, string message)
    {
        if (!condition) throw new InvalidOperationException(message);
    }

    private static E Throws<E>(string message, Action action) where E : Exception
    {
        try
        {
            action();
        }
        catch (E e)
        {
            return e;
        }
        throw new InvalidOperationException($"expected {typeof(E).Name}: {message}");
    }

    private static void Invalid(string path, Action action)
    {
        ValidationException e = Throws<ValidationException>(path, action);
        Check(e.Path == path, $"expected {path}, found {e.Path}: {e.Message}");
    }

    private static Api.Packet Packet(IReadOnlyList<Api.Tree> children) => new(
        Data, new Api.Tree.Branch(children), new Api.Color.Red(),
        [default, LeanOption.Some(default(LeanOption<LeanBytes>)), LeanOption.Some(LeanOption.Some(Data))],
        LeanOption.Some(default(LeanUnit)),
        LeanPair.Of<LeanBytes, LeanExcept<LeanBytes, LeanBytes>>(Data, new LeanExcept<LeanBytes, LeanBytes>.Ok(Data)), new Api.Small(1));

    private static Api.Mixed Mixed(double f = 1.5, float f32 = -2) =>
        new(5, nuint.MaxValue, nint.MinValue, f, f32, true, new Rune(0x1f34e), -128);

    private static Api.Limits Limits() => new(3, "猫", [1, 2], [true], (LeanNat)BigInteger.Pow(2, 64), LeanOption.Some<LeanNat>(3));

    private static void Options()
    {
        LeanOption<string> none = default;
        Check(none == LeanOption<string>.None && none.GetHashCode() == LeanOption<string>.None.GetHashCode(), "default is none");
        Check(none != LeanOption.Some("") && LeanOption.Some("a") == LeanOption.Some("a"), "some compares its value");
        Check(!none.TryGetValue(out _) && LeanOption.Some("a").TryGetValue(out string? a) && a == "a", "TryGetValue");
        Throws<InvalidOperationException>("the value of none", () => _ = none.Value);
        Throws<ArgumentNullException>("some null", () => LeanOption.Some<string>(null!));
        LeanOption<LeanOption<LeanUnit>>[] levels = [default, LeanOption.Some(default(LeanOption<LeanUnit>)), LeanOption.Some(LeanOption.Some(default(LeanUnit)))];
        Check(levels.Distinct().Count() == 3, "nested options differ");
        Check(string.Join(" ", levels) == "None Some(None) Some(Some(LeanUnit { }))", string.Join(" ", levels));
    }

    private static void Constructors()
    {
        // The object keeps the lists that its constructor saw.
        List<Api.Tree> children = [new Api.Tree.Leaf(Data)];
        Api.Packet packet = Packet(children);
        children.Clear();
        Check(packet.Tree is Api.Tree.Branch { Children.Count: 1 }, "a constructor copies its lists");
        Check(packet == Packet([new Api.Tree.Leaf(new([0, 255]))]), "records compare by content");
        Check(packet.GetHashCode() == Packet([new Api.Tree.Leaf(Data)]).GetHashCode(), "hash codes follow equality");
        Check(packet != Packet([]), "different lists");
        Check((packet with { }) == packet, "a clone has the same checked content");
        Check(packet.Nested is not LeanOption<LeanOption<LeanBytes>>[], "a list hides its array");

        Invalid("$.value", () => _ = new Api.Small(3));
        Invalid("$.lower", () => _ = new Api.Limits(2, "a", [], [true], 0, default));
        Invalid("$.short", () => _ = new Api.Limits(3, "abcd", [], [true], 0, default));
        Invalid("$.few", () => _ = new Api.Limits(3, "a", [1, 2, 3], [true], 0, default));
        Invalid("$.inlineValue.value", () => _ = new Api.Limits(3, "a", [], [true], 0, LeanOption.Some<LeanNat>(4)));
        Invalid("$.big", () => _ = new Api.Limits(3, "a", [], [true], (LeanNat)(BigInteger.Pow(2, 64) + 1), default));
        Invalid("$.toJson", () => _ = new Api.Limits(3, "\ud83c", [], [true], 0, default));
        Invalid("$.toJson", () => _ = new Api.Limits(3, null!, [], [true], 0, default));
        Invalid("$.fromJson", () => _ = new Api.Limits(3, "a", null!, [true], 0, default));
        Invalid("$.fields.children", () => _ = new Api.Tree.Branch(null!));
        Invalid("$.fields.children[1]", () => _ = new Api.Tree.Branch([new Api.Tree.Leaf(Data), null!]));
        Invalid("$", () => _ = new LeanNat(-1));

        Foreign foreign = new(new Api.Tree.Leaf(Data));
        Invalid("$.t", () => Api.TreeFn(foreign));
        Invalid("$.fields.children[0]", () => _ = new Api.Tree.Branch([foreign]));
        Invalid("$", () => foreign.ToJson());
    }

    private static void Functions()
    {
        Api.Packet packet = Packet([new Api.Tree.Leaf(Data)]);
        string before = packet.ToJson();
        for (int i = 0; i < 2; i++) Check(Api.PacketFn(packet).Single() == packet && packet.ToJson() == before, "packet");
        List<Api.Tree> trees = [new Api.Tree.Leaf(Data), new Api.Tree.Branch([])];
        Check(Api.Trees(trees, 1).SequenceEqual(Enumerable.Reverse(trees)) && Api.Trees(trees, 0)[1] == trees[1], "trees");
        Invalid("$.x", () => Api.Refined(Data));
        Invalid("$.x", () => Api.ZeroBound(0));
        Invalid("$.x", () => Api.Unused(4, 1));
        Invalid("$.s", () => Api.Text("a\udc00"));
        Invalid("$.s", () => Api.Text(null!));
        Invalid("$.xs[1]", () => Api.Trees([trees[0], null!], 0));
        Check(Api.Unused(3, 1) == 1, "unused argument");
        // Lean counts Unicode scalars and UTF-8 bytes. string.Length counts UTF-16 units.
        Check(Api.Text("é猫🌱") == LeanPair.Of<LeanNat, LeanNat>(3, 9) && "é猫🌱".Length == 4, "text sizes");
        Api.Mixed mixed = Mixed();
        Check(Api.Echo(mixed) == mixed, "echo");
        Check(Api.Project(mixed) == LeanPair.Of(nuint.MaxValue, LeanPair.Of(nint.MinValue, LeanPair.Of(new Rune(0x1f34e), true))), "project");
        (double f, float f32) = Api.Negate(double.PositiveInfinity, float.NaN);
        Check(double.IsNegativeInfinity(f) && float.IsNaN(f32), "Lean functions take non-finite numbers");
        Check(Api.Huge((LeanNat)BigInteger.Pow(2, 63)) == (LeanNat)BigInteger.Pow(2, 63), "a bound above 2^63");
        LeanExcept<LeanNat, ulong> failed = new LeanExcept<LeanNat, ulong>.Error(3);
        Check(Api.Errors(failed) == failed, "except");
        Api.Single.Wrap single = new(77);
        Check(Api.Unwrap(single) == 77 && Api.Single.FromJson(single.ToJson()) == single, "one constructor");
        Api.Collision collision = new Api.Collision.Collision2(toString2: 1, equals2: 2, collision: 3);
        Check(Api.CollisionFn(collision) == collision && Api.Collision.FromJson(collision.ToJson()) == collision, "names");
        Check(collision.ToJson() == """{"ctor":"Collision","fields":{"toString":1,"equals":2,"collision":3}}""", collision.ToJson());
        Check(Api.CollisionFn(new Api.Collision.Class(1, base2: 2)) == new Api.Collision.Class(@base: 1, 2), "keywords");
        Check(Api.CodecFn(1) == 1, "codec");
    }

    private static void Depth()
    {
        // The depth limit of the stack is an exception that the caller can catch.
        Api.Tree tree = new Api.Tree.Leaf(Data);
        for (int i = 0; i < 100_000; i++) tree = new Api.Tree.Branch([tree]);
        Throws<InsufficientExecutionStackException>("a deep argument", () => Api.TreeFn(tree));
        Api.Tree shallow = new Api.Tree.Leaf(Data);
        for (int i = 0; i < 500; i++) shallow = new Api.Tree.Branch([shallow]);
        Check(Api.TreeFn(shallow) == shallow, "500 levels");
        Throws<ValidationException>("deep JSON", () => Api.Tree.FromJson(shallow.ToJson()));
    }

    private static string Replace(string json, string from, string to)
    {
        Check(json.Contains(from), $"{from} in {json}");
        return json.Replace(from, to);
    }

    private static void Json()
    {
        Api.Packet packet = Packet([new Api.Tree.Leaf(Data)]);
        string json = packet.ToJson();
        Check(Api.Packet.FromJson(json) == packet, "packet");
        Check(json.Contains("""
            "tree":{"ctor":"Branch","fields":{"children":[{"ctor":"Leaf","fields":{"data":"AP8="}}]}},"color":"Red","nested":[{},{"value":{}},{"value":{"value":"AP8="}}],"unit":{"value":null},"pair":{"fst":"AP8=","snd":{"value":"AP8="}}
            """.Trim()), json);
        Invalid("$.data", () => Api.Packet.FromJson(Replace(json, "\"data\":\"AP8=\",\"tree", "\"data\":\"AP9=\",\"tree")));
        Invalid("$.color", () => Api.Packet.FromJson(Replace(json, "Red", "Blue")));
        Invalid("$.tree.ctor", () => Api.Packet.FromJson(Replace(json, "Branch", "Twig")));
        Invalid("$.nested[1].value", () => Api.Packet.FromJson(Replace(json, "{\"value\":{}}", "{\"value\":null}")));
        Invalid("$.nested[1].value", () => Api.Packet.FromJson(Replace(json, "{\"value\":{}}", "{\"value\":{},\"value\":{}}")));
        Invalid("$.pair.snd.value", () => Api.Packet.FromJson(Replace(json, "\"snd\":{", "\"snd\":{\"error\":\"\",")));
        Invalid("$.small.value", () => Api.Packet.FromJson(Replace(json, "\"small\":{\"value\":1}", "\"small\":{\"value\":3}")));
        foreach (string text in new[] { "AP8", "AP8=\n", " AP8=", "_w==", "AA=A", "====", "AP9=" })
        {
            Invalid("$", () => LeanBytes.FromBase64(text));
        }

        Api.Widths widths = new(255, 65535, uint.MaxValue, ulong.MaxValue, -128, short.MinValue, int.MinValue, long.MinValue, -1, 4);
        string words = widths.ToJson();
        Check(Api.Widths.FromJson(words) == widths, "widths");
        foreach ((string name, string from, string to) in new[]
        {
            ("u8", "255", "256"), ("u16", "65535", "65536"), ("u32", "4294967295", "4294967296"),
            ("u64", "18446744073709551615", "18446744073709551616"), ("i8", "-128", "-129"), ("i16", "-32768", "-32769"),
            ("i32", "-2147483648", "-2147483649"), ("i64", "-9223372036854775808", "-9223372036854775809"),
            ("signed", "-1", "-1.0"), ("signed", "-1", "-1e0"), ("signed", "-1", "\"-1\""), ("signed", "-1", new string('9', 4097)),
            ("bound", "4", "5"), ("bound", "4", "-1"), ("u8", "255", "null"),
        })
        {
            Invalid("$." + name, () => Api.Widths.FromJson(Replace(words, $"\"{name}\":{from}", $"\"{name}\":{to}")));
        }

        CultureInfo.CurrentCulture = new CultureInfo("") { NumberFormat = { NegativeSign = "~", NumberDecimalSeparator = "," } };
        foreach ((double f, float f32) in new[] { (1.5, -2f), (-0.0, 0.1f), (double.MaxValue, float.MaxValue), (double.Epsilon, float.Epsilon) })
        {
            Api.Mixed mixed = Mixed(f, f32);
            Api.Mixed read = Api.Mixed.FromJson(mixed.ToJson());
            Check(read == mixed && double.IsNegative(read.F) == double.IsNegative(f), mixed.ToJson());
        }
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;
        string number = Mixed().ToJson();
        Invalid("$.f", () => Api.Mixed.FromJson(Replace(number, "1.5", "1e999")));
        Invalid("$.f32", () => Api.Mixed.FromJson(Replace(number, "\"f32\":-2", "\"f32\":1e39")));
        Invalid("$.cp", () => Api.Mixed.FromJson(Replace(number, "🍎", "🍎🍎")));
        Invalid("$.cp", () => Api.Mixed.FromJson(Replace(number, "🍎", "")));
        Invalid("$.cp", () => Api.Mixed.FromJson(Replace(number, "🍎", "\\ud83c")));
        Invalid("$.f", () => Mixed(double.NaN).ToJson());
        Invalid("$.f32", () => Mixed(0, float.NegativeInfinity).ToJson());

        foreach (string text in new[]
        {
            "", " ", "{", "{\"value\":1,}", "{\"value\":1} 1", "/**/{\"value\":1}", "{'value':1}", "{\"value\":1}//", "\ufeff{\"value\":1}",
            "{\"value\":1}\ud800", "[1]", "1", "null", "{\"\\udc00\":1}", null!,
        })
        {
            Invalid("$", () => Api.Small.FromJson(text));
        }
        foreach (string text in new[] { "01", "+1", ".5", "1.", "NaN", "-", "0x1", "1e0", "1.0", "true", "[1]", "{}", "\"1\"" })
        {
            Invalid("$.value", () => Api.Small.FromJson($"{{\"value\":{text}}}"));
        }
        Check(Api.Small.FromJson(" { \"va\\u006cue\" : 1 } ") == new Api.Small(1), "escapes and white space");
        Check(Api.Names.FromJson("\"ToJson\"") is Api.Names.ToJson2, "constructor names");
        Check(new Api.Reserved(1, 2, 3, 4).ToJson() == """{"hash":1,"class":2,"to_h":3,"deconstruct_keys":4}""", "Lean field names");
        Throws<ArgumentException>("unknown target", () => Api.Packet.JsonSchema("draft-04"));
    }

    /// <summary>The descriptors of this process that refer to the file, on systems that list them.</summary>
    private static int Descriptors(string path) => !Directory.Exists("/proc/self/fd") ? 0 :
        Directory.EnumerateFiles("/proc/self/fd").Count(fd => new FileInfo(fd).LinkTarget == Path.GetFullPath(path));

    private static void Effects(string folder)
    {
        string path = Path.Combine(folder, "file");
        Check(Api.Base(8) == 8 && Api.Infallible(9) == 9 && Api.Clock() > 0, "BaseIO");
        Check(Api.Bump(7) == 8 && Api.Effect(3) == 3 && Api.Race(8, 2000) == 16000, "references");
        Check(Api.Env("LEANFRAN_CSHARP_TEST") == LeanOption.Some("works") && !Api.Env("LEANFRAN_MISSING").HasValue, "environment");
        Check(Throws<LeanIOException>("userError", () => Api.FailWith("expected")).Message == "expected", "userError");
        byte[] large = new byte[200_000];
        new Random(1).NextBytes(large);
        foreach (LeanBytes bytes in new[] { Data, new LeanBytes([]), new LeanBytes(large) })
        {
            Api.WriteBytes(path, bytes);
            Check(Api.ReadBytes(path) == bytes, "bytes");
        }
        Api.WriteText(path, "猫\n");
        Check(Api.ReadText(path) == "猫\n" && Api.AppendLines(path, ["a", "b"]) == "猫\na\nb\n", "text");
        Check(!Api.CreateNew(path) && Api.CreateNew(path + ".new"), "an existing file");
        string missing = Throws<LeanIOException>("a missing file", () => Api.ReadText(path + ".missing")).Message;
        Check(missing == $"no such file or directory (error code: 2)\n  file: {path}.missing", missing);
        Throws<LeanIOException>("a directory", () => Api.ReadText(folder));
        Throws<LeanIOException>("a null character", () => Api.ReadText("a\0b"));
        Api.WriteBytes(path, new([0xff]));
        Throws<LeanIOException>("invalid UTF-8", () => Api.ReadText(path));
        Api.WriteText(path, "line\n");
        Throws<LeanPanicException>("a panic", () => Api.PanicWithFile(path));
        Check(Descriptors(path) == 0, "every handle is closed");
        Closed(path);

        Check(Api.Child() == 7 && Api.Killed(true) == 137 && Api.Killed(false) == 143, "exit codes");
        Check(Api.Pipe("猫\n") == "猫\n", "pipe");
        const string script = "echo $ADDED$LEANFRAN_CSHARP_TEST; pwd; head -c 300000 /dev/zero | tr '\\0' e >&2; exit 3";
        (uint code, (string output, string error)) = Api.Output("sh", ["-c", script], LeanOption.Some("/"));
        Check(code == 3 && output == "yes\n/\n" && error == new string('e', 300_000), $"{code} {output} {error.Length}");
        string program = Throws<LeanIOException>("a missing program", () => Api.Output("leanfran-missing", [], default)).Message;
        Check(program == "no such file or directory (error code: 2)\n  file: leanfran-missing", program);
        string start = Throws<LeanIOException>("a missing directory", () => Api.Output("sh", [], LeanOption.Some(path + ".missing"))).Message;
        Check(start == $"no such file or directory (error code: 2)\n  file: {path}.missing", start);
        Api.Say("csharp-io");
    }

    /// <summary>A handle closes once, and a closed handle reports an error.</summary>
    private static void Closed(string path)
    {
        LeanVal handle = RT.lean_io_prim_handle_mk([RT.String(path), default]).Ctor.Fields[0];
        Check(RT.Tag(RT.lean_io_prim_handle_get_line([handle])) == 0, "an open handle");
        RT.Dec(handle);
        RT.Dec(handle);
        Check(RT.Tag(RT.lean_io_prim_handle_get_line([handle])) == 1, "a closed handle");
    }

    private static void Schemas()
    {
        foreach (string target in new[] { "draft-2020-12", "draft-07", "openapi-3.0" })
        {
            void Print(string name, string schema, string value) => Console.WriteLine(string.Join('\t', name, target, schema, value));
            Print("Packet", Api.Packet.JsonSchema(target), Packet([new Api.Tree.Leaf(Data)]).ToJson());
            Print("Limits", Api.Limits.JsonSchema(target), Limits().ToJson());
            Print("Mixed", Api.Mixed.JsonSchema(target), Mixed().ToJson());
            Print("Widths", Api.Widths.JsonSchema(target), new Api.Widths(0, 0, 0, 0, 0, 0, 0, 0, 0, 0).ToJson());
            Print("Forest", Api.Forest.JsonSchema(target), new Api.Forest.More(new Api.Grove.ToJson2(new Api.Forest.Empty())).ToJson());
        }
    }

    /// <summary>The freshness check reads IL with its own table of operand sizes.</summary>
    private static void OperandSizes()
    {
        MethodInfo size = typeof(Leanfran.Lean).Assembly.GetType("Leanfran.CompiledBlocks", true)!
            .GetMethod("OperandSize", BindingFlags.NonPublic | BindingFlags.Static)!;
        int count = 0;
        foreach (FieldInfo field in typeof(OpCodes).GetFields(BindingFlags.Public | BindingFlags.Static))
        {
            OpCode code = (OpCode)field.GetValue(null)!;
            // 0xF8 to 0xFF are reserved for prefixes.
            if (code.OperandType == OperandType.InlineSwitch || code.OpCodeType == OpCodeType.Nternal) continue;
            int expected = code.OperandType switch
            {
                OperandType.InlineNone => 0,
                OperandType.ShortInlineBrTarget or OperandType.ShortInlineI or OperandType.ShortInlineVar => 1,
                OperandType.InlineVar => 2,
                OperandType.InlineI8 or OperandType.InlineR => 8,
                _ => 4,
            };
            Check((int)size.Invoke(null, [(int)(ushort)code.Value])! == expected, $"operand size of {code.Name}");
            count++;
        }
        Check(count > 200, "opcodes");
    }

    private sealed class Expected
    {
        public override string ToString() => "failed: OverflowException: bad";
    }

    private static void ModelChecks()
    {
        string? saved = Environment.GetEnvironmentVariable("LEANFRAN_RUNS");
        try
        {
            Environment.SetEnvironmentVariable("LEANFRAN_RUNS", "2");
            int attempts = 0;
            Check(ModelTester.Check("boundary", [], _ => 1, _ => ++attempts is 1 or > 201, _ => 1, []), "discard limit");
            Check(attempts == 202, "accepted inputs consumed the discard limit");
            Check(!ModelTester.Check("empty", [], _ => 1, null, null, []), "missing comparison");
            Check(!ModelTester.Check("throws", [], _ => throw new OverflowException("bad"), null, _ => new Expected(), []),
                "an exception matched the expected text");
        }
        finally
        {
            Environment.SetEnvironmentVariable("LEANFRAN_RUNS", saved);
        }
    }

    private static int Main(string[] args)
    {
        ModelChecks();
        Console.OutputEncoding = new UTF8Encoding(false, throwOnInvalidBytes: true);
        Exception? error = null;
        // The stack of the main thread depends on the system.
        Thread thread = new(() =>
        {
            try
            {
                Options();
                Constructors();
                Functions();
                Depth();
                Json();
                Effects(args[0]);
                Schemas();
                OperandSizes();
            }
            catch (Exception e)
            {
                error = e;
            }
        }, 8 << 20);
        thread.Start();
        thread.Join();
        if (error is null) return 0;
        Console.Error.WriteLine(error);
        return 1;
    }
}
