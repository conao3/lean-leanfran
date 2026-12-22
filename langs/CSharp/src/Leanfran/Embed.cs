using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

namespace Leanfran;

/// <summary>Lean blocks in C# sources.</summary>
public static class Lean
{
    /// <summary>
    /// Declares a Lean block. <c>leanfran --lang csharp sync</c> generates a class for it in the namespace of the call.
    /// The arguments must be literals in this order. The call has no effect at run time.
    /// </summary>
    /// <param name="name">Letters, digits and underscores. The class has this name in PascalCase.</param>
    /// <param name="source">The Lean source.</param>
    /// <param name="uses">Blocks that this one imports, as paths relative to the directory of the file.</param>
    /// <returns>The source.</returns>
    public static string Block(string name, string source, string[]? uses = null) => source;

    /// <summary>
    /// Compares the blocks that were compiled into an assembly with the hash in the generated code. Generated classes
    /// call this once. The result does not depend on source paths, which a deterministic build replaces, or on the
    /// working directory. An assembly without IL, such as one of Native AOT, is not checked.
    /// </summary>
    /// <param name="assembly">The assembly of the generated code and its block.</param>
    /// <param name="block">The id of the block.</param>
    /// <param name="hash">The hash of the block that the code comes from.</param>
    /// <param name="output">The generated file, relative to the project root.</param>
    /// <param name="file">The generated file as the compiler records it.</param>
    /// <returns><c>true</c></returns>
    /// <exception cref="StaleException">The assembly has another block, or none, with this id.</exception>
    public static bool EnsureFresh(
        Assembly assembly, string block, string hash, string output, [CallerFilePath] string file = "")
    {
        if (CompiledBlocks.Of(assembly) is not { } hashes || hashes.Contains(hash)) return true;
        const string command = "leanfran --lang csharp sync";
        if (Environment.GetEnvironmentVariable("LEANFRAN_AUTO_SYNC") != "1")
            throw new StaleException($"leanfran: the Lean block {block} is out of date; run '{command}'");
        string root = ProjectRoot(output, file)
            ?? throw new StaleException($"leanfran: the Lean block {block} is out of date and its project was not found; run '{command}'");
        Sync(command, root);
        return true;
    }

    /// <summary>The project of the generated file: the recorded path is not a real one with <c>PathMap</c>.</summary>
    private static string? ProjectRoot(string output, string file)
    {
        string suffix = "/" + output;
        string path = file.Replace('\\', '/');
        if (path.EndsWith(suffix, StringComparison.Ordinal) && File.Exists(file)) return path[..^suffix.Length];
        foreach (string start in (string[])[AppContext.BaseDirectory, Environment.CurrentDirectory])
            for (DirectoryInfo? dir = new(start); dir is not null; dir = dir.Parent)
                if (File.Exists(Path.Combine(dir.FullName, output))) return dir.FullName;
        return null;
    }

    private static readonly object SyncLock = new();
    private static readonly HashSet<string> Synced = [];

    private static void Sync(string command, string root)
    {
        // One run updates every block of the project.
        lock (SyncLock)
        {
            if (Synced.Contains(root)) return;
            string cli = Environment.GetEnvironmentVariable("LEANFRAN_CLI") is { Length: > 0 } path ? path : "leanfran";
            ProcessStartInfo start = new(cli, ["--lang", "csharp", "sync", "--dir", root])
            {
                RedirectStandardOutput = true,
                RedirectStandardError = true,
            };
            start.Environment["LEANFRAN_AUTO_SYNC"] = "0";
            start.Environment["LEANFRAN_SYNC_MODELS"] = "0";
            Process child;
            try { child = Process.Start(start)!; }
            catch (Exception e) when (e is System.ComponentModel.Win32Exception or IOException)
            {
                throw new StaleException($"leanfran: {command} --dir {root} failed ({e.Message})");
            }
            using (child)
            {
                var error = child.StandardError.ReadToEndAsync();
                string text = child.StandardOutput.ReadToEnd() + error.GetAwaiter().GetResult();
                child.WaitForExit();
                if (child.ExitCode != 0)
                    throw new StaleException($"leanfran: {command} --dir {root} failed (exit {child.ExitCode})\n{text}");
            }
            Synced.Add(root);
        }
    }
}

/// <summary>Finds the literals of the <c>Lean.Block</c> calls in the IL of an assembly.</summary>
internal static class CompiledBlocks
{
    private const BindingFlags Declared = BindingFlags.DeclaredOnly | BindingFlags.Instance | BindingFlags.Static
        | BindingFlags.Public | BindingFlags.NonPublic;

