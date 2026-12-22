using System;
using Example;
using Leanfran;

Pricing.LineItem item = Pricing.LineItem.FromJson("""{"cents":125,"quantity":3}""");
LeanNat total = Pricing.Total([item, new Pricing.LineItem(cents: 100, quantity: 2)]);
if (total != 575) throw new InvalidOperationException($"unexpected total {total}");
try
{
    _ = new Pricing.LineItem(cents: 100, quantity: 0);
    throw new InvalidOperationException("accepted an empty line");
}
catch (ValidationException e)
{
    Console.WriteLine($"{e.Path}: {e.Message}");
}
Console.WriteLine($"{total} cents");
