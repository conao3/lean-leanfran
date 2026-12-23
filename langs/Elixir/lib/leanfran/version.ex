defmodule Leanfran.Version do
  @moduledoc "The versions that a compiler must have to generate code for this package."

  @doc "The release of leanfran."
  @spec version() :: String.t()
  def version, do: "0.28.0"

  @doc "The version of the generated code."
  @spec generator_version() :: pos_integer()
  def generator_version, do: 1

  @doc "The version of Lean."
  @spec lean_version() :: String.t()
  def lean_version, do: "4.35.0"
end
