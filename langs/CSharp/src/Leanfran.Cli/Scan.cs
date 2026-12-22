using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.Json.Nodes;
using System.Text.RegularExpressions;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp;
using Microsoft.CodeAnalysis.CSharp.Syntax;
using Microsoft.CodeAnalysis.Text;

namespace Leanfran.Cli;

/// <summary>Finds the <c>Lean.Block</c> calls of a project without running or building it.</summary>
internal sealed class Scanner
{
    /// <summary>The declaration that the calls refer to, in place of the package.</summary>
    internal const string Declaration = """
        namespace Leanfran
        {
            public static class Lean
            {
                public static string Block(string name, string source, string[] uses = null) => source;
            }
        }
        """;

    // The conditions of a release build for .NET 10. Another configuration can select other blocks, which are then stale.
    private static readonly CSharpParseOptions Options =
        new(LanguageVersion.Preview, DocumentationMode.None, preprocessorSymbols: Project.ReleaseSymbols);

    private readonly List<SourceFile> files = [];
    private readonly CSharpCompilation compilation;
    private readonly JsonArray blocks = [];
    private readonly HashSet<string> ids = [];
    private readonly HashSet<string> outputs = [];
    private readonly List<(string Id, SourceFile File, int Position)> references = [];

    internal static JsonObject Scan(string root, JsonObject input)
    {
        Scanner scanner = Read(root, input["config"], out string[] paths);
        foreach (SourceFile file in scanner.files) scanner.ReadBlocks(file);
        foreach (var (id, file, position) in scanner.references)
            if (!scanner.ids.Contains(id)) throw file.Error(position, $"unknown Lean block {id}");
        JsonArray functions = new ModelSet(root, scanner.files).Rows(scanner.blocks);
        return new()
        {
            ["format"] = 1,
            ["scope"] = new JsonArray([.. paths.Select(path => (JsonNode)(path.Length == 0 ? "." : path))]),
            ["inputs"] = "",
            ["proof_inputs"] = "",
            ["blocks"] = scanner.blocks,
            ["workspace"] = new JsonArray(),
            ["files"] = new JsonArray(),
            ["stray"] = new JsonArray(),
            ["functions"] = functions,
        };
    }

    internal static JsonObject Translate(string root, JsonObject input)
    {
        Scanner scanner = Read(root, input["config"], out _);
        JsonArray scanned = input["scan"]?["blocks"] as JsonArray ?? [];
        return new ModelSet(root, scanner.files).Translate(input["blocks"] as JsonObject ?? [], [.. scanned.Select(b => (string)b!["origin"]!["file"]!)]);
    }

    private static Scanner Read(string root, JsonNode? config, out string[] paths)
    {
        paths = config?["paths"] is JsonArray configured
            ? [.. configured.Select(path => string.Join('/', Segments((string)path!)))] : [""];
        return new(root, paths);
    }

    /// <summary>Whether the text can have a marked method.</summary>
    internal static bool HasModels(SourceFile file) =>
        file.Text.ToString() is var text && (text.Contains("LeanModel", StringComparison.Ordinal) || text.Contains("LeanEnsure", StringComparison.Ordinal));

    private Scanner(string root, string[] paths)
    {
        SortedSet<string> found = new(StringComparer.Ordinal);
        foreach (string path in paths)
        {
            DirectoryInfo directory = new(Path.Combine(root, path));
            if (!directory.Exists) throw new ExitException(ExitException.Content, $"leanfran: not a directory: {path}");
            Find(directory, path.Length == 0 ? "" : path + "/", found);
        }
        foreach (string path in found) files.Add(Read(root, path));
        // The names in a call can come from a global using or a type of another file. References to packages are not
        // resolved, which has no effect on literals.
        compilation = CSharpCompilation.Create("Scan",
            [CSharpSyntaxTree.ParseText(Declaration, Options), .. files.Select(file => file.Tree)],
            [MetadataReference.CreateFromFile(typeof(object).Assembly.Location)]);
    }

    private static IEnumerable<string> Segments(string path) =>
        path.Split('/').Where(part => part.Length > 0 && part != ".");

    internal static void Find(DirectoryInfo directory, string prefix, SortedSet<string> found)
    {
        foreach (FileSystemInfo entry in directory.EnumerateFileSystemInfos())
        {
            if (entry.Name.StartsWith('.') || entry.LinkTarget is not null) continue;
            if (entry is not DirectoryInfo child)
            {
                if (entry.Name.EndsWith(".cs", StringComparison.Ordinal)) found.Add(prefix + entry.Name);
            }
            else if (entry.Name is not ("bin" or "obj" or "_Lean" or "node_modules"))
            {
                Find(child, prefix + entry.Name + "/", found);
            }
        }
    }

