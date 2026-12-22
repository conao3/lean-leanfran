using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json.Nodes;
using System.Text.RegularExpressions;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp;
using Microsoft.CodeAnalysis.CSharp.Syntax;
using Microsoft.CodeAnalysis.Operations;

namespace Leanfran.Cli;

/// <summary>A reference to a definition of a Lean block.</summary>
internal sealed record SpecReference(string Block, string Name)
{
    /// <summary>The method of the generated class that runs the Lean definition, never a replacement.</summary>
    internal string Method => string.Concat(Name.Split('.').Select(part => char.ToUpperInvariant(part[0]) + part[1..].Replace("_", "__").Replace("'", "_q") + "_")) + "__leanfran__spec";
}

internal sealed record Contract(SpecReference? Refines, SpecReference? Requires, (string Label, SpecReference Predicate)[] Ensures)
{
    internal IEnumerable<SpecReference> References =>
        ((SpecReference?[])[Refines, Requires, .. Ensures.Select(e => e.Predicate)]).OfType<SpecReference>();

    internal string[] Labels => [.. Refines is null ? Array.Empty<string>() : ["refines"], .. Ensures.Select(e => e.Label)];
}

/// <summary>A method of a project with its bound body.</summary>
internal sealed class Method(ModelProject project, IMethodSymbol symbol, MethodDeclarationSyntax syntax, SourceFile file)
{
    internal ModelProject Project => project;
    internal IMethodSymbol Symbol => symbol;
    internal MethodDeclarationSyntax Syntax => syntax;
    internal SourceFile File => file;

    /// <summary>The methods of the type with the same name. Another one can change which method a call has.</summary>
    internal ISymbol[] Group { get; } = [.. symbol.ContainingType.GetMembers(symbol.Name)];

    internal string Id { get; } = symbol.ToDisplayString(Names);

    /// <summary>The name of the Lean definition. The overloads that are not models have their parameters in it.</summary>
    internal string Model(bool root)
    {
        string name = "LeanCSharpModel." + string.Join('.', Id.Split('.').Select(Escape));
        if (root || Group.Length == 1) return name;
        int dot = name.LastIndexOf('.') + 1;
        return $"{name[..dot]}«{symbol.ToDisplayString(Overload)}»";
    }

    private static readonly SymbolDisplayFormat Names = new(
        typeQualificationStyle: SymbolDisplayTypeQualificationStyle.NameAndContainingTypesAndNamespaces,
        memberOptions: SymbolDisplayMemberOptions.IncludeContainingType);

    private static readonly SymbolDisplayFormat Overload = new(memberOptions: SymbolDisplayMemberOptions.IncludeParameters,
        parameterOptions: SymbolDisplayParameterOptions.IncludeType | SymbolDisplayParameterOptions.IncludeParamsRefOut,
        miscellaneousOptions: SymbolDisplayMiscellaneousOptions.UseSpecialTypes);

    private static readonly HashSet<string> Keywords = [.. ("abbrev at attribute axiom by calc catch class def deriving do else end example "
        + "export extends finally for forall from fun have if import in inductive infix infixl infixr instance let local macro match mut mutual "
        + "namespace nomatch noncomputable notation opaque open partial postfix prefix private protected public return scoped section "
        + "set_option show structure suffices syntax termination_by then theorem try universe unless unsafe using variable where while with")
        .Split(' ')];

    private static string Escape(string name) =>
        name.All(c => char.IsAsciiLetterOrDigit(c) || c == '_') && !Keywords.Contains(name) ? name : $"«{name}»";
}

/// <summary>The sources of a project, bound with its settings. Analyzers, generators and MSBuild targets do not run.</summary>
internal sealed class ModelProject
{
    private static readonly SymbolDisplayFormat Signature = SymbolDisplayFormat.CSharpErrorMessageFormat
        .WithMemberOptions(SymbolDisplayMemberOptions.IncludeAccessibility | SymbolDisplayMemberOptions.IncludeContainingType
            | SymbolDisplayMemberOptions.IncludeModifiers | SymbolDisplayMemberOptions.IncludeParameters
            | SymbolDisplayMemberOptions.IncludeRef | SymbolDisplayMemberOptions.IncludeType)
        .WithParameterOptions(SymbolDisplayParameterOptions.IncludeDefaultValue | SymbolDisplayParameterOptions.IncludeModifiers
            | SymbolDisplayParameterOptions.IncludeName | SymbolDisplayParameterOptions.IncludeType)
        .AddMiscellaneousOptions(SymbolDisplayMiscellaneousOptions.IncludeNullableReferenceTypeModifier);

