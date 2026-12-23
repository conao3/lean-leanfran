defmodule SumToSample do
  def main do
    # The Lean function is a tail call, which takes no stack space.
    5_000_050_000 = sum = Example.SumTo.sum_to(100_000)
    IO.puts(sum)
  end
end
