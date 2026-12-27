defmodule Leanfran.RT.Buffer do
  @moduledoc false
  # Array, FloatArray and ByteArray. Two equal arrays can differ as terms of `:array`, so compare their
  # lists instead of the arrays.
  alias Leanfran.PanicError
  alias Leanfran.RT.Word

  def lean_mk_empty_array, do: :array.new()
  def lean_mk_empty_array_with_capacity(_), do: :array.new()
  def lean_mk_array(size, item), do: :array.new(size: size, fixed: false, default: item)

  def lean_array_mk(list), do: list |> items([]) |> Enum.reverse() |> :array.from_list()

  defp items({1, item, rest}, acc), do: items(rest, [item | acc])
  defp items(0, acc), do: acc

  def lean_array_to_list(array),
    do: :array.foldr(fn _, item, rest -> {1, item, rest} end, 0, array)

  def lean_array_size(array), do: :array.size(array)
  def lean_array_get_size(array), do: :array.size(array)
  def lean_array_sz(array), do: :array.size(array)
  def lean_array_push(array, item), do: :array.set(:array.size(array), item, array)

  # `resize/2` alone would keep the item alive.
  def lean_array_pop(array) do
    case :array.size(array) do
      0 -> array
      size -> :array.resize(size - 1, :array.reset(size - 1, array))
    end
  end

  def lean_array_fget(array, i), do: :array.get(i, array)
  def lean_array_fget_borrowed(array, i), do: :array.get(i, array)
  def lean_array_uget(array, i), do: :array.get(i, array)
  def lean_array_uget_borrowed(array, i), do: :array.get(i, array)
  def lean_array_get(_, array, i), do: checked_get(array, i)
  def lean_array_get_borrowed(_, array, i), do: checked_get(array, i)
  def lean_array_fset(array, i, item), do: :array.set(i, item, array)
  def lean_array_uset(array, i, item), do: :array.set(i, item, array)
  def lean_array_set(array, i, item), do: checked_set(array, i, item)

  def lean_array_fswap(array, i, j) do
    :array.set(j, :array.get(i, array), :array.set(i, :array.get(j, array), array))
  end

  def lean_array_swap(array, i, j) do
    size = :array.size(array)
    if i < size and j < size, do: lean_array_fswap(array, i, j), else: array
  end

  def lean_array_mark_linear(array), do: array
  def lean_array_propagate_mark(_, array), do: array

  defp checked_get(array, i) do
    if i < :array.size(array), do: :array.get(i, array), else: out_of_bounds()
  end

  defp checked_set(array, i, item) do
    if i < :array.size(array), do: :array.set(i, item, array), else: out_of_bounds()
  end

  defp out_of_bounds, do: raise(PanicError, message: "index out of bounds")

  def lean_mk_empty_float_array(_), do: :array.new()
  def lean_float_array_mk(array), do: array
  def lean_float_array_data(array), do: array
  def lean_float_array_size(array), do: :array.size(array)
  def lean_float_array_push(array, x), do: lean_array_push(array, x)
  def lean_float_array_fget(array, i), do: :array.get(i, array)
  def lean_float_array_uget(array, i), do: :array.get(i, array)
  def lean_float_array_get(array, i), do: checked_get(array, i)
  def lean_float_array_fset(array, i, x), do: :array.set(i, x, array)
  def lean_float_array_uset(array, i, x), do: :array.set(i, x, array)
  def lean_float_array_set(array, i, x), do: checked_set(array, i, x)

  def lean_mk_empty_byte_array(_), do: <<>>
  def lean_byte_array_mk(array), do: array |> :array.to_list() |> :erlang.list_to_binary()
  def lean_byte_array_data(bytes), do: bytes |> :binary.bin_to_list() |> :array.from_list()
  def lean_byte_array_size(bytes), do: byte_size(bytes)
  def lean_byte_array_dec_lt(x, y), do: if(x < y, do: 1, else: 0)
  def lean_byte_array_compare(x, y), do: Word.ordering(x, y)
  def lean_sarray_size(bytes), do: byte_size(bytes)
  def lean_byte_array_push(bytes, byte), do: <<bytes::binary, byte>>
  def lean_byte_array_fget(bytes, i), do: :binary.at(bytes, i)
  def lean_byte_array_uget(bytes, i), do: :binary.at(bytes, i)

  def lean_byte_array_get(bytes, i) do
    if i < byte_size(bytes), do: :binary.at(bytes, i), else: out_of_bounds()
  end

  # Each update copies the bytes.
  def lean_byte_array_fset(bytes, i, byte) do
    <<before::binary-size(^i), _, rest::binary>> = bytes
    <<before::binary, byte, rest::binary>>
  end

  def lean_byte_array_uset(bytes, i, byte), do: lean_byte_array_fset(bytes, i, byte)

  def lean_byte_array_set(bytes, i, byte) do
    if i < byte_size(bytes), do: lean_byte_array_fset(bytes, i, byte), else: out_of_bounds()
  end

  def lean_byte_array_hash(bytes), do: Word.hash(bytes)
  def lean_sarray_dec_eq(x, y), do: if(x == y, do: 1, else: 0)
  def lean_sarray_mark_linear(bytes), do: bytes
  def lean_sarray_propagate_mark(_, bytes), do: bytes

  # An offset past the end of the destination appends.
  def lean_byte_array_copy_slice(source, from, target, to, size, _exact) do
    from = min(from, byte_size(source))
    size = min(size, byte_size(source) - from)
    to = min(to, byte_size(target))
    kept = min(to + size, byte_size(target))

    if size == 0 do
      target
    else
      <<binary_part(target, 0, to)::binary, binary_part(source, from, size)::binary,
        binary_part(target, kept, byte_size(target) - kept)::binary>>
    end
  end
end
