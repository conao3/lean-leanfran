using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Text.RegularExpressions;

namespace Leanfran.Testing;

/// <summary>A parameter of a tested method.</summary>
public abstract class ModelInput
{
    private protected ModelInput(string name) => Name = name;

    internal string Name { get; }
    internal abstract object Sample(long run, ModelRandom random);
    internal abstract IEnumerable<object> Shrink(object value);

    public static ModelInput Of<T>(string name, Sampler<T> sampler) where T : notnull => new Typed<T>(name, sampler);

    private sealed class Typed<T>(string name, Sampler<T> sampler) : ModelInput(name) where T : notnull
    {
        internal override object Sample(long run, ModelRandom random) => sampler.Sample(run, random);
        internal override IEnumerable<object> Shrink(object value) => sampler.Shrink((T)value).Select(x => (object)x);
    }
}

/// <summary>A postcondition of the arguments followed by the result.</summary>
public sealed class ModelEnsure(string label, string name, Func<object?[], object> predicate)
{
    internal string Label => label;
    internal string Name => name;
    internal bool Holds(object?[] values) => (bool)predicate(values);
}

/// <summary>
/// Compares C# methods with Lean definitions for random inputs. <c>LEANFRAN_RUNS</c> has the number of inputs, 200 without
/// it, and <c>LEANFRAN_SEED</c> the seed, 1 without it. The generated class <c>LeanfranModelTests</c> calls this.
/// </summary>
public static class ModelTester
{
    /// <summary>Two failures with the same label and reason are the same to the shrinking.</summary>
    private sealed record Failure(string Label, string Reason, string Detail);

    private static readonly Failure Discard = new("", "", "");

    private static T Setting<T>(string name, T fallback, T least) where T : IParsable<T>, IComparable<T> =>
        Environment.GetEnvironmentVariable(name) is not { Length: > 0 } text ? fallback
        : T.TryParse(text, CultureInfo.InvariantCulture, out T? value) && value.CompareTo(least) >= 0 ? value
        : throw new ArgumentException($"leanfran: {name} is not a valid number: {text}");

    /// <summary>Prints a counterexample, or returns <c>true</c>.</summary>
    /// <param name="refines">The Lean definition, not a method that replaces it.</param>
    public static bool Check(string id, ModelInput[] inputs, Func<object?[], object?> host,
        Func<object?[], object>? requires, Func<object?[], object>? refines, ModelEnsure[] ensures)
    {
        int runs = Setting("LEANFRAN_RUNS", 200, 1);
        ulong seed = Setting("LEANFRAN_SEED", 1UL, 0UL);
        if (refines is null && ensures.Length == 0)
        {
            Console.Error.WriteLine($"{id} [model]: expected refines or ensures");
            return false;
        }
        ModelRandom random = new(seed);
        Failure? Evaluate(object?[] values) => Test(values, host, requires, refines, ensures);
        int run = 0;
        for (long discarded = 0; run < runs;)
        {
            object[] values = [.. inputs.Select((input, i) => input.Sample(run + discarded + i, random))];
            Failure? failure = Evaluate(values);
            if (failure is null) run++;
            else if (failure != Discard)
            {
                failure = Shrink(inputs, values, failure, Evaluate);
                Console.Error.WriteLine($"{id} [{failure.Label}]: {failure.Reason} (seed {seed}, run {run})");
                Console.Error.WriteLine($"  input: {string.Join(", ", inputs.Select((input, i) => $"{input.Name}={ModelValue.Text(values[i])}"))}");
                Console.Error.WriteLine($"  {failure.Detail}");
                return false;
            }
            else if (++discarded > 100L * runs)
            {
                Console.Error.WriteLine($"{id} [requires]: too many discarded inputs (seed {seed}, run {run})");
                return false;
            }
        }
        return true;
    }

    private static Failure Shrink(ModelInput[] inputs, object[] values, Failure failure, Func<object[], Failure?> evaluate)
    {
        for (int i = 0; i < inputs.Length; i++)
        {
            for (bool changed = true; changed;)
            {
                changed = false;
                foreach (object smaller in inputs[i].Shrink(values[i]))
                {
                    object[] candidate = [.. values];
                    candidate[i] = smaller;
                    if (evaluate(candidate) is not { } next || next.Label != failure.Label || next.Reason != failure.Reason) continue;
                    (failure, values[i], changed) = (next, smaller, true);
                    break;
                }
            }
        }
        return failure;
    }

    // The position of a panic is that of the generated Lean file.
    private static string Reason(Exception e) => e is LeanPanicException
        ? "panic: " + Regex.Replace(e.Message, "^PANIC at .*?:[0-9]+:[0-9]+: ", "")
        : $"{e.GetType().Name}: {e.Message.ReplaceLineEndings(" ")}";

    private static Failure? Test(object?[] values, Func<object?[], object?> host,
        Func<object?[], object>? requires, Func<object?[], object>? refines, ModelEnsure[] ensures)
    {
        string label = "requires";
        try
        {
            if (requires is not null && !(bool)requires(values)) return Discard;
            string? expected = null;
            if (refines is not null)
            {
                label = "refines";
                expected = ModelValue.Text(refines(values));
            }
            // The method can change an array that it receives.
            object?[] arguments = [.. values.Select(x => x is Array array ? array.Clone() : x)];
            object? result = null;
            string? failed = null;
            try { result = host(arguments); }
            catch (Exception e) { failed = "failed: " + Reason(e); }
            string got = failed ?? ModelValue.Text(result);
            if (expected is not null && (failed is not null || expected != got)) return new(label, "mismatch", $"expected: {expected}, got: {got}");
            foreach (ModelEnsure ensure in ensures)
            {
                label = ensure.Label;
                if (failed is not null || !ensure.Holds([.. values, result]))
                    return new(label, $"{ensure.Name} does not hold", $"got: {got}");
            }
            return null;
        }
        catch (Exception e) { return new(label, "the spec failed", "error: " + Reason(e)); }
    }
}
