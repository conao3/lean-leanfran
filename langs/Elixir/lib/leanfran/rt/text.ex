defmodule Leanfran.RT.Text do
  @moduledoc false
  # A String is valid UTF-8, and a position is a byte offset, which can be outside the string or inside
  # a character.
  alias Leanfran.PanicError
  alias Leanfran.RT.Word

  defguardp continuation(byte) when byte in 0x80..0xBF

  def lean_string_mk(list), do: list |> characters([]) |> IO.iodata_to_binary()

  defp characters({1, char, rest}, acc), do: characters(rest, [acc | <<char::utf8>>])
  defp characters(0, acc), do: acc

  def lean_string_data(text), do: List.foldr(String.to_charlist(text), 0, &{1, &1, &2})
  def lean_string_push(text, char), do: <<text::binary, char::utf8>>
  def lean_string_append(x, y), do: <<x::binary, y::binary>>
  def lean_string_hash(text), do: Word.hash(text)
  def lean_string_length(text), do: count(text, 0)

  defp count(<<_::utf8, rest::binary>>, n), do: count(rest, n + 1)
  defp count(<<>>, n), do: n

  def lean_string_utf8_byte_size(text), do: byte_size(text)
  # The BEAM compares binaries by their bytes.
  def lean_string_dec_eq(x, y), do: if(x == y, do: 1, else: 0)
  def lean_string_dec_lt(x, y), do: if(x < y, do: 1, else: 0)

  def lean_string_compare(x, y) do
    cond do
      x < y -> 0
      x == y -> 1
      true -> 2
    end
  end

  def lean_string_memcmp(x, y, start, other, size) do
    if binary_part(x, start, size) == binary_part(y, other, size), do: 1, else: 0
  end

  def lean_string_memcmp_lt(x, y, start, other, size) do
    if binary_part(x, start, size) < binary_part(y, other, size), do: 1, else: 0
  end

  def lean_string_memcmp_compare(x, y, start, other, size) do
    Word.ordering(binary_part(x, start, size), binary_part(y, other, size))
  end

  def lean_string_to_utf8(text), do: text
  def lean_string_from_utf8_unchecked(bytes), do: bytes
  def lean_string_validate_utf8(bytes), do: if(String.valid?(bytes), do: 1, else: 0)
  def lean_string_of_usize(n), do: Integer.to_string(n)
  def lean_string_mark_linear(text), do: text
  def lean_string_propagate_mark(_, text), do: text

  # A position without a character reads as the default character.
  def lean_string_utf8_get(text, i) do
    case character(text, i) do
      nil -> ?A
      char -> char
    end
  end

  def lean_string_utf8_get_fast(text, i), do: character(text, i)

  def lean_string_utf8_get_opt(text, i) do
    case character(text, i) do
      nil -> 0
      char -> {1, char}
    end
  end

  def lean_string_utf8_get_bang(text, i) do
    character(text, i) || raise(PanicError, message: "invalid string position")
  end

  # Strings are valid, so the pattern fails only outside the string and inside a character.
  defp character(text, i) when i < byte_size(text) do
    case text do
      <<_::binary-size(^i), char::utf8, _::binary>> -> char
      _ -> nil
    end
  end

  defp character(_, _), do: nil

  # The position after a byte that continues a character is the next byte.
  def lean_string_utf8_next(text, i) when i < byte_size(text), do: i + size(:binary.at(text, i))
  def lean_string_utf8_next(_, i), do: i + 1
  def lean_string_utf8_next_fast(text, i), do: i + size(:binary.at(text, i))

  defp size(byte) when byte < 0xC0, do: 1
  defp size(byte) when byte < 0xE0, do: 2
  defp size(byte) when byte < 0xF0, do: 3
  defp size(_), do: 4

  def lean_string_utf8_prev(_, 0), do: 0
  def lean_string_utf8_prev(text, i) when i > byte_size(text), do: i - 1
  def lean_string_utf8_prev(text, i), do: start(text, i - 1)

  defp start(_, 0), do: 0

  defp start(text, i) do
    if continuation(:binary.at(text, i)), do: start(text, i - 1), else: i
  end

  def lean_string_utf8_at_end(text, i), do: if(i >= byte_size(text), do: 1, else: 0)
  def lean_string_is_valid_pos(text, i), do: if(boundary?(text, i), do: 1, else: 0)

  defp boundary?(text, i) when i < byte_size(text), do: not continuation(:binary.at(text, i))
  defp boundary?(text, i), do: i == byte_size(text)

  def lean_string_get_byte_fast(text, i), do: :binary.at(text, i)
  def lean_string_uget_byte_fast(text, i), do: :binary.at(text, i)

  def lean_string_utf8_set(text, i, char) when i < byte_size(text) do
    case text do
      <<before::binary-size(^i), _::utf8, rest::binary>> ->
        <<before::binary, char::utf8, rest::binary>>

      _ ->
        text
    end
  end

  def lean_string_utf8_set(text, _, _), do: text

  # A start inside a character gives "". An end inside a character or past the string extends to the end.
  def lean_string_utf8_extract(text, first, last) do
    if first < last and first < byte_size(text) and boundary?(text, first) do
      last = if boundary?(text, last), do: last, else: byte_size(text)
      binary_part(text, first, last - first)
    else
      ""
    end
  end

  def lean_string_utf8_extract_fast(text, first, last) do
    if first < last, do: binary_part(text, first, last - first), else: ""
  end

  # A slice has the fields str, startInclusive and endExclusive.
  defp slice({_, text, first, last}), do: binary_part(text, first, last - first)

  def lean_slice_hash(x), do: Word.hash(slice(x))
  def lean_slice_dec_lt(x, y), do: if(slice(x) < slice(y), do: 1, else: 0)
end
