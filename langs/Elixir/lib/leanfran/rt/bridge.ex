defmodule Leanfran.RT.Bridge do
  @moduledoc false
  # Generated code calls a function that `leanfran check` proves equal to a Lean definition instead of the
  # definition.
  alias Leanfran.RT.Codec

  @doc """
  Calls the function of the module with the public values of `raw`, and checks the type of its result.

  The module can have changed after the generation. `original` is the Lean definition, which computes the
  result for an argument outside the type that the contract of the function has now. A missing function and
  an exception of the function reach the caller.
  """
  @spec call(module(), atom(), [term()], term(), [term()], (-> term())) :: term()
  def call(module, name, params, result, raw, original) do
    args = Enum.zip_with(params, raw, &Codec.decode/2)

    if accepts?(module, name, args),
      do: Codec.encode(result, apply(module, name, args), ["$result"]),
      else: original.()
  end

  defp accepts?(module, name, args) do
    with true <-
           Code.ensure_loaded?(module) and function_exported?(module, :__leanfran_models__, 0),
         %{params: params} when length(params) == length(args) <-
           Enum.find(module.__leanfran_models__(), &(&1.name == name)) do
      params |> Enum.zip(args) |> Enum.all?(fn {{_, type}, x} -> inside?(type, x) end)
    else
      _ -> true
    end
  end

  # Only the numbers can be outside: a value of another kind of type is an error of the function.
  defp inside?({kind, type}, xs) when kind in [:list, :array] and is_list(xs),
    do: Enum.all?(xs, &inside?(type, &1))

  defp inside?({:option, type}, {:some, x}), do: inside?(type, x)
  defp inside?({:prod, a, b}, {x, y}), do: inside?(a, x) and inside?(b, y)
  defp inside?({:except, type, _}, {:error, x}), do: inside?(type, x)
  defp inside?({:except, _, type}, {:ok, x}), do: inside?(type, x)
  defp inside?(:int, _), do: true

  defp inside?(type, x) when is_atom(type) and is_integer(x) do
    if type in [:bool, :string, :char, :unit] do
      true
    else
      {min, max} = Codec.range(if(type == :nat, do: :nat, else: Codec.fixed(type)))
      x >= min and (max == nil or x <= max)
    end
  end

  defp inside?(_, _), do: true
end
