defmodule Leanfran.Json do
  @moduledoc """
  A strict reader and writer of JSON (RFC 8259).

  A number stays the text of the input, as `{:int, text}` or `{:float, text}`, until its type is known.
  An object is a map, and the reader rejects a repeated key after it decodes the escapes. Errors are
  `Leanfran.ValidationError` with the path of the value.
  """
  alias Leanfran.RT.FloatBits
  alias Leanfran.ValidationError

  @max_depth 128
  @max_number 4096

  @type number_text :: {:int, String.t()} | {:float, String.t()}
  @type value ::
          nil
          | boolean()
          | String.t()
          | number_text()
          | [value()]
          | %{optional(String.t()) => value()}

  @doc "Reads one value, which must be the whole text."
  @spec parse(binary()) :: value()
  def parse(text) when is_binary(text) do
    {value, rest} = value(space(text), {"$", text}, 0)
    if space(rest) != "", do: fail(space(rest), {"$", text}, "trailing input")
    value
  end

  def parse(_), do: raise(ValidationError, path: "$", reason: "expected JSON text")

  @doc "The integer of a number without a fraction or an exponent."
  @spec to_integer(value(), String.t()) :: integer()
  def to_integer({:int, text}, _), do: String.to_integer(text)
  def to_integer(_, path), do: raise(ValidationError, path: path, reason: "expected integer")

  @doc "The nearest float, after one rounding. A number beyond the range is an error."
  @spec to_float(value(), FloatBits.format(), String.t()) :: float()
  def to_float({kind, text}, format, path) when kind in [:int, :float] do
    case FloatBits.from_decimal(text, format) do
      x when is_float(x) -> x
      _ -> raise(ValidationError, path: path, reason: "number out of range")
    end
  end

  def to_float(_, _, path), do: raise(ValidationError, path: path, reason: "expected number")

  @doc """
  Writes a value without spaces.

  Besides the values of `parse/1`, it takes integers, floats and `{:object, pairs}`, which keeps the
  order of the pairs. The keys of a map are sorted.
  """
  @spec encode(term()) :: String.t()
  def encode(value), do: value |> write("$") |> IO.iodata_to_binary()

  defp write(nil, _), do: "null"
  defp write(true, _), do: "true"
  defp write(false, _), do: "false"
  defp write(x, _) when is_integer(x), do: Integer.to_string(x)
  defp write(x, _) when is_float(x), do: :erlang.float_to_binary(x, [:short])
  defp write({kind, text}, _) when kind in [:int, :float] and is_binary(text), do: text
  defp write(text, path) when is_binary(text), do: [?", escape(text, path, []), ?"]
  defp write({:object, pairs}, path) when is_list(pairs), do: write_object(pairs, path)

  defp write(map, path) when is_map(map) and not is_struct(map),
    do: write_object(Enum.sort(map), path)

  defp write(list, path) when is_list(list) do
    items = Enum.with_index(list, fn item, i -> write(item, "#{path}[#{i}]") end)
    [?[, Enum.intersperse(items, ?,), ?]]
  end

  defp write(x, path) when x in [:infinity, :neg_infinity, :nan] do
    raise ValidationError, path: path, reason: "JSON has no infinity and no NaN"
  end

  defp write(_, path), do: raise(ValidationError, path: path, reason: "not a JSON value")

  defp write_object(pairs, path) do
    fields =
      Enum.map(pairs, fn
        {key, value} when is_binary(key) ->
          [?", escape(key, path, []), ?", ?:, write(value, "#{path}.#{key}")]

        _ ->
          raise ValidationError, path: path, reason: "expected string keys"
      end)

    [?{, Enum.intersperse(fields, ?,), ?}]
  end

  defp escape(<<c, rest::binary>>, path, acc) when c < 0x20 or c in [?", ?\\] do
    escape(rest, path, [acc | escaped(c)])
  end

  defp escape(<<c::utf8, rest::binary>>, path, acc), do: escape(rest, path, [acc | <<c::utf8>>])
  defp escape(<<>>, _, acc), do: acc
  defp escape(_, path, _), do: raise(ValidationError, path: path, reason: "invalid UTF-8")

  defp escaped(?"), do: ~S(\")
  defp escaped(?\\), do: ~S(\\)
  defp escaped(?\n), do: ~S(\n)
  defp escaped(?\r), do: ~S(\r)
  defp escaped(?\t), do: ~S(\t)
  defp escaped(c), do: "\\u" <> String.pad_leading(Integer.to_string(c, 16), 4, "0")

  # The reader passes the rest of the input, and `at` is the path with the whole input for errors.

  @spec fail(binary(), {String.t(), binary()}, String.t()) :: no_return()
  defp fail(rest, {path, text}, reason) do
    raise ValidationError,
      path: path,
      reason: "#{reason} at byte #{byte_size(text) - byte_size(rest)}"
  end

  defp space(<<c, rest::binary>>) when c in ~c" \t\r\n", do: space(rest)
  defp space(rest), do: rest

  defp value(<<c, _::binary>> = rest, at, @max_depth) when c in ~c"[{" do
    fail(rest, at, "too deeply nested")
  end

  defp value("{" <> rest, at, depth) do
    case space(rest) do
      "}" <> rest -> {%{}, rest}
      rest -> object(rest, at, depth + 1, %{})
    end
  end

  defp value("[" <> rest, at, depth) do
    case space(rest) do
      "]" <> rest -> {[], rest}
      rest -> array(rest, at, depth + 1, 0, [])
    end
  end

  defp value("\"" <> rest, at, _), do: string(rest, at, [])
  defp value("true" <> rest, _, _), do: {true, rest}
  defp value("false" <> rest, _, _), do: {false, rest}
  defp value("null" <> rest, _, _), do: {nil, rest}
  defp value(<<c, _::binary>> = rest, at, _) when c == ?- or c in ?0..?9, do: number(rest, at)
  defp value(rest, at, _), do: fail(rest, at, "expected a value")

  defp object("\"" <> rest, {path, text} = at, depth, fields) do
    start = "\"" <> rest
    {key, rest} = string(rest, at, [])
    child = {"#{path}.#{key}", text}
    if is_map_key(fields, key), do: fail(start, child, "duplicate field")

    rest =
      case space(rest) do
        ":" <> rest -> space(rest)
        rest -> fail(rest, child, "expected colon")
      end

    {value, rest} = value(rest, child, depth)
    fields = Map.put(fields, key, value)

    case space(rest) do
      "," <> rest -> object(space(rest), at, depth, fields)
      "}" <> rest -> {fields, rest}
      rest -> fail(rest, at, "expected comma")
    end
  end

  defp object(rest, at, _, _), do: fail(rest, at, "expected string")

  defp array(rest, {path, text} = at, depth, i, items) do
    {value, rest} = value(rest, {"#{path}[#{i}]", text}, depth)

    case space(rest) do
      "," <> rest -> array(space(rest), at, depth, i + 1, [value | items])
      "]" <> rest -> {Enum.reverse(items, [value]), rest}
      rest -> fail(rest, at, "expected comma")
    end
  end

  defp number(text, at) do
    rest =
      case text do
        "-" <> rest -> rest
        rest -> rest
      end

    rest =
      case rest do
        "0" <> rest -> rest
        rest -> digits(rest, at)
      end

    {kind, rest} =
      case rest do
        "." <> rest -> {:float, digits(rest, at)}
        rest -> {:int, rest}
      end

    {kind, rest} =
      case rest do
        <<e, sign, rest::binary>> when e in ~c"eE" and sign in ~c"+-" ->
          {:float, digits(rest, at)}

        <<e, rest::binary>> when e in ~c"eE" ->
          {:float, digits(rest, at)}

        rest ->
          {kind, rest}
      end

    size = byte_size(text) - byte_size(rest)
    if size > @max_number, do: fail(text, at, "number longer than #{@max_number} characters")
    # A copy does not keep the whole input alive.
    {{kind, :binary.copy(binary_part(text, 0, size))}, rest}
  end

  defp digits(<<c, rest::binary>>, _) when c in ?0..?9, do: more_digits(rest)
  defp digits(rest, at), do: fail(rest, at, "expected digit")

  defp more_digits(<<c, rest::binary>>) when c in ?0..?9, do: more_digits(rest)
  defp more_digits(rest), do: rest

  defp string("\"" <> rest, _, acc), do: {IO.iodata_to_binary(acc), rest}

  defp string("\\u" <> rest, at, acc) do
    {char, rest} = unicode(rest, at)
    string(rest, at, [acc | <<char::utf8>>])
  end

  for {name, char} <- [
        {?", ?"},
        {?\\, ?\\},
        {?/, ?/},
        {?b, ?\b},
        {?f, ?\f},
        {?n, ?\n},
        {?r, ?\r},
        {?t, ?\t}
      ] do
    defp string(<<?\\, unquote(name), rest::binary>>, at, acc) do
      string(rest, at, [acc | unquote(<<char>>)])
    end
  end

  defp string("\\" <> _ = rest, at, _), do: fail(rest, at, "invalid escape")
  defp string("", at, _), do: fail("", at, "unterminated string")

  defp string(<<c, _::binary>> = rest, at, _) when c < 0x20,
    do: fail(rest, at, "control character")

  defp string(<<c::utf8, rest::binary>>, at, acc), do: string(rest, at, [acc | <<c::utf8>>])
  defp string(rest, at, _), do: fail(rest, at, "invalid UTF-8")

  # A character beyond U+FFFF is a pair of surrogates.
  defp unicode(text, at) do
    case hex(text, at) do
      {high, "\\u" <> rest} when high in 0xD800..0xDBFF ->
        case hex(rest, at) do
          {low, rest} when low in 0xDC00..0xDFFF ->
            {0x10000 + Bitwise.bsl(high - 0xD800, 10) + low - 0xDC00, rest}

          _ ->
            fail(text, at, "isolated surrogate")
        end

      {char, _} when char in 0xD800..0xDFFF ->
        fail(text, at, "isolated surrogate")

      result ->
        result
    end
  end

  defp hex(<<a, b, c, d, rest::binary>> = text, at) do
    digits = [a, b, c, d]

    if Enum.all?(digits, &(&1 in ?0..?9 or &1 in ?a..?f or &1 in ?A..?F)),
      do: {List.to_integer(digits, 16), rest},
      else: fail(text, at, "invalid Unicode escape")
  end

  defp hex(rest, at), do: fail(rest, at, "invalid Unicode escape")
end
