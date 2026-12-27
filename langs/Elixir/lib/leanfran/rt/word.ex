defmodule Leanfran.RT.Word do
  @moduledoc false
  # Fixed-width integers as bit patterns, with the arithmetic of lean.h: results wrap, shifts use the
  # count modulo the width, division by zero gives 0 and leaves the dividend as the remainder, and
  # MIN / -1 is MIN.
  import Bitwise
  alias Leanfran.RT.{FloatBits, Floating}
  alias Leanfran.RT.Integer, as: Int

  unsigned = [uint8: 8, uint16: 16, uint32: 32, uint64: 64, usize: 64]
  signed = [int8: 8, int16: 16, int32: 32, int64: 64, isize: 64]

  for {type, width} <- unsigned ++ signed do
    mask = (1 <<< width) - 1
    sign = if Keyword.has_key?(signed, type), do: 1 <<< (width - 1), else: 0
    name = &:"lean_#{type}_#{&1}"
    # The number that a bit pattern stands for.
    value = fn x ->
      if sign == 0, do: x, else: quote(do: bxor(unquote(x), unquote(sign)) - unquote(sign))
    end

    [x, y] = [Macro.var(:x, __MODULE__), Macro.var(:y, __MODULE__)]

    def unquote(name.("add"))(x, y), do: x + y &&& unquote(mask)
    def unquote(name.("sub"))(x, y), do: x - y &&& unquote(mask)
    def unquote(name.("mul"))(x, y), do: x * y &&& unquote(mask)
    def unquote(name.("neg"))(x), do: -x &&& unquote(mask)
    def unquote(name.("land"))(x, y), do: x &&& y
    def unquote(name.("lor"))(x, y), do: x ||| y
    def unquote(name.("xor"))(x, y), do: bxor(x, y)
    def unquote(name.("complement"))(x), do: bxor(x, unquote(mask))
    def unquote(name.("dec_eq"))(x, y), do: if(x == y, do: 1, else: 0)

    def unquote(name.("div"))(unquote(x), unquote(y)) do
      Int.lean_int_div(unquote(value.(x)), unquote(value.(y))) &&& unquote(mask)
    end

    def unquote(name.("mod"))(unquote(x), unquote(y)) do
      Int.lean_int_mod(unquote(value.(x)), unquote(value.(y))) &&& unquote(mask)
    end

    def unquote(name.("shift_left"))(x, y), do: x <<< rem(y, unquote(width)) &&& unquote(mask)

    def unquote(name.("shift_right"))(unquote(x), y) do
      unquote(value.(x)) >>> rem(y, unquote(width)) &&& unquote(mask)
    end

    def unquote(name.("dec_le"))(unquote(x), unquote(y)) do
      if unquote(value.(x)) <= unquote(value.(y)), do: 1, else: 0
    end

    def unquote(name.("dec_lt"))(unquote(x), unquote(y)) do
      if unquote(value.(x)) < unquote(value.(y)), do: 1, else: 0
    end

    def unquote(name.("of_nat"))(x), do: x &&& unquote(mask)
    def unquote(:"lean_bool_to_#{type}")(x), do: x
    def unquote(name.("to_float"))(unquote(x)), do: :erlang.float(unquote(value.(x)))

    # A 64-bit integer that passes through a double can round twice.
    if width == 64 do
      def unquote(name.("to_float32"))(unquote(x)),
        do: FloatBits.from_integer(unquote(value.(x)), :f32)
    else
      def unquote(name.("to_float32"))(unquote(x)),
        do: Floating.round32(:erlang.float(unquote(value.(x))))
    end

    if sign == 0 do
      def unquote(name.("of_nat_mk"))(x), do: x &&& unquote(mask)
      def unquote(name.("to_nat"))(x), do: x
      def unquote(name.("log2"))(x), do: Int.lean_nat_log2(x)
    else
      def unquote(name.("of_int"))(x), do: x &&& unquote(mask)
      def unquote(name.("to_int"))(unquote(x)), do: unquote(value.(x))
      def unquote(name.("abs"))(unquote(x)), do: abs(unquote(value.(x))) &&& unquote(mask)
    end

    for {target, size} <- if(sign == 0, do: unsigned, else: signed), target != type do
      def unquote(name.("to_#{target}"))(unquote(x)) do
        unquote(value.(x)) &&& unquote((1 <<< size) - 1)
      end
    end
  end

  def lean_int64_to_int_sint(x), do: lean_int64_to_int(x)

  @multiplier 0xC6A4A7935BD1E995
  @mask64 0xFFFFFFFFFFFFFFFF

  def lean_uint64_mix_hash(h, k) do
    k = k * @multiplier &&& @mask64
    k = bxor(k, bxor(k >>> 47, @multiplier))
    bxor(h, k) * @multiplier &&& @mask64
  end

  @doc "MurmurHash64A with the seed 11, by which Lean hashes strings and byte arrays."
  def hash(bytes), do: hash(bytes, bxor(11, byte_size(bytes) * @multiplier &&& @mask64))

  defp hash(<<word::little-64, rest::binary>>, h) do
    k = word * @multiplier &&& @mask64
    k = bxor(k, k >>> 47) * @multiplier &&& @mask64
    hash(rest, bxor(h, k) * @multiplier &&& @mask64)
  end

  defp hash(<<>>, h), do: finish(h)

  defp hash(rest, h) do
    finish(bxor(h, :binary.decode_unsigned(rest, :little)) * @multiplier &&& @mask64)
  end

  defp finish(h) do
    h = bxor(h, h >>> 47) * @multiplier &&& @mask64
    bxor(h, h >>> 47)
  end

  def lean_uint32_mix_hash(h, k) do
    k = k * 0xCC9E2D51 &&& 0xFFFFFFFF
    h = bxor(h, bxor(k, k >>> 15) * 0x1B873593 &&& 0xFFFFFFFF)
    ((h <<< 13 &&& 0xFFFFFFFF) ||| h >>> 19) * 5 + 0xE6546B64 &&& 0xFFFFFFFF
  end

  def lean_uint64_mul_mod(x, y, m), do: Int.lean_nat_mod(x * y, m) &&& @mask64

  @doc "The index of the constructor of `Ordering` for two binaries."
  def ordering(x, y) when x < y, do: 0
  def ordering(x, y), do: if(x == y, do: 1, else: 2)
end