    private static readonly MetadataReference[] References = [..
        ((string)AppContext.GetData("TRUSTED_PLATFORM_ASSEMBLIES")!).Split(Path.PathSeparator)
            .Where(path => Path.GetDirectoryName(path) == Path.GetDirectoryName(typeof(object).Assembly.Location))
            .Select(path => MetadataReference.CreateFromFile(path))];

    private readonly Dictionary<SyntaxTree, SourceFile> files = [];
    private readonly CSharpCompilation compilation;
    private readonly Dictionary<IMethodSymbol, Method> methods = new(SymbolEqualityComparer.Default);
    private readonly Dictionary<Method, Method[]> calls = [];

    internal Project Settings { get; }

    internal ModelProject(Project settings, IEnumerable<SourceFile> sources, bool checkOverflow)
    {
        Settings = settings;
        CSharpParseOptions options = Options(settings);
        foreach (SourceFile file in sources)
        {
            SourceFile parsed = new(file.Path, file.Text, CSharpSyntaxTree.ParseText(file.Text, options, file.Path));
            Diagnostic? error = parsed.Tree.GetDiagnostics().FirstOrDefault(d => d.Severity == DiagnosticSeverity.Error && d.Id != "CS1029");
            if (error is not null) throw parsed.Error(error.Location.SourceSpan.Start, $"{error.Id}: {error.GetMessage()}");
            files[parsed.Tree] = parsed;
        }
        string[] own = [settings.Usings, Scanner.Declaration, Resource("ModelAttributes.cs"), Resource("Types.cs")];
        compilation = CSharpCompilation.Create("Models",
            [.. files.Keys, .. own.Select(text => CSharpSyntaxTree.ParseText(text, options))], References,
            new(OutputKind.DynamicallyLinkedLibrary, checkOverflow: checkOverflow, nullableContextOptions: NullableContextOptions.Enable));
    }

    private static CSharpParseOptions Options(Project settings) => new(LanguageVersion.Default, DocumentationMode.None, preprocessorSymbols: settings.Symbols);

    private static string Resource(string name)
    {
        using StreamReader reader = new(typeof(ModelProject).Assembly.GetManifestResourceStream(name)!);
        return reader.ReadToEnd();
    }

    internal IEnumerable<SourceFile> Files => files.Values;

    /// <summary>The method that a source declares, or <c>null</c>.</summary>
    internal Method? Find(IMethodSymbol symbol)
    {
        symbol = (symbol.ReducedFrom ?? symbol).OriginalDefinition;
        symbol = symbol.PartialImplementationPart ?? symbol;
        if (methods.TryGetValue(symbol, out Method? method)) return method;
        if (symbol.DeclaringSyntaxReferences.FirstOrDefault()?.GetSyntax() is not MethodDeclarationSyntax syntax
            || !files.TryGetValue(syntax.SyntaxTree, out SourceFile? file)) return null;
        return methods[symbol] = new(this, symbol, syntax, file);
    }

    /// <summary>The method at the place of one of the same sources in another compilation.</summary>
    internal Method FindAt(Method method)
    {
        SyntaxTree tree = files.Values.First(f => f.Path == method.File.Path).Tree;
        var syntax = tree.GetRoot().FindNode(method.Syntax.Span).FirstAncestorOrSelf<MethodDeclarationSyntax>()!;
        return Find(compilation.GetSemanticModel(tree).GetDeclaredSymbol(syntax)!)!;
    }