    internal static SourceFile Read(string root, string path)
    {
        byte[] bytes = File.ReadAllBytes(Path.Combine(root, path));
        int start = bytes.AsSpan().StartsWith(Encoding.UTF8.Preamble) ? Encoding.UTF8.Preamble.Length : 0;
        SourceFile Parse(string source)
        {
            SourceText text = SourceText.From(source, Encoding.UTF8);
            return new(path, text, CSharpSyntaxTree.ParseText(text, Options, path));
        }
        try
        {
            return Parse(new UTF8Encoding(false, throwOnInvalidBytes: true).GetString(bytes, start, bytes.Length - start));
        }
        catch (DecoderFallbackException e)
        {
            string valid = Encoding.UTF8.GetString(bytes, start, e.Index);
            throw Parse(valid).Error(valid.Length, "invalid UTF-8");
        }
    }

    private void ReadBlocks(SourceFile file)
    {
        if (!file.Text.ToString().Contains("Block", StringComparison.Ordinal)) return;
        // The parser can drop a block after an error, and `sync` would then remove its code. CS1029 is `#error`.
        Diagnostic? error = file.Tree.GetDiagnostics()
            .FirstOrDefault(d => d.Severity == DiagnosticSeverity.Error && d.Id != "CS1029");
        if (error is not null) throw file.Error(error.Location.SourceSpan.Start, $"{error.Id}: {error.GetMessage()}");
        SemanticModel model = compilation.GetSemanticModel(file.Tree);
        foreach (var call in file.Tree.GetRoot().DescendantNodes().OfType<InvocationExpressionSyntax>())
            if (IsBlock(file, model, call)) ReadBlock(file, call);
    }

    private static string FullName(ISymbol symbol) => symbol.ToDisplayString();

    private static bool IsBlock(SourceFile file, SemanticModel model, InvocationExpressionSyntax call)
    {
        SimpleNameSyntax? method = call.Expression switch
        {
            MemberAccessExpressionSyntax access => access.Name,
            SimpleNameSyntax name => name,
            _ => null,
        };
        if (method?.Identifier.ValueText != "Block") return false;
        SymbolInfo info = model.GetSymbolInfo(call);
        if ((info.Symbol ?? info.CandidateSymbols.FirstOrDefault()) is { } symbol)
            return symbol.ContainingType is { } type && FullName(type) == "Leanfran.Lean";
        if (call.Expression is not MemberAccessExpressionSyntax { Expression: var receiver }) return false;
        string? written = receiver switch
        {
            MemberAccessExpressionSyntax access => access.Name.Identifier.ValueText,
            AliasQualifiedNameSyntax alias => alias.Name.Identifier.ValueText,
            SimpleNameSyntax name => name.Identifier.ValueText,
            _ => null,
        };
        if (written != "Lean") return false;
        SymbolInfo owner = model.GetSymbolInfo(receiver);
        ISymbol? other = owner.Symbol ?? owner.CandidateSymbols.FirstOrDefault(s => FullName(s) != "Leanfran.Lean");
        if (other is not null)
            throw file.Error(receiver.SpanStart, $"'{receiver}' can refer to {FullName(other)}; write global::Leanfran.Lean.Block");
        // The project file can have the `using`.
        return true;
    }

