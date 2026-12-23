defmodule PricingSample.MixProject do
  use Mix.Project

  def project do
    [app: :pricing_sample, version: "0.1.0", elixir: "~> 1.18", deps: deps()]
  end

  defp deps do
    [
      {:leanfran, path: "../.."}
    ]
  end
end