    internal IEnumerable<(Method Method, Contract? Contract)> Marked(IReadOnlySet<string> scanned)
    {
        foreach (SourceFile file in files.Values.Where(f => scanned.Contains(f.Path) && Scanner.HasModels(f)))
        {
            SemanticModel model = compilation.GetSemanticModel(file.Tree);
            foreach (var syntax in file.Tree.GetRoot().DescendantNodes().OfType<MethodDeclarationSyntax>())
            {
                if (model.GetDeclaredSymbol(syntax) is not { } symbol) continue;
                foreach (AttributeSyntax attribute in syntax.AttributeLists.SelectMany(l => l.Attributes))
                {
                    string name = attribute.Name.ToString();
                    if (Regex.IsMatch(name, @"(^|[.:])Lean(Model|Ensure)(Attribute)?$") && model.GetTypeInfo(attribute).Type is null or IErrorTypeSymbol)
                        throw file.Error(attribute.SpanStart, $"the attribute {name} is unknown; add 'using Leanfran;'");
                }
                AttributeData[] marks = [.. symbol.GetAttributes().Where(a =>
                    a.AttributeClass?.ToDisplayString() is "Leanfran.LeanModelAttribute" or "Leanfran.LeanEnsureAttribute")];
                if (marks.Length == 0 || !SymbolEqualityComparer.Default.Equals(symbol.PartialImplementationPart ?? symbol, symbol)) continue;
                if (symbol is not { IsStatic: true, DeclaredAccessibility: Accessibility.Public })
                    throw file.Error(syntax.Identifier.SpanStart, $"the model {symbol.Name} must be a public static method");
                yield return (Find(symbol)!, ReadContract(file, marks));
            }
        }
    }

    /// <returns><c>null</c> for an invalid contract.</returns>
    private static Contract? ReadContract(SourceFile file, AttributeData[] marks)
    {
        string directory = file.Path[..(file.Path.LastIndexOf('/') + 1)];
        SpecReference? refines = null, requires = null;
        List<(string, SpecReference)> ensures = [];
        bool valid = true;
        SpecReference? Reference(object? value)
        {
            // The dots of a relative path come before those of the Lean name.
            Match match = Regex.Match(value as string ?? "", @"^((?:[^/]+/)*)([A-Za-z][A-Za-z0-9_]*)\.([A-Za-z_][A-Za-z0-9_']*(?:\.[A-Za-z_][A-Za-z0-9_']*)*)$");
            string? block = match.Success ? Scanner.Resolve(directory, match.Groups[1].Value + match.Groups[2].Value) : null;
            valid &= block is not null;
            return block is null ? null : new(block, match.Groups[3].Value);
        }
        foreach (AttributeData mark in marks)
        {
            if (mark.AttributeClass!.Name == "LeanModelAttribute")
            {
                foreach (var (name, value) in mark.NamedArguments)
                    if (name == "Refines") refines = Reference(value.Value);
                    else requires = Reference(value.Value);
            }
            else if (mark.ConstructorArguments is [{ Value: string label }, { Value: string predicate }]
                && Regex.IsMatch(label, "^[a-z][A-Za-z0-9_]*$") && label != "refines" && !ensures.Any(e => e.Item1 == label)
                && Reference(predicate) is { } reference) ensures.Add((label, reference));
            else valid = false;
        }
        return valid && (refines is not null || ensures.Count > 0) ? new(refines, requires, [.. ensures]) : null;
    }

    internal IMethodBodyOperation Body(Method method) =>
        (IMethodBodyOperation)compilation.GetSemanticModel(method.Syntax.SyntaxTree).GetOperation(method.Syntax)!;

    private Method[] Calls(Method method)
    {
        if (calls.TryGetValue(method, out Method[]? found)) return found;
        return calls[method] = method.Syntax.Body is null && method.Syntax.ExpressionBody is null ? [] : [.. Body(method).Descendants()
            .OfType<IInvocationOperation>().Select(call => Find(call.TargetMethod)).OfType<Method>().Distinct()];
    }

    /// <summary>The method and those that it reaches, each after the ones that it calls.</summary>
    internal List<Method> Reachable(Method root)
    {
        List<Method> order = [];
        HashSet<Method> seen = [root];
        Stack<(Method Method, int Next)> stack = new([(root, 0)]);
        while (stack.TryPop(out var top))
        {
            Method[] next = Calls(top.Method);
            if (top.Next == next.Length)
            {
                order.Add(top.Method);
                continue;
            }
            stack.Push((top.Method, top.Next + 1));
            if (seen.Add(next[top.Next])) stack.Push((next[top.Next], 0));
        }
        return order;
    }