    private void ReadBlock(SourceFile file, InvocationExpressionSyntax call)
    {
        int position = call.SpanStart;
        ExpressionSyntax[] arguments = Arguments(file, call);
        Literal name = new(file, arguments[0]);
        if (name.Text.Length == 0 || !char.IsAsciiLetter(name.Text[0]) || !name.Text.All(c => char.IsAsciiLetterOrDigit(c) || c == '_'))
            throw file.Error(arguments[0].SpanStart, "the name of a Lean block needs a letter, then letters, digits and underscores");
        Literal source = new(file, arguments[1]);
        Literal[] uses = arguments.Length > 2 ? [.. Elements(file, arguments[2]).Select(e => new Literal(file, e))] : [];

        string directory = file.Path[..(file.Path.LastIndexOf('/') + 1)];
        string id = directory + name.Text;
        string stem = string.Concat(name.Text.Split('_', StringSplitOptions.RemoveEmptyEntries)
            .Select(part => char.ToUpperInvariant(part[0]) + part[1..]));
        string output = $"{directory}_Lean/{stem}.g.cs";
        if (!outputs.Add(output.ToLowerInvariant())) throw file.Error(position, $"duplicate Lean block {id}");
        ids.Add(id);
        string space = string.Join('.', call.Ancestors().OfType<BaseNamespaceDeclarationSyntax>().Reverse()
            .SelectMany(n => n.Name.DescendantTokens()).Where(t => t.IsKind(SyntaxKind.IdentifierToken)).Select(t => t.ValueText));
        string type = space.Length == 0 ? stem : $"{space}.{stem}";
        if (!IsClass(type))
            throw file.Error(position, $"the Lean block {id} cannot generate the class {type}; use ASCII names that are not keywords, outside Leanfran and System");
        if (compilation.Assembly.GetTypeByMetadataName(type) is not null)
            throw file.Error(position, $"the class {type} of the Lean block {id} has the name of another type");

        List<string> used = [];
        for (int i = 0; i < uses.Length; i++)
        {
            int at = Elements(file, arguments[2])[i].SpanStart;
            string reference = Resolve(directory, uses[i].Text) ?? throw file.Error(at, $"invalid reference {uses[i].Text}");
            references.Add((reference, file, at));
            if (!used.Contains(reference)) used.Add(reference);
        }
        string module = Module(id);
        string hash = BlockHash.Of(space, name.Text, uses.Select(use => use.Text), source.Text);
        JsonObject job = new()
        {
            ["as"] = stem,
            ["block"] = id,
            ["block_hash"] = hash,
            ["block_output"] = output,
            ["type_group"] = "LeanCSharpEmbed",
        };
        if (space.Length > 0) job["path"] = space;
        var (line, column) = file.Locate(position);
        blocks.Add(new JsonObject
        {
            ["name"] = id,
            ["module"] = module,
            ["path"] = module.Replace('.', '/') + ".lean",
            ["prelude"] = string.Concat(used.Select(use => $"import {Module(use)}\n")),
            ["needs_models"] = Regex.IsMatch(source.Text, @"^\s*import\s+LeanCSharpModels?\b", RegexOptions.Multiline),
            ["text"] = source.Text,
            ["postlude"] = "",
            ["map"] = source.Map,
            ["origin"] = new JsonObject { ["file"] = file.Path, ["line"] = line, ["column"] = column },
            ["uses"] = new JsonArray([.. used.Select(use => (JsonNode)use)]),
            ["hash"] = hash,
            ["job"] = job,
            ["output"] = new JsonObject { ["file"] = output },
        });
    }

    /// <summary>LeanCSharp.className, for an error at the block.</summary>
    private static bool IsClass(string type)
    {
        string[] parts = type.Split('.');
        return parts[0] is not ("Leanfran" or "System") && parts.All(part =>
            SyntaxFacts.GetKeywordKind(part) == SyntaxKind.None && !char.IsAsciiDigit(part[0])
            && part.All(c => char.IsAsciiLetterOrDigit(c) || c == '_'));
    }

    /// <summary>The arguments in the order of the parameters. The runtime reads them from the IL in this order.</summary>
    private static ExpressionSyntax[] Arguments(SourceFile file, InvocationExpressionSyntax call)
    {
        var arguments = call.ArgumentList.Arguments;
        if (arguments.Count is not (2 or 3))
            throw file.Error(call.SpanStart, "a Lean block needs a name and a source, and can have uses");
        for (int i = 0; i < arguments.Count; i++)
            if (arguments[i].NameColon is { } name && name.Name.Identifier.ValueText != ((string[])["name", "source", "uses"])[i])
                throw file.Error(arguments[i].SpanStart, "a Lean block needs its arguments in the order name, source, uses");
        return [.. arguments.Select(argument => argument.Expression)];
    }

    private static ExpressionSyntax[] Elements(SourceFile file, ExpressionSyntax uses)
    {
        InitializerExpressionSyntax? initializer = null;
        switch (uses)
        {
            case LiteralExpressionSyntax literal when literal.IsKind(SyntaxKind.NullLiteralExpression):
                return [];
            case CollectionExpressionSyntax collection when collection.Elements.All(e => e is ExpressionElementSyntax):
                return [.. collection.Elements.Select(e => ((ExpressionElementSyntax)e).Expression)];
            case ArrayCreationExpressionSyntax array:
                initializer = array.Initializer;
                break;
            case ImplicitArrayCreationExpressionSyntax array:
                initializer = array.Initializer;
                break;
        }
        return initializer is null ? throw file.Error(uses.SpanStart, "the uses of a Lean block need an array of string literals")
            : [.. initializer.Expressions];
    }

    internal static string? Resolve(string directory, string path)
    {
        List<string> parts = [.. Segments(directory)];
        foreach (string part in Segments(path))
        {
            if (part != "..") parts.Add(part);
            else if (parts.Count == 0) return null;
            else parts.RemoveAt(parts.Count - 1);
        }
        return string.Join('/', parts);
    }

    /// <summary>Hexadecimal digits keep the names of directories out of the syntax of Lean's <c>import</c>.</summary>
    private static string Module(string id) => "LeanCSharpEmbed." + string.Join('.',
        id.Split('/').Select(part => "B" + Convert.ToHexStringLower(Encoding.UTF8.GetBytes(part))));
}
