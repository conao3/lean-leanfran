using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.ExceptionServices;
using System.Runtime.Loader;
using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Threading;

namespace Leanfran.Cli;

/// <summary>Ends the command with an exit code of docs/add-language.md.</summary>
internal sealed class ExitException(int code, string message) : Exception(message)
{
    internal const int Usage = 252, Content = 254, Environment = 255;

    internal int Code { get; } = code;
}

internal static class Program
{
    private const string Install = $"install leanfran {LeanfranVersion.Version} and the NuGet package Leanfran of the same version";

    private static int Main(string[] args)
    {
        Console.InputEncoding = Console.OutputEncoding = new UTF8Encoding(false);
        try
        {
            Console.Out.WriteLine(Run(args));
            return 0;
        }
        catch (ExitException e)
        {
            Console.Error.WriteLine(e.Message);
            return e.Code;
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException)
        {
            Console.Error.WriteLine($"leanfran: {e.Message}");
            return ExitException.Content;
        }
    }

    private static string Run(string[] args)
    {
        const string usage = "usage: leanfran-csharp <command>";
        string command = args.FirstOrDefault() ?? throw new ExitException(ExitException.Usage, usage);
        switch (command)
        {
            case "--version": return LeanfranVersion.Version;
            case "-h" or "--help": return usage;
            case "scan" or "translate": break;
            case "sync" or "check" or "status":
                throw new ExitException(ExitException.Environment,
                    $"leanfran: the leanfran compiler that ran this module tool is older than leanfran-csharp {LeanfranVersion.Version}; {Install}");
            default: throw new ExitException(ExitException.Usage, $"leanfran: unknown command '{command}'");
        }
        if (args is [_, "-h" or "--help"]) return $"usage: leanfran-csharp {command}";
        CheckCompiler();
        if (args.Length > 1)
            throw new ExitException(ExitException.Usage, $"leanfran: unknown option '{args[1]}' for {command}");
        JsonObject input = Input(command, out string root);
        LoadRoslyn();
        return Execute(command, root, input);
    }

    // Roslyn is resolved when this method is compiled, so it must not be inlined into its caller.
    [MethodImpl(MethodImplOptions.NoInlining)]
    private static string Execute(string command, string root, JsonObject input)
    {
        JsonObject? result = null;
        ExceptionDispatchInfo? error = null;
        // The trees of long expressions are deep.
        Thread thread = new(() =>
        {
            try { result = command == "scan" ? Scanner.Scan(root, input) : Scanner.Translate(root, input); }
            catch (Exception e) { error = ExceptionDispatchInfo.Capture(e); }
        }, 256 << 20);
        thread.Start();
        thread.Join();
        error?.Throw();
        return result!.ToJsonString();
    }

    private static void CheckCompiler()
    {
        foreach (var (name, label, expected) in ((string, string, string)[])[
            ("VERSION", "release", LeanfranVersion.Version),
            ("GENERATOR_VERSION", "generator", LeanfranVersion.GeneratorVersion),
            ("LEAN_VERSION", "Lean", LeanfranVersion.LeanVersion)])
        {
            string actual = Environment.GetEnvironmentVariable("LEANFRAN_" + name) ?? throw new ExitException(
                ExitException.Environment, "leanfran: run leanfran --lang csharp sync, check or status in the C# project");
            if (actual != expected)
                throw new ExitException(ExitException.Environment,
                    $"leanfran: compiler {label} version \"{actual}\", expected {expected}; {Install}");
        }
    }

    private static JsonObject Input(string command, out string root)
    {
        JsonNode? input;
        try { input = JsonNode.Parse(Console.In.ReadToEnd()); }
        catch (JsonException e)
        {
            throw new ExitException(ExitException.Usage, $"leanfran: the input of {command} is not JSON: {e.Message}");
        }
        if (input is not JsonObject request || request["root"] is not JsonValue value || !value.TryGetValue(out string? path))
            throw new ExitException(ExitException.Usage, $"leanfran: the input of {command} must be an object with the string \"root\"");
        if (!Directory.Exists(path)) throw new ExitException(ExitException.Content, $"leanfran: not a directory: {path}");
        root = path;
        return request;
    }

    /// <summary>Loads Roslyn from the SDK of the running .NET, so that the package needs no dependency.</summary>
    private static void LoadRoslyn()
    {
        // <dotnet>/shared/Microsoft.NETCore.App/<version>/System.Private.CoreLib.dll
        string runtime = Path.GetDirectoryName(typeof(object).Assembly.Location)!;
        string sdks = Path.GetFullPath(Path.Combine(runtime, "../../../sdk"));
        int major = Environment.Version.Major;
        // An older SDK also works, for a runtime that was installed without its SDK.
        string directory = (Directory.Exists(sdks) ? Directory.GetDirectories(sdks) : [])
            .Select(path => (Path: Path.Combine(path, "Roslyn", "bincore"), Version: SdkVersion(Path.GetFileName(path))))
            .Where(sdk => sdk.Version.Major is >= 10 && sdk.Version.Major <= major
                && File.Exists(Path.Combine(sdk.Path, "Microsoft.CodeAnalysis.CSharp.dll")))
            .OrderBy(sdk => sdk.Version).Select(sdk => sdk.Path).LastOrDefault()
            ?? throw new ExitException(ExitException.Environment,
                $"leanfran: no .NET {major} SDK in {sdks}; install the .NET SDK, which has the C# compiler that reads the sources");
        AssemblyLoadContext.Default.Resolving += (context, name) =>
        {
            string path = Path.Combine(directory, name.Name + ".dll");
            return File.Exists(path) ? context.LoadFromAssemblyPath(path) : null;
        };
    }

    private static Version SdkVersion(string name) =>
        Version.TryParse(name.Split('-')[0], out Version? version) ? version : new Version(0, 0);
}