    /// <summary>Why the method cannot be translated, apart from its operations.</summary>
    internal void CheckMethod(Method method)
    {
        if (Settings.Problem is { } problem) throw new Unsupported(problem);
        if (UnknownSymbol(method) is { } symbol) throw new Unsupported($"the condition {symbol} has a value that depends on the build");
        SemanticModel model = compilation.GetSemanticModel(method.Syntax.SyntaxTree);
        Diagnostic? error = model.GetDiagnostics(method.Syntax.Span).FirstOrDefault(d => d.Severity == DiagnosticSeverity.Error);
        if (error is not null)
            throw new Unsupported($"{error.Id}: {error.GetMessage()}", method.Syntax.FindNode(error.Location.SourceSpan));
        // The real type of a parameter from a package or from generated code could accept the arguments of a call.
        foreach (IInvocationOperation call in Body(method).Descendants().OfType<IInvocationOperation>())
            if (Find(call.TargetMethod) is { } target && target.Group.OfType<IMethodSymbol>().SelectMany(m => m.Parameters).Any(p => p.Type.TypeKind == TypeKind.Error))
                throw new Unsupported($"the method {target.Symbol.Name} has an overload with an unknown type", call.Syntax);
    }

    /// <summary>The conditions in the files that declare the types of the methods, or that can declare another part of them.</summary>
    internal SortedSet<string> Conditions(IEnumerable<Method> reachable)
    {
        SortedSet<string> found = new(StringComparer.Ordinal);
        string[] types = [.. reachable.Select(m => m.Symbol.ContainingType.Name).Distinct()];
        foreach (SourceFile file in files.Values)
        {
            CompilationUnitSyntax root = (CompilationUnitSyntax)file.Tree.GetRoot();
            if (!root.ContainsDirectives) continue;
            string text = file.Text.ToString();
            if (!types.Any(type => Regex.IsMatch(text, $@"\b{Regex.Escape(type)}\b"))) continue;
            for (DirectiveTriviaSyntax? directive = root.GetFirstDirective(); directive is not null; directive = directive.GetNextDirective())
                if (directive is ConditionalDirectiveTriviaSyntax condition)
                    found.UnionWith(condition.Condition.DescendantNodesAndSelf().OfType<IdentifierNameSyntax>().Select(n => n.Identifier.ValueText));
        }
        return found;
    }

    private string? UnknownSymbol(Method method) =>
        Conditions([method]).FirstOrDefault(symbol => Settings.UnknownSymbols?.Contains(symbol) ?? true);

    /// <summary>
    /// The bound meaning of a method: its signature, the other methods of its name, its tokens, and the type, the target and
    /// the overflow context of each operation. It has no path, so a copy of the project has the same.
    /// </summary>
    internal IEnumerable<string> Meaning(Method method)
    {
        INamedTypeSymbol type = method.Symbol.ContainingType;
        yield return method.Symbol.ToDisplayString(Signature);
        yield return string.Join('\n', method.Group.Select(m => m.ToDisplayString(Signature)).Order(StringComparer.Ordinal));
        yield return $"{type.TypeKind} {type.IsGenericType} {type.StaticConstructors.Any(c => !c.IsImplicitlyDeclared)}";
        yield return string.Join(' ', method.Syntax.DescendantTokens().Select(token => token.Text));
        if (method.Syntax.Body is null && method.Syntax.ExpressionBody is null) yield break;
        foreach (IOperation operation in Body(method).Descendants())
        {
            StringBuilder row = new($"{operation.Kind} {operation.Type?.ToDisplayString(Signature)}");
            if (operation.ConstantValue is { HasValue: true, Value: var value }) row.Append(FormattableString.Invariant($" = {value}"));
            row.Append(operation switch
            {
                IBinaryOperation o => $" {o.OperatorKind} {o.IsChecked} {o.IsLifted} {o.OperatorMethod?.ToDisplayString(Signature)}",
                IUnaryOperation o => $" {o.OperatorKind} {o.IsChecked} {o.IsLifted} {o.OperatorMethod?.ToDisplayString(Signature)}",
                IConversionOperation o => $" {o.IsChecked} {o.IsImplicit} {o.OperatorMethod?.ToDisplayString(Signature)}",
                ICompoundAssignmentOperation o => $" {o.OperatorKind} {o.IsChecked} {o.OperatorMethod?.ToDisplayString(Signature)}",
                IIncrementOrDecrementOperation o => $" {o.IsChecked} {o.OperatorMethod?.ToDisplayString(Signature)}",
                IInvocationOperation o => " " + o.TargetMethod.ToDisplayString(Signature),
                IMemberReferenceOperation o => " " + o.Member.ToDisplayString(Signature),
                IObjectCreationOperation o => " " + o.Constructor?.ToDisplayString(Signature),
                _ => "",
            });
            yield return row.ToString();
        }
    }
}

