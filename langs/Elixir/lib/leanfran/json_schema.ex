defmodule Leanfran.JsonSchema do
  @moduledoc """
  JSON Schemas of generated types.

  The targets are `"draft-2020-12"`, `"draft-07"` and `"openapi-3.0"`. A recursive type is a
  definition under the name of its module.
  """
  alias Leanfran.Json
  alias Leanfran.RT.Codec

  @targets %{
    "draft-2020-12" => {"$defs", "https://json-schema.org/draft/2020-12/schema"},
    "draft-07" => {"definitions", "http://json-schema.org/draft-07/schema#"},
    "openapi-3.0" => {"definitions", nil}
  }
  @base64 ~S"^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/][AQgw]==|[A-Za-z0-9+/]{2}[AEIMQUYcgkosw048]=)?(?![\s\S])"
  @max_float 1.7976931348623157e308
  @max_float32 3.4028234663852886e38

  @doc "The text of the schema of a generated type. Raises `ArgumentError` for an unknown target."
  @spec render(module(), String.t()) :: String.t()
  def render(type, target) do
    {key, dialect} =
      Map.get(@targets, target) ||
        raise ArgumentError,
              "unknown schema target #{inspect(target)}; expected draft-2020-12, draft-07 or openapi-3.0"

    # `definitions` has nil for a type that an inner reference needs, until the type is complete.
    state = %{key: key, openapi: dialect == nil, open: [], definitions: %{}}
    {schema, state} = describe({:named, type}, state)

    # Before Draft 2019-09, the keys next to a $ref have no effect.
    schema =
      if List.keymember?(schema, "$ref", 0) and key == "definitions",
        do: [{"allOf", [{:object, schema}]}],
        else: schema

    schema = if dialect, do: [{"$schema", dialect} | schema], else: schema

    definitions =
      for {name, definition} <- Enum.sort(state.definitions), do: {name, {:object, definition}}

    schema = if definitions == [], do: schema, else: schema ++ [{key, {:object, definitions}}]
    Json.encode({:object, schema})
  end

  # A schema is the list of its keys and values.
  defp describe(:bool, state), do: {type("boolean"), state}
  defp describe(:string, state), do: {type("string"), state}

  defp describe(:char, state),
    do: {type("string") ++ [{"minLength", 1}, {"maxLength", 1}], state}

  defp describe(:unit, %{openapi: true} = state),
    do: {type("string") ++ [{"nullable", true}, {"enum", [nil]}], state}

  defp describe(:unit, state), do: {type("null"), state}

  defp describe(:bytes, state) do
    encoding = if state.openapi, do: {"format", "byte"}, else: {"contentEncoding", "base64"}
    {type("string") ++ [{"pattern", @base64}, encoding], state}
  end

  defp describe(:float, state), do: {number(@max_float), state}
  defp describe(:float32, state), do: {number(@max_float32), state}

  defp describe({kind, item}, state) when kind in [:list, :array] do
    {item, state} = describe(item, state)
    {type("array") ++ [{"items", {:object, item}}], state}
  end

  defp describe({:prod, a, b}, state) do
    {fst, state} = describe(a, state)
    {snd, state} = describe(b, state)
    {object([{"fst", fst}, {"snd", snd}]), state}
  end

  defp describe({:option, item}, state) do
    {item, state} = describe(item, state)
    {one_of([object([]), object([{"value", item}])]), state}
  end

  defp describe({:except, error, ok}, state) do
    {error, state} = describe(error, state)
    {ok, state} = describe(ok, state)
    {one_of([object([{"error", error}]), object([{"value", ok}])]), state}
  end

  defp describe({:refined, item, _, bounds}, state) do
    {item, state} = describe(item, state)
    {bounded(item, bounds, state), state}
  end

  defp describe({:named, type}, state) do
    name = inspect(type)

    if name in state.open or is_map_key(state.definitions, name) do
      {reference(name, state), %{state | definitions: Map.put_new(state.definitions, name, nil)}}
    else
      {kind, variants} = type.__leanfran__()
      open = state.open

      {choices, state} =
        Enum.map_reduce(variants, %{state | open: [name | open]}, &choice(kind, &1, &2))

      state = %{state | open: open}
      schema = with [_, _ | _] <- choices, do: one_of(choices), else: ([choice] -> choice)

      if is_map_key(state.definitions, name),
        do: {reference(name, state), put_in(state.definitions[name], schema)},
        else: {schema, state}
    end
  end

  defp describe(desc, state) do
    {min, max} = Codec.range(desc)
    limits = for {key, limit} <- [{"minimum", min}, {"maximum", max}], limit, do: {key, limit}
    {type("integer") ++ limits, state}
  end

  defp type(name), do: [{"type", name}]
  defp number(max), do: type("number") ++ [{"minimum", -max}, {"maximum", max}]
  defp one_of(choices), do: [{"oneOf", Enum.map(choices, &{:object, &1})}]
  defp reference(name, state), do: [{"$ref", "#/#{state.key}/#{name}"}]

  defp object(fields) do
    properties = for {name, schema} <- fields, do: {name, {:object, schema}}
    # Draft 4, the base of OpenAPI 3.0, has no empty "required".
    required = if fields == [], do: [], else: [{"required", Enum.map(fields, &elem(&1, 0))}]

    type("object") ++
      [{"properties", {:object, properties}} | required] ++ [{"additionalProperties", false}]
  end

  defp choice(kind, {name, _, _, _, _, fields, _}, state) do
    tag = type("string") ++ [{"enum", [name]}]

    {fields, state} =
      Enum.map_reduce(fields, state, fn {_, name, desc, _, bounds}, state ->
        {schema, state} = describe(desc, state)
        {{name, bounded(schema, bounds, state)}, state}
      end)

    schema =
      case kind do
        :enum -> tag
        :record -> object(fields)
        :sum -> object([{"ctor", tag}, {"fields", object(fields)}])
      end

    {schema, state}
  end

  # Adds the bounds, and keeps the tighter one when a key repeats.
  defp bounded(schema, bounds, state) do
    Enum.reduce(bounds, schema, fn {key, limit}, schema -> bound(schema, key, limit, state) end)
  end

  # OpenAPI 3.0 marks an exclusive bound with a boolean next to "minimum" or "maximum".
  defp bound(schema, "exclusive" <> key, limit, %{openapi: true}) do
    key = String.downcase(key)
    flag = flag(key)
    schema = tighten(schema, key, limit, flag)

    if List.keyfind(schema, key, 0) == {key, limit},
      do: List.keystore(schema, flag, 0, {flag, true}),
      else: schema
  end

  defp bound(schema, key, limit, state),
    do: tighten(schema, key, limit, if(state.openapi, do: flag(key)))

  defp flag("minimum"), do: "exclusiveMinimum"
  defp flag("maximum"), do: "exclusiveMaximum"
  defp flag(_), do: nil

  defp tighten(schema, key, limit, flag) do
    upper = String.contains?(String.downcase(key), "max")

    case List.keyfind(schema, key, 0) do
      nil ->
        schema ++ [{key, limit}]

      {_, old} when old == limit or (upper and old < limit) or (not upper and old > limit) ->
        schema

      _ ->
        schema |> List.keydelete(flag, 0) |> List.keyreplace(key, 0, {key, limit})
    end
  end
end
