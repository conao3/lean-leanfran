using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Xml;
using System.Xml.Linq;

namespace Leanfran.Cli;

/// <summary>
/// The settings of a project file that change the meaning of its sources. MSBuild does not run, so a setting with a
/// condition or a reference to a property is unknown. No setting depends on where the project is.
/// </summary>
internal sealed class Project
{
    private static readonly string[] SdkUsings = ["System", "System.Collections.Generic", "System.IO", "System.Linq",
        "System.Net.Http", "System.Threading", "System.Threading.Tasks"];

    /// <summary>The conditions of a release build for .NET 10.</summary>
    internal static readonly string[] ReleaseSymbols = [
        "TRACE", "RELEASE", "NET", "NETCOREAPP", "NET10_0",
        .. Enumerable.Range(5, 6).Select(n => $"NET{n}_0_OR_GREATER"),
        .. ((string[])["1_0", "1_1", "2_0", "2_1", "2_2", "3_0", "3_1"]).Select(n => $"NETCOREAPP{n}_OR_GREATER")];

    /// <summary>The directory of the project relative to the root, empty or with a slash at its end.</summary>
    internal string Prefix { get; }

    /// <summary><c>CheckForOverflowUnderflow</c>, or <c>null</c> if it is unknown.</summary>
    internal bool? Checked { get; private set; } = false;

    internal SortedSet<string> Symbols { get; } = new(ReleaseSymbols, StringComparer.Ordinal);

    /// <summary>The symbols that some builds define, or <c>null</c> if any symbol can be one of them.</summary>
    internal HashSet<string>? UnknownSymbols { get; private set; } = [];

    /// <summary>The source of the global usings that the project adds.</summary>
    internal string Usings { get; private set; } = "";

    /// <summary>Why the files of the project are unknown.</summary>
    internal string? Problem { get; set; }

    /// <summary>The project file, or <c>null</c> for sources without one.</summary>
    internal string? File { get; private init; }

    private readonly string root;
    private readonly string directory;
    private readonly List<(bool Include, Regex Pattern)> items = [];
    private readonly SortedSet<string> usings = new(StringComparer.Ordinal);
    private bool defaultItems = true;
    private bool? implicitUsings = false;

    /// <summary>The files without a project file, whose settings are unknown.</summary>
    internal static Project None(string root, string? problem = null) => new(root, "") { Checked = null, Problem = problem };

    private Project(string root, string prefix)
    {
        Prefix = prefix;
        this.root = Path.GetFullPath(root);
        directory = Path.GetFullPath(Path.Combine(root, prefix));
    }

    internal static Project Read(string root, string prefix, string file)
    {
        Project project = new(root, prefix) { File = file };
        // The order of Microsoft.Common.props, the project and Microsoft.Common.targets.
        if (Above(project.directory, "Directory.Build.props") is { } props) project.Evaluate(props, false, 0);
        project.Evaluate(file, false, 0);
        if (Above(project.directory, "Directory.Build.targets") is { } targets) project.Evaluate(targets, false, 0);
        if (project.implicitUsings is null) project.Problem ??= "the ImplicitUsings of the project are unknown";
        if (project.implicitUsings is true) project.usings.UnionWith(SdkUsings.Select(name => $"global using global::{name};"));
        project.Usings = string.Join('\n', project.usings);
        return project;
    }

    private static string? Above(string directory, string name)
    {
        for (DirectoryInfo? dir = new(directory); dir is not null; dir = dir.Parent)
            if (System.IO.File.Exists(Path.Combine(dir.FullName, name))) return Path.Combine(dir.FullName, name);
        return null;
    }

    private void Evaluate(string file, bool conditional, int depth)
    {
        XElement? root;
        // XDocument does not resolve external entities.
        try { root = XDocument.Load(file).Root; }
        catch (XmlException e)
        {
            throw new ExitException(ExitException.Content, $"leanfran: {Path.GetFileName(file)}: {e.Message}");
        }
        foreach (XElement element in root!.Elements()) Evaluate(element, Path.GetDirectoryName(file)!, conditional, depth);
    }

    private void Evaluate(XElement element, string directory, bool conditional, int depth)
    {
        conditional |= element.Attribute("Condition") is not null;
        switch (element.Name.LocalName)
        {
            case "PropertyGroup":
                foreach (XElement property in element.Elements())
                    Property(property.Name.LocalName, property.Value.Trim(), conditional || property.Attribute("Condition") is not null);
                break;
            case "ItemGroup":
                foreach (XElement item in element.Elements())
                    Item(item, conditional || item.Attribute("Condition") is not null);
                break;
            case "Choose" or "When" or "Otherwise" or "ImportGroup":
                bool branch = element.Name.LocalName != "ImportGroup" || conditional;
                foreach (XElement child in element.Elements()) Evaluate(child, directory, branch, depth);
                break;
            case "Import":
                string path = ((string?)element.Attribute("Project") ?? "").Replace("$(MSBuildThisFileDirectory)", "").Replace('\\', '/');
                string target = Path.Combine(directory, path);
                if (element.Attribute("Sdk") is null && depth < 16 && !Dynamic(path) && System.IO.File.Exists(target))
                {
                    Evaluate(target, conditional, depth + 1);
                    break;
                }
                Checked = null;
                UnknownSymbols = null;
                break;
        }
    }