/// <summary>The marked methods of the scanned sources.</summary>
internal sealed class ModelSet
{
    /// <summary>Raise this when the translation of an unchanged method changes.</summary>
    private const string TranslatorVersion = "1";

    internal sealed record Marked(Method Method, Contract? Contract);

    private readonly string root;
    private readonly Dictionary<string, Project> projects = [];
    internal SortedDictionary<string, Marked> Functions { get; } = new(StringComparer.Ordinal);
    private readonly Dictionary<Project, ModelProject> other = [];
    private readonly Dictionary<ModelProject, SourceFile[]> sources = [];

    internal ModelSet(string root, IReadOnlyList<SourceFile> scanned)
    {
        this.root = root;
        HashSet<string> paths = [.. scanned.Select(f => f.Path)];
        foreach (Project settings in scanned.Where(Scanner.HasModels).Select(f => ProjectOf(f.Path)).Distinct())
        {
            SortedSet<string> found = new(StringComparer.Ordinal);
            if (settings.Problem is null && settings.File is not null)
            {
                string prefix = settings.IncludesAbove ? "" : settings.Prefix;
                Scanner.Find(new DirectoryInfo(Path.Combine(root, prefix)), prefix, found);
                found.RemoveWhere(path => !settings.Compiles(Path.GetRelativePath("/" + settings.Prefix, "/" + path).Replace('\\', '/')));
            }
            // A file that the project does not compile still has its methods, which are then not translated.
            HashSet<string> compiled = [.. found];
            found.UnionWith(scanned.Where(f => Scanner.HasModels(f) && ProjectOf(f.Path) == settings).Select(f => f.Path));
            if (settings.File is not null && !found.SetEquals(compiled)) settings.Problem ??= "the project does not compile every file with a model";
            if (settings.File is null) found.UnionWith(scanned.Where(f => ProjectOf(f.Path) == settings).Select(f => f.Path));
            SourceFile[] files = [.. found.Select(path => scanned.FirstOrDefault(f => f.Path == path) ?? Scanner.Read(root, path))];
            ModelProject project = new(settings, files, settings.Checked ?? false);
            sources[project] = files;
            foreach (var (method, contract) in project.Marked(paths))
                if (!Functions.TryAdd(method.Id, new(method, contract)))
                    throw method.File.Error(method.Syntax.Identifier.SpanStart, $"the model {method.Id} has the name of another model");
        }
    }

    /// <summary>The project with the nearest project file above a source.</summary>
    internal Project ProjectOf(string path)
    {
        string directory = path[..(path.LastIndexOf('/') + 1)];
        if (projects.TryGetValue(directory, out Project? found)) return found;
        string[] files = [.. Directory.GetFiles(Path.Combine(root, directory), "*.csproj")];
        return projects[directory] = files.Length switch
        {
            1 => Project.Read(root, directory, files[0]),
            0 => directory.Length > 0 ? ProjectOf(directory.TrimEnd('/')) : Project.None(root),
            _ => Project.None(root, "the directory has several project files"),
        };
    }

    /// <summary>The method in the other overflow context, for a project whose setting is unknown.</summary>
    private Method InOtherContext(Method method)
    {
        ModelProject project = method.Project;
        if (!other.TryGetValue(project.Settings, out ModelProject? twin)) other[project.Settings] = twin = new(project.Settings, sources[project], true);
        return twin.FindAt(method);
    }

    internal bool Overloaded(Method method) => method.Group.Length > 1;

    private static bool Accessible(Method method)
    {
        for (INamedTypeSymbol? type = method.Symbol.ContainingType; type is not null; type = type.ContainingType)
            if (type.DeclaredAccessibility is not (Accessibility.Public or Accessibility.Internal or Accessibility.ProtectedOrInternal)) return false;
        return true;
    }

