defmodule VerifiedClamp.MixProject do
  use Mix.Project

  def project do
    [app: :verified_clamp, version: "0.1.0", elixir: "~> 1.18", deps: deps()]
  end

  defp deps do
    [
      {:leanfran, path: "../.."}
    ]
  end
end