    /// <summary>The value needs an evaluation by MSBuild.</summary>
    private static bool Dynamic(string value) => value.Contains("$(") || value.Contains("@(") || value.Contains("%(");

    private static bool? Switch(string value, string on = "true", string off = "false") =>
        value.Length == 0 || value.Equals("false", StringComparison.OrdinalIgnoreCase) || value.Equals(off, StringComparison.OrdinalIgnoreCase) ? false
        : value.Equals("true", StringComparison.OrdinalIgnoreCase) || value.Equals(on, StringComparison.OrdinalIgnoreCase) ? true : null;

    private static bool? Assign(bool? old, bool? value, bool conditional) => conditional && value != old ? null : value;

    private void Property(string name, string value, bool conditional)
    {
        // The names of properties ignore case.
        switch (name.ToLowerInvariant())
        {
            case "checkforoverflowunderflow":
                Checked = Assign(Checked, Switch(value), conditional);
                break;
            case "implicitusings":
                implicitUsings = Assign(implicitUsings, Switch(value, "enable", "disable"), conditional);
                break;
            case "enabledefaultcompileitems" or "enabledefaultitems":
                if (conditional || Switch(value) is not { } enabled) Problem ??= "the Compile items of the project are unknown";
                else defaultItems &= enabled;
                break;
            case "defineconstants":
                Define(value, conditional);
                break;
        }
    }

    private void Define(string value, bool conditional)
    {
        string added = Regex.Replace(value, @"\$\(DefineConstants\)", "", RegexOptions.IgnoreCase);
        string[] symbols = added.Split([';', ',', ' ', '\n', '\r', '\t'], StringSplitOptions.RemoveEmptyEntries);
        if (Dynamic(added)) UnknownSymbols = null;
        else if (conditional) UnknownSymbols?.UnionWith(symbols);
        else
        {
            // A value without $(DefineConstants) drops the earlier symbols. The SDK adds its own after the project.
            if (added.Length == value.Length) Symbols.IntersectWith(ReleaseSymbols);
            Symbols.UnionWith(symbols);
        }
    }

    private void Item(XElement item, bool conditional)
    {
        string name = item.Name.LocalName;
        if (name is not ("Compile" or "Using")) return;
        foreach (string action in (string[])["Include", "Remove"])
        {
            if (item.Attribute(action)?.Value is not { } value) continue;
            if (conditional || Dynamic(value) || item.Attribute("Exclude") is not null)
            {
                Problem ??= $"the {name} items of the project are unknown";
                continue;
            }
            foreach (string part in value.Split(';', StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries))
            {
                if (name == "Compile") items.Add((action == "Include", Glob(part.Replace('\\', '/'))));
                else if (action == "Include") usings.Add(Using(item, part));
                else usings.Remove(Using(item, part));
            }
        }
    }

    private static string Using(XElement item, string name)
    {
        string? Metadata(string key) => (string?)item.Attribute(key) ?? (string?)item.Elements().FirstOrDefault(e => e.Name.LocalName == key);
        return Metadata("Alias") is { Length: > 0 } alias ? $"global using {alias} = global::{name};"
            : $"global using {(Switch(Metadata("Static") ?? "") is true ? "static " : "")}global::{name};";
    }

    private Regex Glob(string pattern)
    {
        // A path above the project directory keeps its `..`, as in Path.GetRelativePath.
        string full = Path.GetFullPath(Path.Combine(directory, pattern));
        if (!full.StartsWith(root, StringComparison.Ordinal)) Problem ??= "the project compiles files outside the root";
        string path = Path.GetRelativePath(directory, full).Replace('\\', '/');
        StringBuilder regex = new("^");
        for (int i = 0; i < path.Length; i++)
        {
            if (path.AsSpan(i).StartsWith("**/")) { regex.Append("(?:.*/)?"); i += 2; }
            else if (path.AsSpan(i).StartsWith("**")) { regex.Append(".*"); i++; }
            else if (path[i] == '*') regex.Append("[^/]*");
            else if (path[i] == '?') regex.Append("[^/]");
            else regex.Append(Regex.Escape(path[i].ToString()));
        }
        return new(regex.Append('$').ToString(), RegexOptions.CultureInvariant);
    }

    /// <summary>Whether the project compiles a file, whose path is relative to its directory.</summary>
    internal bool Compiles(string path)
    {
        bool included = defaultItems && !path.StartsWith("../", StringComparison.Ordinal);
        foreach (var (include, pattern) in items)
            if (pattern.IsMatch(path)) included = include;
        return included;
    }

    internal bool IncludesAbove => items.Any(item => item.Include && item.Pattern.ToString().StartsWith(@"^\.\./", StringComparison.Ordinal));
}
