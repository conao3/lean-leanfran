defmodule Leanfran.MixProject do
  use Mix.Project

  @version "0.27.0"
  @repository "https://github.com/conao3/lean-leanfran"

  def project do
    [
      app: :leanfran,
      version: @version,
      elixir: "~> 1.18",
      deps: [],
      test_ignore_filters: [&String.starts_with?(&1, "test/native/")],
      description: "Runtime and tools for Lean 4 code compiled to Elixir",
      source_url: @repository,
      package: package()
    ]
  end

  def application, do: [extra_applications: []]

  defp package do
    [
      licenses: ["Apache-2.0"],
      links: %{"GitHub" => @repository},
      files: ~w(lib mix.exs .formatter.exs README.md LICENSE)
    ]
  end
end