    internal string Hash(Marked function, IReadOnlyDictionary<string, JsonObject> blocks)
    {
        Project settings = function.Method.Project.Settings;
        List<string> parts = [TranslatorVersion, settings.Checked?.ToString() ?? "unknown", string.Join(' ', settings.Symbols),
            settings.UnknownSymbols is null ? "unknown" : string.Join(' ', settings.UnknownSymbols.Order(StringComparer.Ordinal)),
            settings.Usings, settings.Problem ?? ""];
        List<Method> reachable = function.Method.Project.Reachable(function.Method);
        foreach (Method method in reachable) parts.AddRange(method.Project.Meaning(method));
        parts.AddRange(function.Method.Project.Conditions(reachable));
        // The models of the called functions have the specs of their own contracts.
        SortedSet<string> used = new(StringComparer.Ordinal);
        void Use(string name)
        {
            if (!used.Add(name) || !blocks.TryGetValue(name, out JsonObject? block)) return;
            foreach (JsonNode? use in (JsonArray)block["uses"]!) Use((string)use!);
        }
        foreach (Method method in reachable)
            if (Functions.TryGetValue(method.Id, out Marked? marked) && marked.Method == method && marked.Contract is { } contract)
                foreach (SpecReference reference in contract.References) Use(reference.Block);
        parts.AddRange(used.Select(name => $"{name} {(blocks.TryGetValue(name, out JsonObject? block) ? (string)block["hash"]! : "")}"));
        using IncrementalHash hash = IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
        foreach (string part in parts)
        {
            byte[] bytes = Encoding.UTF8.GetBytes(part);
            hash.AppendData(Encoding.ASCII.GetBytes($"{bytes.Length}:"));
            hash.AppendData(bytes);
        }
        return Convert.ToHexStringLower(hash.GetHashAndReset());
    }

    /// <summary>Whether generated code can call the method in place of its spec, if the proof succeeds.</summary>
    private bool Replaces(Marked function, IEnumerable<string> blocks) =>
        function is { Contract: { Refines: not null, Requires: null }, Method: { Symbol.Parameters.Length: > 0 } method }
        && !Overloaded(method) && Accessible(method) && method.Project.Settings.File is not null
        && blocks.All(file => ProjectOf(file) == method.Project.Settings);

    private static string BlockFile(JsonObject block) => (string)block["origin"]!["file"]!;

    /// <summary>Adds the rows of the functions, and what the generated code of the blocks needs to call them.</summary>
    internal JsonArray Rows(JsonArray blocks)
    {
        Dictionary<string, JsonObject> byName = blocks.ToDictionary(b => (string)b!["name"]!, b => (JsonObject)b!);
        JsonArray rows = [];
        Dictionary<string, SortedDictionary<string, string>> specs = [];
        foreach (var (id, function) in Functions)
        {
            var (method, contract) = function;
            var (line, column) = method.File.Locate(method.Syntax.SpanStart);
            foreach (SpecReference reference in contract?.References ?? [])
            {
                if (!specs.TryGetValue(reference.Block, out var names)) specs[reference.Block] = names = new(StringComparer.Ordinal);
                names[reference.Name] = reference.Method;
            }
            rows.Add(new JsonObject
            {
                ["id"] = id,
                ["origin"] = new JsonObject { ["file"] = method.File.Path, ["line"] = line, ["column"] = column },
                ["labels"] = new JsonArray([.. (contract?.Labels ?? ["model"]).Select(label => (JsonNode)label)]),
                ["hash"] = Hash(function, byName),
                ["data"] = new JsonObject { ["project"] = method.Project.Settings.Prefix, ["test"] = Test(function, byName) },
            });
        }
        foreach (var (name, names) in specs)
            if (byName.TryGetValue(name, out JsonObject? block))
                ((JsonObject)block["job"]!)["specs"] = new JsonObject(names.Select(n => KeyValuePair.Create(n.Key, (JsonNode?)n.Value)));
        string[] files = [.. byName.Values.Select(BlockFile)];
        foreach (var replacing in Functions.Where(f => Replaces(f.Value, files)).GroupBy(f => f.Value.Method.Project))
        {
            JsonObject hosts = [];
            foreach (var (id, function) in replacing)
                if (Host(function.Method) is { } host) hosts[id] = host;
            if (hosts.Count == 0) continue;
            SortedSet<string> conditions = replacing.Key.Conditions(replacing.SelectMany(f => replacing.Key.Reachable(f.Value.Method)).Distinct());
            JsonArray Names(bool defined) => [.. conditions.Where(c => replacing.Key.Settings.Symbols.Contains(c) == defined).Select(c => (JsonNode)c)];
            JsonObject context = new() { ["defined"] = Names(true), ["undefined"] = Names(false) };
            if (replacing.Key.Settings.Checked is { } isChecked) context["checked"] = isChecked;
            foreach (JsonObject block in byName.Values)
            {
                block["job"]!["hosts"] = hosts.DeepClone();
                block["job"]!["context"] = context.DeepClone();
            }
        }
        return rows;
    }

