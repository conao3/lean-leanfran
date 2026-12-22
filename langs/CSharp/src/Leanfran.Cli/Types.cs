using System.Text.Json.Nodes;
using Microsoft.CodeAnalysis;

namespace Leanfran.Cli;

/// <summary>The Lean translation of a function stops here. The others are translated.</summary>
internal sealed class Unsupported(string message, SyntaxNode? node = null) : System.Exception(message)
{
    internal SyntaxNode? Node { get; } = node;
}

internal enum HostKind { Integer, Big, Nat, Int, Bool, Float, String, Rune, Option, Sequence }

/// <summary>A C# type of a model with its Lean type and the inputs of the random tests.</summary>
internal sealed record HostType(HostKind Kind, string CSharp, string Lean, string Sampler, HostType? Item = null)
{
    private const string Samplers = "global::Leanfran.Testing.Sampler.";

    /// <summary>The type of a program element, whose type can be annotated.</summary>
    internal static HostType Of(ITypeSymbol type, SyntaxNode? at = null)
    {
        Unsupported Reject() => new($"unsupported type {type.ToDisplayString()}", at);
        if (type.TypeKind == TypeKind.Error || type.NullableAnnotation == NullableAnnotation.Annotated) throw Reject();
        HostType Simple(HostKind kind, string lean, string name) =>
            new(kind, type.ToDisplayString(SymbolDisplayFormat.FullyQualifiedFormat), lean, Samplers + name);
        switch (type.SpecialType)
        {
            case SpecialType.System_SByte: return Simple(HostKind.Integer, "Int8", "Int8");
            case SpecialType.System_Int16: return Simple(HostKind.Integer, "Int16", "Int16");
            case SpecialType.System_Int32: return Simple(HostKind.Integer, "Int32", "Int32");
            case SpecialType.System_Int64: return Simple(HostKind.Integer, "Int64", "Int64");
            case SpecialType.System_Byte: return Simple(HostKind.Integer, "UInt8", "UInt8");
            case SpecialType.System_UInt16: return Simple(HostKind.Integer, "UInt16", "UInt16");
            case SpecialType.System_UInt32: return Simple(HostKind.Integer, "UInt32", "UInt32");
            case SpecialType.System_UInt64: return Simple(HostKind.Integer, "UInt64", "UInt64");
            case SpecialType.System_Boolean: return Simple(HostKind.Bool, "Bool", "Bool");
            case SpecialType.System_Double: return Simple(HostKind.Float, "Float", "Float");
            case SpecialType.System_Single: return Simple(HostKind.Float, "Float32", "Float32");
            case SpecialType.System_String: return Simple(HostKind.String, "String", "String");
        }
        if (type is IArrayTypeSymbol { IsSZArray: true } array) return Sequence(array.ElementType);
        if (type is not INamedTypeSymbol named) throw Reject();
        switch (named.OriginalDefinition.ToDisplayString())
        {
            case "System.Numerics.BigInteger": return Simple(HostKind.Big, "Int", "BigInteger");
            case "Leanfran.LeanInt": return Simple(HostKind.Int, "Int", "Int");
            case "Leanfran.LeanNat": return Simple(HostKind.Nat, "Nat", "Nat");
            case "System.Text.Rune": return Simple(HostKind.Rune, "Char", "Char");
            case "System.Collections.Generic.IReadOnlyList<T>" or "System.Collections.Generic.IReadOnlyList<out T>":
                return Sequence(named.TypeArguments[0]);
            case "Leanfran.LeanOption<T>":
                HostType item = Of(named.TypeArguments[0], at);
                return new(HostKind.Option, $"global::Leanfran.LeanOption<{item.CSharp}>", $"(Option {item.Lean})",
                    $"{Samplers}Option({item.Sampler})", item);
        }
        throw Reject();

        HostType Sequence(ITypeSymbol element)
        {
            HostType item = Of(element, at);
            bool array = type is IArrayTypeSymbol;
            return new(HostKind.Sequence, array ? item.CSharp + "[]" : $"global::System.Collections.Generic.IReadOnlyList<{item.CSharp}>",
                $"(Array {item.Lean})", $"{Samplers}{(array ? "Array" : "List")}({item.Sampler})", item);
        }
    }

    internal JsonObject Json()
    {
        JsonObject json = new() { ["type"] = CSharp };
        if (Item is not null) json["item"] = Item.Json();
        return json;
    }
}

/// <summary>A parameter, whose Lean type the attributes <c>LeanNatural</c> and <c>LeanInteger</c> change.</summary>
internal sealed record HostParameter(IParameterSymbol Symbol, HostType Type, string Lean, string Sampler)
{
    internal static HostParameter Of(IParameterSymbol symbol, SyntaxNode? at)
    {
        if (symbol.RefKind != RefKind.None) throw new Unsupported($"the parameter {symbol.Name} is a reference", at);
        HostType type = HostType.Of(symbol.Type, at);
        string lean = type.Lean, sampler = type.Sampler;
        foreach (AttributeData attribute in symbol.GetAttributes())
        {
            string? number = attribute.AttributeClass?.ToDisplayString() switch
            {
                "Leanfran.LeanNaturalAttribute" => "Nat",
                "Leanfran.LeanIntegerAttribute" => "Int",
                _ => null,
            };
            if (number is null) continue;
            if (type.Kind is not (HostKind.Integer or HostKind.Big) || lean != type.Lean)
                throw new Unsupported($"the parameter {symbol.Name} is not a number, or has two Lean types", at);
            lean = number;
            if (number == "Nat") sampler = $"global::Leanfran.Testing.Sampler.Natural({sampler})";
        }
        return new(symbol, type, lean, sampler);
    }
}
