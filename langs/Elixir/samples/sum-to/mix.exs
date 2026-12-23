defmodule SumToSample.MixProject do
  use Mix.Project

  def project do
    [app: :sum_to_sample, version: "0.1.0", elixir: "~> 1.18", deps: deps()]
  end

  defp deps do
    [
      {:leanfran, path: "../.."}
    ]
  end
end