    private static JsonObject? Host(Method method)
    {
        try
        {
            return new()
            {
                ["parameters"] = new JsonArray([.. method.Symbol.Parameters.Select(p => (JsonNode)HostParameter.Of(p, null).Type.Json())]),
                ["result"] = HostType.Of(method.Symbol.ReturnType).Json(),
            };
        }
        catch (Unsupported) { return null; }
    }

    /// <summary>The C# expression of the random test, empty for a method that it cannot call.</summary>
    private string Test(Marked function, Dictionary<string, JsonObject> blocks)
    {
        var (method, contract) = function;
        if (contract is null || !Accessible(method)) return "";
        HostParameter[] parameters;
        try
        {
            parameters = [.. method.Symbol.Parameters.Select(p => HostParameter.Of(p, null))];
            HostType.Of(method.Symbol.ReturnType);
        }
        catch (Unsupported) { return ""; }
        if (contract.References.Any(r => !blocks.TryGetValue(r.Block, out JsonObject? block) || ProjectOf(BlockFile(block)) != method.Project.Settings)) return "";
        string Spec(SpecReference reference)
        {
            JsonNode job = blocks[reference.Block]["job"]!;
            return $"global::{(job["path"] is { } space ? (string)space! + "." : "")}{(string)job["as"]!}.{reference.Method}";
        }
        string inputs = string.Join(", ", parameters.Select(p => $"global::Leanfran.Testing.ModelInput.Of(\"{p.Symbol.Name}\", {p.Sampler})"));
        string arguments = string.Join(", ", parameters.Select((p, i) => $"({p.Type.CSharp})xs[{i}]!"));
        string ensures = string.Join(", ", contract.Ensures.Select(e => $"new(\"{e.Label}\", \"{e.Predicate.Name}\", {Spec(e.Predicate)})"));
        return $"""
                    passed &= global::Leanfran.Testing.ModelTester.Check("{method.Id}", [{inputs}],
                        static xs => {method.Symbol.ContainingType.ToDisplayString(SymbolDisplayFormat.FullyQualifiedFormat)}.@{method.Symbol.Name}({arguments}),
                        requires: {(contract.Requires is { } requires ? Spec(requires) : "null")},
                        refines: {(contract.Refines is { } refines ? Spec(refines) : "null")},
                        ensures: [{ensures}]);

            """;
    }

    /// <summary>The definitions in the order of their calls, and the error of each function without one.</summary>
    internal JsonObject Translate(JsonObject blocks, IEnumerable<string> files)
    {
        Dictionary<Method, (string Text, Unsupported? Error)> definitions = [];
        List<Method> order = [];
        Dictionary<Method, List<string>> users = [];
        JsonArray rows = [];
        foreach (var (id, function) in Functions)
        {
            var (method, contract) = function;
            List<Method> reachable = method.Project.Reachable(method);
            JsonObject row = new()
            {
                ["id"] = id,
                ["model"] = method.Model(true),
                ["dependencies"] = new JsonArray([.. reachable.Where(m => m != method && IsMarked(m)).Select(m => (JsonNode)m.Id)]),
            };
            foreach (Method m in reachable)
            {
                if (definitions.ContainsKey(m)) continue;
                try
                {
                    definitions[m] = (Definition(m, definitions), null);
                    order.Add(m);
                }
                catch (Unsupported e) { definitions[m] = ("", e); }
                catch (InsufficientExecutionStackException) { definitions[m] = ("", new Unsupported("RangeError: expression too deep")); }
            }
            Method? broken = reachable.FirstOrDefault(m => definitions[m].Error is not null);
            if (broken is null)
            {
                foreach (Method m in reachable)
                    if (users.TryGetValue(m, out var ids)) ids.Add(id);
                    else users[m] = [id];
                if (Replaces(function, files) && Host(method) is not null)
                    row["csimp"] = new JsonArray(new JsonObject { ["label"] = "refines", ["spec"] = contract!.Refines!.Name, ["extern"] = "csharp:" + id });
            }
            else
            {
                Unsupported error = definitions[method].Error ?? new Unsupported($"calls {broken.Id}, which is unextracted");
                var (line, column) = method.File.Locate(error.Node?.SyntaxTree == method.Syntax.SyntaxTree ? error.Node.SpanStart : method.Syntax.SpanStart);
                row["error"] = new JsonObject { ["file"] = method.File.Path, ["line"] = line, ["column"] = column, ["message"] = error.Message };
            }
            rows.Add(row);
        }
        if (Functions.Count == 0)
            return new() { ["format"] = 1, ["modules"] = new JsonArray(), ["aggregates"] = new JsonArray(), ["functions"] = rows };
        string imports = string.Concat(blocks.Select(b => (string)b.Value!["module"]!).Order(StringComparer.Ordinal).Select(m => $"import {m}\n"));
        JsonObject module = new()
        {
            ["module"] = "LeanCSharpModel.Project",
            ["path"] = "LeanCSharpModel/Project.lean",
            ["text"] = "import LeanCSharpLib.CSharp\n" + imports + "\n",
            ["functions"] = new JsonArray([.. Functions.Keys.Select(id => (JsonNode)id)]),
            ["parts"] = new JsonArray([.. order.Where(users.ContainsKey).Select(m => new JsonObject
            {
                ["functions"] = new JsonArray([.. users[m].Select(id => (JsonNode)id)]),
                ["text"] = definitions[m].Text,
            })]),
        };
        JsonObject aggregate = new() { ["module"] = "LeanCSharpModels", ["path"] = "LeanCSharpModels.lean", ["text"] = "import LeanCSharpModel.Project\n" };
        return new() { ["format"] = 1, ["modules"] = new JsonArray(module), ["aggregates"] = new JsonArray(aggregate), ["functions"] = rows };
    }

