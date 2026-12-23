defmodule PricingSample do
  alias Example.Pricing
  alias Example.Pricing.{Discount, LineItem}

  def main do
    item = LineItem.from_json!(~S({"cents":125,"quantity":3}))
    items = [item, LineItem.new(cents: 100, quantity: 2)]
    575 = Pricing.total(items, :regular)
    517 = Pricing.total(items, Discount.Percent.new(value: 10))
    75 = Pricing.total(items, Discount.Coupon.new(code: "SPRING", cents: 500))

    # The field `positive` of the structure is a proof, so a quantity of 0 has no value.
    {:error, error} = LineItem.from_json(~S({"cents":125,"quantity":0}))
    IO.puts(Exception.message(error))
    IO.puts(LineItem.to_json(item))
    IO.puts(Discount.to_json(Discount.Percent.new(value: 10)))
    IO.puts(LineItem.json_schema())
  end
end
