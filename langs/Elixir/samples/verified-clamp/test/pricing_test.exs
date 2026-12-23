defmodule PricingTest do
  use ExUnit.Case, async: true

  test "the functions agree with their Lean definitions" do
    assert Leanfran.Testing.check_models(Pricing)
  end

  test "the generated code calls the verified function" do
    assert Enum.map([-5, 50, 120], &Pricing.percent/1) == [0, 50, 100]
    assert Pricing.sum_to(1000) == 500_500
  end
end
