using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Numerics;
using System.Text;
using System.Text.Encodings.Web;
using System.Text.Json;
using System.Text.Json.Nodes;

namespace Leanfran;

/// <summary>The JSON Schema of a type. A recursive type becomes a definition under its full name.</summary>
internal sealed class JsonSchema
{
    private readonly string definitionsKey;
    private readonly string? dialect;
    private readonly HashSet<string> open = [];
    private readonly SortedDictionary<string, JsonObject?> definitions = new(StringComparer.Ordinal);

    private bool OpenApi => dialect is null;

    internal JsonSchema(string target) => (definitionsKey, dialect) = target switch
    {
        "draft-2020-12" => ("$defs", "https://json-schema.org/draft/2020-12/schema"),
        "draft-07" => ("definitions", "http://json-schema.org/draft-07/schema#"),
        "openapi-3.0" => ("definitions", null),
        _ => throw new ArgumentException($"unknown schema target '{target}'; expected draft-2020-12, draft-07 or openapi-3.0", nameof(target)),
    };

    internal string Render(LeanShape shape)
    {
        JsonObject root = Describe(shape);
        // Before Draft 2019-09, the keys next to a $ref have no effect.
        if (root.ContainsKey("$ref") && definitionsKey == "definitions") root = new() { ["allOf"] = new JsonArray(root) };
        if (dialect is not null) root.Insert(0, "$schema", dialect);
        if (definitions.Count > 0) root[definitionsKey] = new JsonObject(definitions.Select(d => KeyValuePair.Create(d.Key, (JsonNode?)d.Value)));
        using MemoryStream buffer = new();
        using (Utf8JsonWriter writer = new(buffer, new JsonWriterOptions { Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping }))
        {
            root.WriteTo(writer);
        }
        return Encoding.UTF8.GetString(buffer.GetBuffer(), 0, (int)buffer.Length);
    }

    private static JsonNode Number(string text) => JsonNode.Parse(text)!;

    private static JsonObject Type(string name) => new() { ["type"] = name };

    private static JsonObject OneOf(IEnumerable<JsonObject> choices) => new() { ["oneOf"] = new JsonArray([.. choices]) };

    private static JsonObject Tag(string name) => new() { ["type"] = "string", ["enum"] = new JsonArray(name) };

    private static JsonObject Object(params (string Name, JsonObject Schema)[] fields)
    {
        JsonObject result = Type("object");
        result["properties"] = new JsonObject(fields.Select(f => KeyValuePair.Create(f.Name, (JsonNode?)f.Schema)));
        // Draft 4, the base of OpenAPI 3.0, has no empty "required".
        if (fields.Length > 0) result["required"] = new JsonArray([.. fields.Select(f => (JsonNode)f.Name)]);
        result["additionalProperties"] = false;
        return result;
    }

    private static JsonObject Integer(BigInteger? min, BigInteger? max)
    {
        JsonObject result = Type("integer");
        if (min is not null) result["minimum"] = Number(min.Value.ToString());
        if (max is not null) result["maximum"] = Number(max.Value.ToString());
        return result;
    }

    /// <summary>Adds the bounds, and keeps the tighter one when a key repeats.</summary>
    private JsonObject Bounded(JsonObject schema, (string Name, string Value)[] bounds)
    {
        foreach ((string name, string value) in bounds)
        {
            // OpenAPI 3.0 marks an exclusive bound with a boolean next to "minimum" or "maximum".
            bool flagged = OpenApi && name.StartsWith("exclusive", StringComparison.Ordinal);
            string key = flagged ? name["exclusive".Length..].ToLowerInvariant() : name;
            string flag = key switch { "minimum" => "exclusiveMinimum", "maximum" => "exclusiveMaximum", _ => "" };
            if (schema[key] is { } old)
            {
                int order = Json.Integer(old.ToJsonString()).CompareTo(Json.Integer(value));
                if (key.Contains("max", StringComparison.OrdinalIgnoreCase) ? order < 0 : order > 0) continue;
                if (OpenApi && order != 0) schema.Remove(flag);
            }
            schema[key] = Number(value);
            if (flagged) schema[flag] = true;
        }
        return schema;
    }

    private JsonObject Describe(LeanShape shape)
    {
        switch (shape)
        {
            case BoolShape: return Type("boolean");
            case StringShape: return Type("string");
            case CharShape: return new() { ["type"] = "string", ["minLength"] = 1, ["maxLength"] = 1 };
            case UnitShape:
                return OpenApi ? new() { ["type"] = "string", ["nullable"] = true, ["enum"] = new JsonArray((JsonNode?)null) } : Type("null");
            case BytesShape:
                return new()
                {
                    ["type"] = "string",
                    ["pattern"] = @"^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/][AQgw]==|[A-Za-z0-9+/]{2}[AEIMQUYcgkosw048]=)?(?![\s\S])",
                    [OpenApi ? "format" : "contentEncoding"] = OpenApi ? "byte" : "base64",
                };
            case WordShape word: return Integer(word.Min, word.Max);
            case IntegerShape integer: return Integer(integer.Min, integer.Max);
            case FloatShape real:
                double max = real.Small ? float.MaxValue : double.MaxValue;
                return new() { ["type"] = "number", ["minimum"] = -max, ["maximum"] = max };
            case RefinedShape refined: return Bounded(Describe(refined.Item), refined.Bounds);
            case SequenceShape sequence: return new() { ["type"] = "array", ["items"] = Describe(sequence.Item) };
            case PairShape pair: return Object(("fst", Describe(pair.Fst)), ("snd", Describe(pair.Snd)));
            case OptionShape option: return OneOf([Object(), Object(("value", Describe(option.Item)))]);
            case ExceptShape except: return OneOf([Object(("error", Describe(except.Error))), Object(("value", Describe(except.Ok)))]);
            case NamedShape named: return Named(named);
            default: throw new ArgumentException($"no schema for {shape.GetType().Name}", nameof(shape));
        }
    }

    private JsonObject Named(NamedShape shape)
    {
        string name = shape.Name;
        if (open.Contains(name) || definitions.ContainsKey(name))
        {
            // The outer call for the same type fills in the definition.
            definitions.TryAdd(name, null);
            return new() { ["$ref"] = $"#/{definitionsKey}/{name}" };
        }
        open.Add(name);
        JsonObject[] choices = [.. shape.Variants.Select(v =>
        {
            if (shape.Kind == LeanKind.Enumeration) return Tag(v.Name);
            JsonObject fields = Object([.. v.Fields.Select(f => (f.Name, Bounded(Describe(f.Shape), f.Bounds)))]);
            return shape.Kind == LeanKind.Record ? fields : Object(("ctor", Tag(v.Name)), ("fields", fields));
        })];
        open.Remove(name);
        JsonObject schema = choices.Length == 1 ? choices[0] : OneOf(choices);
        if (!definitions.ContainsKey(name)) return schema;
        definitions[name] = schema;
        return new() { ["$ref"] = $"#/{definitionsKey}/{name}" };
    }
}