    private static readonly ConditionalWeakTable<Assembly, StrongBox<HashSet<string>?>> Cache = [];

    /// <summary>The hashes of the blocks, or <c>null</c> for an assembly without IL.</summary>
    internal static HashSet<string>? Of(Assembly assembly) =>
        Cache.GetValue(assembly, static a => new(Read(a))).Value;

    private static HashSet<string>? Read(Assembly assembly)
    {
        Type?[] types;
        // A type whose optional dependency is missing has no generated code.
        try { types = assembly.GetTypes(); }
        catch (ReflectionTypeLoadException e) { types = e.Types; }
        HashSet<string>? hashes = null;
        Dictionary<int, bool> targets = [];
        try
        {
            foreach (Type type in types.OfType<Type>())
                foreach (MethodBase method in type.GetMethods(Declared).Concat<MethodBase>(type.GetConstructors(Declared)))
                    if (method.GetMethodBody()?.GetILAsByteArray() is { } code)
                        Read(type, code, targets, hashes ??= []);
        }
        catch (PlatformNotSupportedException) { return null; }
        return hashes;
    }

    /// <summary>The compiler pushes the name and the source, then null or an array of the names of the used blocks.</summary>
    private static void Read(Type type, byte[] code, Dictionary<int, bool> targets, HashSet<string> hashes)
    {
        List<string> strings = [];
        // The number of strings before the third argument.
        int split = 0;
        for (int i = 0; i < code.Length;)
        {
            int op = code[i++];
            if (op == 0xFE) op = 0xFE00 | code[i++];
            int size = op == 0x45 ? 4 + 4 * Operand(code, i) : OperandSize(op);
            switch (op)
            {
                case 0x72: // ldstr
                    strings.Add(type.Module.ResolveString(Operand(code, i)));
                    break;
                case 0x28: // call
                    int token = Operand(code, i);
                    if (split >= 2 && IsBlock(type.Module, token, targets))
                        hashes.Add(BlockHash.Of(type.Namespace ?? "", strings[split - 2], strings.Skip(split), strings[split - 1]));
                    // An empty collection expression calls Array.Empty.
                    split = strings.Count >= 2 && IsEmptyArray(type.Module, token) ? strings.Count : 0;
                    if (split == 0) strings.Clear();
                    break;
                case 0x14 or 0x8D: // ldnull, newarr
                    split = strings.Count;
                    break;
                // nop, and the index, dup and stelem.ref of an array element
                case 0x00 or 0x25 or 0xA2 or 0x1F or 0x20 or (>= 0x15 and <= 0x1E):
                    break;
                default:
                    strings.Clear();
                    split = 0;
                    break;
            }
            i += size;
        }
    }

    private static int Operand(byte[] code, int i) => MemoryMarshal.Read<int>(code.AsSpan(i, 4));

    private static bool IsBlock(Module module, int token, Dictionary<int, bool> targets)
    {
        if (targets.TryGetValue(token, out bool found)) return found;
        MethodBase? method = Resolve(module, token);
        return targets[token] = method?.DeclaringType == typeof(Lean) && method.Name == nameof(Lean.Block);
    }

    private static bool IsEmptyArray(Module module, int token) =>
        Resolve(module, token) is { Name: nameof(Array.Empty) } method && method.DeclaringType == typeof(Array);

    private static MethodBase? Resolve(Module module, int token)
    {
        // A method of a generic type needs the arguments of its caller. Neither method above is one.
        try { return module.ResolveMethod(token); }
        catch (Exception e) when (e is ArgumentException or BadImageFormatException or IOException or TypeLoadException)
        {
            return null;
        }
    }

    /// <summary>ECMA-335, partition III. <c>switch</c> has a variable size.</summary>
    private static int OperandSize(int op) => op switch
    {
        >= 0x0E and <= 0x13 or 0x1F or (>= 0x2B and <= 0x37) or 0xDE => 1,
        0xFE12 or 0xFE19 => 1,
        0xFE09 or 0xFE0A or 0xFE0B or 0xFE0C or 0xFE0D or 0xFE0E => 2,
        0x20 or 0x22 or (>= 0x27 and <= 0x29) or (>= 0x38 and <= 0x44) or (>= 0x6F and <= 0x75) or 0x79 => 4,
        (>= 0x7B and <= 0x81) or 0x8C or 0x8D or 0x8F or (>= 0xA3 and <= 0xA5) or 0xC2 or 0xC6 or 0xD0 or 0xDD => 4,
        0xFE06 or 0xFE07 or 0xFE15 or 0xFE16 or 0xFE1C => 4,
        0x21 or 0x23 => 8,
        _ => 0,
    };
}