    private bool IsMarked(Method method) => Functions.TryGetValue(method.Id, out Marked? marked) && marked.Method == method;

    private string Definition(Method method, Dictionary<Method, (string Text, Unsupported? Error)> definitions)
    {
        method.Project.CheckMethod(method);
        if (method.Syntax.Body is null && method.Syntax.ExpressionBody is null) throw new Unsupported("the method has no body", method.Syntax);
        string Call(IMethodSymbol symbol, SyntaxNode at)
        {
            Method callee = method.Project.Find(symbol) ?? throw new Unsupported("unsupported call " + symbol.ToDisplayString(), at);
            if (!definitions.TryGetValue(callee, out var found)) throw new Unsupported($"the recursive call of {callee.Id}", at);
            if (found.Error is not null) throw new Unsupported($"calls {callee.Id}, which is unextracted", at);
            return callee.Model(IsMarked(callee));
        }
        var (parameters, arguments, result, body) = new Translator(method.Symbol, Call).Translate(method.Project.Body(method));
        if (method.Project.Settings.Checked is null)
        {
            Method twin = InOtherContext(method);
            string changed;
            string CallTwin(IMethodSymbol symbol, SyntaxNode at) =>
                method.Project.FindAt(twin.Project.Find(symbol)!) is var callee ? callee.Model(IsMarked(callee)) : "";
            try { changed = new Translator(twin.Symbol, CallTwin).Translate(twin.Project.Body(twin)).Body; }
            catch (Unsupported) { changed = ""; }
            if (changed != body)
                throw new Unsupported("the arithmetic depends on CheckForOverflowUnderflow, which is unknown; write checked or unchecked");
        }
        string name = method.Model(IsMarked(method));
        StringBuilder text = new($"def {name}{(parameters.Length > 0 ? " " : "")}{parameters} : CSharp.M {result} := do\n{body}\n");
        if (!IsMarked(method)) return text.ToString();
        Contract contract = Functions[method.Id].Contract ?? throw new Unsupported("the contract is invalid", method.Syntax);
        string Apply(string function) => arguments.Length > 0 ? $"({function} {arguments})" : function;
        string prefix = parameters.Length > 0 ? $"∀ {parameters}, " : "";
        if (contract.Requires is { } requires) prefix += $"{Apply("_root_." + requires.Name)} = true → ";
        if (contract.Refines is { } refines)
            text.Append($"def {name}.obligation.refines : Prop :=\n  {prefix}{Apply(name)} = Except.ok ({Apply("_root_." + refines.Name)} : {result})\n\n");
        foreach (var (label, predicate) in contract.Ensures)
            text.Append($"def {name}.obligation.{label} : Prop :=\n  {prefix}CSharp.Ensures {Apply(name)} {Apply("_root_." + predicate.Name)}\n\n");
        return text.ToString();
    }
}
