defmodule Native do
  # The generated functions of LeanElixirTest.Vectors by their Lean names.
  alias Leanfran.{Json, RT}

  def load(directory) do
    [%{"functions" => functions}] = Json.parse(File.read!(Path.join(directory, "summary.json")))

    :persistent_term.put(
      __MODULE__,
      Map.new(functions, &{&1["lean"], String.to_atom(&1["name"])})
    )
  end

  def call(name, args \\ []) do
    method = Map.fetch!(:persistent_term.get(__MODULE__), "Vectors.#{name}")
    apply(Vectors.Internal, method, args)
  end

  def list(items), do: List.foldr(items, 0, &{1, &1, &2})
  def items(0), do: []
  def items({1, item, rest}), do: [item | items(rest)]
  def array(items), do: :array.from_list(items)

  # The way in which Lean prints lists, arrays and pairs.
  def show(items) when is_list(items), do: "[#{Enum.map_join(items, ", ", &show/1)}]"
  def show({:array, items}), do: "#" <> show(items)
  def show({:pair, x, y}), do: "(#{show(x)}, #{show(y)})"
  def show(x) when is_integer(x), do: Integer.to_string(x)
  def show(x) when is_binary(x), do: x
  def show(array), do: show({:array, :array.to_list(array)})

  def print(x), do: IO.puts(show(x))
  def signed(x), do: Bitwise.bxor(x, 0x8000000000000000) - 0x8000000000000000
  def scope(function), do: RT.scope(function)
end

Native.load(hd(System.argv()))
