defmodule Leanfran.RT.Codec do
  @moduledoc false
  # Converts between public values, the values of generated code and JSON by the description of a type:
  #
  # - `:nat`, `:int`, `{:uint, width}`, `{:sint, width}`, `{:fin, bound}`, `:float`, `:float32`,
  #   `:bool`, `:char`, `:string`, `:unit` and `:bytes`;
  # - `{:list, item}`, `{:array, item}`, `{:option, item}`, `{:prod, a, b}` and `{:except, error, ok}`;
  # - `{:refined, item, proof, bounds}`, a subtype without a name;
  # - `{:named, module}`, whose `__leanfran__/0` returns `{kind, variants}`. The kind is `:record`,
  #   `:enum` or `:sum`.
  #
  # A variant is `{name, tag, host, size, trivial, fields, proofs}`. The host is `{:struct, module}` or
  # `{:atom, atom}`, the size counts the elements after the tag, and `trivial` is the index of the field
  # that represents the whole value, or nil. A field is `{key, name, type, position, bounds}`, whose
  # position in the tuple is nil without a runtime value. A proof is `{field, message, decide, indices}`:
  # the function takes the fields at the indices and returns 0 when Lean rejects them.
  #
  # `encode/3` and `read/3` check everything that enters Lean. A path is a list of the names and the
  # indices that lead to a value, from the innermost one to the text of the root.
  import Bitwise
  alias Leanfran.{Bytes, IOError, Json, RT, ValidationError}
  alias Leanfran.RT.Floating

  @type path :: [String.t() | non_neg_integer(), ...]

  @spec fail(path(), String.t()) :: no_return()
  defp fail(path, reason), do: raise(ValidationError, path: render(path), reason: reason)

  defp render(path) do
    [root | steps] = Enum.reverse(path)
    IO.iodata_to_binary([root | Enum.map(steps, &step/1)])
  end

  defp step(index) when is_integer(index), do: "[#{index}]"
  defp step(name), do: ".#{name}"

  @doc "The value of generated code for a public value."
  @spec encode(term(), term(), path()) :: term()
  def encode(:bool, x, path) do
    case x do
      true -> 1
      false -> 0
      _ -> fail(path, "expected a boolean")
    end
  end

  def encode(:string, x, path) do
    if is_binary(x) and String.valid?(x), do: x, else: fail(path, "expected a string in UTF-8")
  end

  def encode(:char, x, path) do
    case x do
      <<char::utf8>> -> char
      _ -> fail(path, "expected a string of one character")
    end
  end

  def encode(:float, x, path) do
    if float?(x), do: x, else: fail(path, "expected a float")
  end

  def encode(:float32, x, path) do
    if not float?(x), do: fail(path, "expected a float")
    y = Floating.round32(x)
    if is_float(x) and not is_float(y), do: fail(path, "number out of range")
    y
  end

  def encode(:unit, x, path), do: if(x == :unit, do: 0, else: fail(path, "expected :unit"))

  def encode(:bytes, x, path) do
    case x do
      %Bytes{data: data} when is_binary(data) and map_size(x) == 2 -> data
      _ -> fail(path, "expected Leanfran.Bytes")
    end
  end

  def encode({:list, item}, x, path), do: encode_list(x, item, path, 0)

  def encode({:array, item}, x, path),
    do: x |> encode_items(item, path, 0) |> :array.from_list()

  def encode({:option, item}, x, path) do
    case x do
      :none -> 0
      {:some, value} -> {1, encode(item, value, ["value" | path])}
      _ -> fail(path, "expected {:some, value} or :none")
    end
  end

  def encode({:prod, a, b}, x, path) do
    case x do
      {fst, snd} -> {0, encode(a, fst, ["fst" | path]), encode(b, snd, ["snd" | path])}
      _ -> fail(path, "expected a pair")
    end
  end

  def encode({:except, error, ok}, x, path) do
    case x do
      {:error, value} -> {0, encode(error, value, ["error" | path])}
      {:ok, value} -> {1, encode(ok, value, ["value" | path])}
      _ -> fail(path, "expected {:ok, value} or {:error, error}")
    end
  end

  def encode({:refined, item, proof, _}, x, path) do
    value = encode(item, x, path)
    prove(proof, {value}, path)
    value
  end

  def encode({:named, type}, x, path) do
    {kind, variants} = type.__leanfran__()

    {_, _, host, _, _, fields, _} =
      variant =
      Enum.find(variants, &host?(elem(&1, 2), x)) || fail(path, "expected #{inspect(type)}")

    path = if kind == :sum, do: ["fields" | path], else: path

    values =
      for {key, name, desc, _, _} <- fields do
        case x do
          %{^key => value} -> encode(desc, value, [name | path])
          _ -> fail([name | path], "missing field")
        end
      end

    if match?({:struct, _}, host), do: check_size(x, fields, path)
    pack(variant, values, path)
  end

  def encode(desc, x, path) do
    if is_integer(x), do: integer(desc, x, path), else: fail(path, "expected an integer")
  end

  defp float?(x), do: is_float(x) or x in [:infinity, :neg_infinity, :nan]

  defp host?({:struct, module}, x), do: is_struct(x, module)
  defp host?({:atom, atom}, x), do: x === atom

  # `Map.put/3` can add a key to a struct.
  defp check_size(x, fields, path) do
    if map_size(x) != length(fields) + 1 do
      [key | _] = Map.keys(x) -- [:__struct__ | Enum.map(fields, &elem(&1, 0))]
      fail(path, "unexpected field #{inspect(key)}")
    end
  end

  defp integer(desc, x, path) do
    {min, max} = range(desc)

    if (min != nil and x < min) or (max != nil and x > max),
      do: fail(path, "number out of range"),
      else: bits(desc, x)
  end

  defp bits({:sint, width}, x), do: x &&& (1 <<< width) - 1
  defp bits(_, x), do: x

  @doc "The least and the greatest number of an integer type, or nil without a limit."
  def range(:nat), do: {0, nil}
  def range(:int), do: {nil, nil}
  def range({:uint, width}), do: {0, (1 <<< width) - 1}
  def range({:sint, width}), do: {-(1 <<< (width - 1)), (1 <<< (width - 1)) - 1}
  def range({:fin, bound}), do: {0, bound - 1}

  @doc "The description of a fixed-width integer type of `Leanfran.Verify`, such as `:uint8`."
  def fixed(:isize), do: {:sint, 64}
  def fixed(:usize), do: {:uint, 64}

  def fixed(type) do
    case to_string(type) do
      "uint" <> width -> {:uint, String.to_integer(width)}
      "int" <> width -> {:sint, String.to_integer(width)}
    end
  end

  defp encode_list([x | rest], item, path, i) do
    {1, encode(item, x, [i | path]), encode_list(rest, item, path, i + 1)}
  end

  defp encode_list([], _, _, _), do: 0
  defp encode_list(_, _, path, _), do: fail(path, "expected a list")

  defp encode_items([x | rest], item, path, i) do
    [encode(item, x, [i | path]) | encode_items(rest, item, path, i + 1)]
  end

  defp encode_items([], _, _, _), do: []
  defp encode_items(_, _, path, _), do: fail(path, "expected a list")

  defp prove({field, message, decide, indices}, values, path) do
    if apply(decide, Enum.map(indices, &elem(values, &1))) == 0 do
      fail(if(field, do: [field | path], else: path), message)
    end
  end

  defp pack({_, tag, _, size, trivial, fields, proofs}, values, path) do
    if proofs != [] do
      tuple = List.to_tuple(values)
      Enum.each(proofs, &prove(&1, tuple, path))
    end

    cond do
      trivial ->
        Enum.at(values, trivial)

      size == 0 ->
        tag

      true ->
        # `:erlang.make_tuple/3` counts from 1.
        stored =
          for {{_, _, _, position, _}, value} <- Enum.zip(fields, values),
              position,
              do: {position + 1, value}

        :erlang.make_tuple(size + 1, 0, [{1, tag} | stored])
    end
  end

  @doc "The public value of a value that generated code returns."
  @spec decode(term(), term()) :: term()
  def decode(:bool, x), do: x != 0
  def decode(:string, x), do: own(x)
  def decode(:char, x), do: <<x::utf8>>
  def decode(:unit, _), do: :unit
  def decode(:bytes, x), do: %Bytes{data: own(x)}

  def decode({:sint, width}, x) do
    sign = 1 <<< (width - 1)
    bxor(x, sign) - sign
  end

  def decode({:list, item}, x), do: decode_list(x, item)

  def decode({:array, item}, x),
    do: :array.foldr(fn _, value, rest -> [decode(item, value) | rest] end, [], x)

  def decode({:option, _}, 0), do: :none
  def decode({:option, item}, {1, value}), do: {:some, decode(item, value)}
  def decode({:prod, a, b}, {0, fst, snd}), do: {decode(a, fst), decode(b, snd)}
  def decode({:except, error, _}, {0, value}), do: {:error, decode(error, value)}
  def decode({:except, _, ok}, {1, value}), do: {:ok, decode(ok, value)}
  def decode({:refined, item, _, _}, x), do: decode(item, x)

  def decode({:named, type}, x) do
    {_, variants} = type.__leanfran__()
    {_, _, host, _, _, fields, _} = variant = variant(variants, x)

    case host do
      {:atom, atom} ->
        atom

      {:struct, module} ->
        values =
          for {{key, _, desc, _, _}, value} <- Enum.zip(fields, unpack(variant, x)),
              do: {key, decode(desc, value)}

        Map.new([{:__struct__, module} | values])
    end
  end

  def decode(_, x), do: x

  # Generated code can store a type with one constructor as the only field of the constructor.
  defp variant([variant], _), do: variant
  defp variant(variants, x), do: Enum.at(variants, RT.tag(x))

  defp unpack({_, _, _, _, trivial, fields, _}, x) do
    for {{_, _, _, position, _}, i} <- Enum.with_index(fields) do
      cond do
        trivial == i -> x
        position -> elem(x, position)
        true -> 0
      end
    end
  end

  defp decode_list({1, x, rest}, item), do: [decode(item, x) | decode_list(rest, item)]
  defp decode_list(0, _), do: []

  # A small part of a binary would keep the whole binary alive. An appended binary has up to twice its size.
  defp own(x) do
    if :binary.referenced_byte_size(x) > 2 * byte_size(x), do: :binary.copy(x), else: x
  end

  @doc "The value of generated code for a value that `Leanfran.Json.parse/1` returned."
  @spec read(term(), Json.value(), path()) :: term()
  def read(:bool, json, path), do: encode(:bool, json, path)
  def read(:string, json, path), do: encode(:string, json, path)
  def read(:char, json, path), do: encode(:char, json, path)
  def read(:float, json, path), do: Json.to_float(json, :f64, render(path))
  def read(:float32, json, path), do: Json.to_float(json, :f32, render(path))
  def read(:unit, nil, _), do: 0
  def read(:unit, _, path), do: fail(path, "expected null")
  def read(:bytes, json, path), do: Bytes.from_base64(json, render(path)).data

  def read({:list, item}, json, path) when is_list(json) do
    json |> read_items(item, path) |> List.foldr(0, &{1, &1, &2})
  end

  def read({:array, item}, json, path) when is_list(json) do
    json |> read_items(item, path) |> :array.from_list()
  end

  def read({kind, _}, _, path) when kind in [:list, :array], do: fail(path, "expected an array")

  def read({:option, _}, json, _) when json == %{}, do: 0

  def read({:option, item}, json, path) do
    [value] = members(json, ["value"], path)
    {1, read(item, value, ["value" | path])}
  end

  def read({:prod, a, b}, json, path) do
    [fst, snd] = members(json, ["fst", "snd"], path)
    {0, read(a, fst, ["fst" | path]), read(b, snd, ["snd" | path])}
  end

  def read({:except, error, _}, %{"error" => _} = json, path) do
    [value] = members(json, ["error"], path)
    {0, read(error, value, ["error" | path])}
  end

  def read({:except, _, ok}, json, path) do
    [value] = members(json, ["value"], path)
    {1, read(ok, value, ["value" | path])}
  end

  def read({:refined, item, proof, _}, json, path) do
    value = read(item, json, path)
    prove(proof, {value}, path)
    value
  end

  def read({:named, type}, json, path) do
    case type.__leanfran__() do
      {:record, [variant]} ->
        read_fields(variant, json, path)

      {:enum, variants} ->
        pack(constructor(variants, json, path), [], path)

      {:sum, variants} ->
        [name, fields] = members(json, ["ctor", "fields"], path)
        variants |> constructor(name, ["ctor" | path]) |> read_fields(fields, ["fields" | path])
    end
  end

  def read(desc, json, path), do: integer(desc, Json.to_integer(json, render(path)), path)

  defp constructor(variants, name, path) do
    List.keyfind(variants, name, 0) || fail(path, "unknown constructor")
  end

  defp read_fields({_, _, _, _, _, fields, _} = variant, json, path) do
    values =
      json
      |> members(Enum.map(fields, &elem(&1, 1)), path)
      |> Enum.zip_with(fields, fn value, {_, name, desc, _, _} ->
        read(desc, value, [name | path])
      end)

    pack(variant, values, path)
  end

  defp read_items(items, item, path) do
    items |> Enum.with_index() |> Enum.map(fn {x, i} -> read(item, x, [i | path]) end)
  end

  # The values of exactly these keys.
  defp members(json, names, path) when is_map(json) do
    values =
      for name <- names do
        case json do
          %{^name => value} -> value
          _ -> fail([name | path], "missing field")
        end
      end

    if map_size(json) != length(names) do
      [name | _] = Enum.sort(Map.keys(json) -- names)
      fail([name | path], "unexpected field")
    end

    values
  end

  defp members(_, _, path), do: fail(path, "expected an object")

  @doc "The JSON text of a value of generated code."
  @spec write(term(), term(), path()) :: iodata()
  def write(:bool, x, _), do: if(x == 0, do: "false", else: "true")
  def write(:char, x, _), do: Json.encode(<<x::utf8>>)
  def write(:unit, _, _), do: "null"
  def write(:bytes, x, _), do: [?", Base.encode64(x), ?"]
  def write({:sint, _} = desc, x, _), do: Integer.to_string(decode(desc, x))

  def write(kind, x, path) when kind in [:float, :float32] do
    if is_float(x), do: Json.encode(x), else: fail(path, "JSON has no infinity and no NaN")
  end

  def write({:list, item}, x, path), do: x |> list_items() |> write_items(item, path)
  def write({:array, item}, x, path), do: x |> :array.to_list() |> write_items(item, path)
  def write({:option, _}, 0, _), do: "{}"

  def write({:option, item}, {1, value}, path),
    do: object([{"value", write(item, value, ["value" | path])}])

  def write({:prod, a, b}, {0, fst, snd}, path) do
    object([{"fst", write(a, fst, ["fst" | path])}, {"snd", write(b, snd, ["snd" | path])}])
  end

  def write({:except, error, _}, {0, value}, path),
    do: object([{"error", write(error, value, ["error" | path])}])

  def write({:except, _, ok}, {1, value}, path),
    do: object([{"value", write(ok, value, ["value" | path])}])

  def write({:refined, item, _, _}, x, path), do: write(item, x, path)

  def write({:named, type}, x, path) do
    {kind, variants} = type.__leanfran__()
    {name, _, _, _, _, _, _} = variant = variant(variants, x)

    case kind do
      :record ->
        write_fields(variant, x, path)

      :enum ->
        Json.encode(name)

      :sum ->
        object([
          {"ctor", Json.encode(name)},
          {"fields", write_fields(variant, x, ["fields" | path])}
        ])
    end
  end

  def write(_, x, _), do: Json.encode(x)

  defp write_fields({_, _, _, _, _, fields, _} = variant, x, path) do
    object(
      for {{_, name, desc, _, _}, value} <- Enum.zip(fields, unpack(variant, x)),
          do: {name, write(desc, value, [name | path])}
    )
  end

  defp write_items(items, item, path) do
    texts = Enum.with_index(items, &write(item, &1, [&2 | path]))
    [?[, Enum.intersperse(texts, ?,), ?]]
  end

  defp list_items({1, x, rest}), do: [x | list_items(rest)]
  defp list_items(0), do: []

  defp object(pairs) do
    texts = Enum.map(pairs, fn {name, text} -> [Json.encode(name), ?:, text] end)
    [?{, Enum.intersperse(texts, ?,), ?}]
  end

  # The functions of generated types.

  @doc "Builds a struct from its fields, which are a keyword list or a map."
  def new(type, module, fields) do
    if not (Keyword.keyword?(fields) or (is_map(fields) and not is_struct(fields))) do
      fail(["$"], "expected a keyword list or a map of the fields")
    end

    values = Map.new(fields)

    if is_list(fields) and length(fields) != map_size(values) do
      [key | _] = Keyword.keys(fields) -- Map.keys(values)
      fail(["$"], "duplicate field #{inspect(key)}")
    end

    normalize({:named, type}, Map.put(values, :__struct__, module))
  end

  @doc "Checks a value. A `Float32` field of the result has the single precision of Lean."
  def normalize(desc, x), do: decode(desc, encode(desc, x, ["$"]))

  @doc "Checks a value of a type and, for the module of a constructor, its struct."
  def validate(type, module, x) do
    if module != nil and not is_struct(x, module), do: fail(["$"], "expected #{inspect(module)}")
    {:ok, normalize({:named, type}, x)}
  rescue
    error in ValidationError -> {:error, error}
  end

  def to_json(type, module, x) do
    if module != nil and not is_struct(x, module), do: fail(["$"], "expected #{inspect(module)}")
    desc = {:named, type}
    desc |> write(encode(desc, x, ["$"]), ["$"]) |> IO.iodata_to_binary()
  end

  def from_json!(type, text) do
    desc = {:named, type}
    decode(desc, read(desc, Json.parse(text), ["$"]))
  end

  def from_json(type, text) do
    {:ok, from_json!(type, text)}
  rescue
    error in ValidationError -> {:error, error}
  end

  @doc "The value of an `IO` result, whose error `message` turns into text."
  def unwrap({0, value}, _), do: value
  def unwrap({1, error}, message), do: raise(IOError, message: message.(error))
end
