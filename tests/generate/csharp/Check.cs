using System;
using System.Numerics;
using Leanfran;
using Api = Generated.Contract;

static void Check(bool condition, string message)
{
    if (!condition) throw new InvalidOperationException(message);
}

static void Invalid(string path, Action action)
{
    try
    {
        action();
    }
    catch (ValidationException e)
    {
        Check(e.Path == path, $"expected {path}, found {e.Path}: {e.Message}");
        return;
    }
    throw new InvalidOperationException($"expected an error at {path}");
}

BigInteger huge = BigInteger.Pow(10, 400);
Api.Row row = new("🍎\0", true, new LeanNat(huge), -huge);
Check(Api.Record(row) == row && Api.Row.FromJson(row.ToJson()) == row, "record");
Api.Choice choice = new Api.Choice.Row(row);
Check(Api.Variant(choice) == choice && Api.Choice.FromJson(choice.ToJson()) == choice, "variant");
Check(Api.Variant(new Api.Choice.Empty()) is Api.Choice.Empty, "empty variant");
LeanOption<byte>[][] containers = [[default, LeanOption.Some<byte>(255)], []];
var copied = Api.Containers(containers);
Check(copied.Count == 2 && copied[0][0] == default && copied[0][1].Value == 255 && copied[1].Count == 0, "containers");
Invalid("$.x", () => Api.Finite(256));
Check(Api.Finite(255) == 255, "finite");
Check(Api.Widths(255, -128, ulong.MaxValue, long.MinValue) ==
    LeanPair.Of((byte)255, LeanPair.Of((sbyte)-128, LeanPair.Of(ulong.MaxValue, long.MinValue))), "widths");
Check(Api.AliasResult(3).Value.Value == 3, "alias");
Check(Api.OptionalUnit(LeanOption.Some(default(LeanUnit))).HasValue && !Api.OptionalUnit(default).HasValue, "optional unit");
foreach ((LeanOption<LeanOption<LeanNat>> x, string json) in new[]
{
    (default(LeanOption<LeanOption<LeanNat>>), "{}"),
    (LeanOption.Some(default(LeanOption<LeanNat>)), """{"value":{}}"""),
    (LeanOption.Some(LeanOption.Some<LeanNat>(0)), """{"value":{"value":0}}"""),
})
{
    Api.Patch patch = new(x);
    Check(Api.Nested(x) == x && Api.PatchValue(patch) == patch, "nested");
    Check(patch.ToJson() == $"{{\"value\":{json}}}" && Api.Patch.FromJson(patch.ToJson()) == patch, "nested JSON");
}
Invalid("$.value", () => Api.Patch.FromJson("{}"));
Invalid("$.value", () => Api.Patch.FromJson("""{"value":null}"""));
Invalid("$.x", () => Api.Refined(5));
Check(Api.Refined(4) == 4, "refined");
Api.Ticket ticket = new(count: 2, label: "é猫🌱");
Check(Api.Checked(ticket) == ticket && Api.Ticket.FromJson(ticket.ToJson()) == ticket, "checked");
Invalid("$.positive", () => _ = new Api.Ticket(0, ""));
Invalid("$.short", () => _ = new Api.Ticket(2, "abcd"));
Invalid("$.allowed", () => Api.Ticket.FromJson("""{"count":4,"label":"ok"}"""));
Invalid("$.count", () => Api.Ticket.FromJson("""{"count":1,"co\u0075nt":2,"label":""}"""));
Invalid("$.label", () => Api.Ticket.FromJson("""{"count":1,"label":"\ud800"}"""));
Invalid("$.count", () => Api.Ticket.FromJson("""{"count":1e0,"label":""}"""));
Invalid("$.extra", () => Api.Ticket.FromJson("""{"count":1,"label":"","extra":0}"""));
LeanBytes bytes = new([0, 255]);
Check(Api.Binary(bytes) == bytes && Api.Basic(row.Count) == row.Count, "effects");
Console.WriteLine(Api.Ticket.JsonSchema());
