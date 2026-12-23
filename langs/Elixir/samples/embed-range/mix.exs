defmodule EmbedRange.MixProject do
  use Mix.Project

  def project do
    [app: :embed_range, version: "0.1.0", elixir: "~> 1.18", deps: deps()]
  end

  defp deps do
    [
      {:leanfran, path: "../.."}
    ]
  end
end
