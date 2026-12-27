defmodule Leanfran.RT.Floating do
  @moduledoc false
  # Float and Float32. The BEAM has no infinities and no NaN, and an atom is greater than every float,
  # so each function selects the finite case with `is_float/1` before it computes or compares.
  import Bitwise
  alias Leanfran.RT.FloatBits

  # 2^128 - 2^103, halfway from the largest finite Float32 to the next power of 2: it rounds to infinity.
  <<limit::float-64>> = <<0x47EFFFFFF0000000::64>>
  @limit32 limit

  @doc "Rounds a double to a Float32."
  def round32(x) when is_float(x) do
    cond do
      x >= @limit32 ->
        :infinity

      x <= -@limit32 ->
        :neg_infinity

      true ->
        <<y::float-32>> = <<x::float-32>>
        y
    end
  end

  def round32(x), do: x

  # A sum, difference, product, quotient or square root of Float32 numbers has the same Float32 result
  # when it is first rounded to a double, which has more than twice the digits.
  for {type, suffix, round} <- [{:float, "", :itself}, {:float32, "f", :round32}] do
    def unquote(:"lean_#{type}_add")(x, y), do: unquote(round)(add(x, y))
    def unquote(:"lean_#{type}_sub")(x, y), do: unquote(round)(add(x, negate(y)))
    def unquote(:"lean_#{type}_mul")(x, y), do: unquote(round)(multiply(x, y))
    def unquote(:"lean_#{type}_div")(x, y), do: unquote(round)(divide(x, y))
    def unquote(:"lean_#{type}_negate")(x), do: negate(x)
    def unquote(:"lean_#{type}_minimum")(x, y), do: minimum(x, y)
    def unquote(:"lean_#{type}_maximum")(x, y), do: maximum(x, y)
    def unquote(:"lean_#{type}_minimum_number")(:nan, y), do: y
    def unquote(:"lean_#{type}_minimum_number")(x, :nan), do: x
    def unquote(:"lean_#{type}_minimum_number")(x, y), do: minimum(x, y)
    def unquote(:"lean_#{type}_maximum_number")(:nan, y), do: y
    def unquote(:"lean_#{type}_maximum_number")(x, :nan), do: x
    def unquote(:"lean_#{type}_maximum_number")(x, y), do: maximum(x, y)
    def unquote(:"lean_#{type}_beq")(x, y), do: if(x != :nan and x == y, do: 1, else: 0)
    def unquote(:"lean_#{type}_decLt")(x, y), do: if(less(x, y), do: 1, else: 0)

    def unquote(:"lean_#{type}_decLe")(x, y) do
      if (x != :nan and x == y) or less(x, y), do: 1, else: 0
    end

    def unquote(:"lean_#{type}_isnan")(x), do: if(x == :nan, do: 1, else: 0)
    def unquote(:"lean_#{type}_isfinite")(x), do: if(is_float(x), do: 1, else: 0)
    def unquote(:"lean_#{type}_isinf")(x), do: if(x in [:infinity, :neg_infinity], do: 1, else: 0)
    def unquote(:"lean_#{type}_to_string")(x), do: FloatBits.to_fixed(x)
    def unquote(:"lean_#{type}_frexp")(x), do: frexp(x)
    def unquote(:"sqrt#{suffix}")(x), do: unquote(round)(square_root(x))
    def unquote(:"floor#{suffix}")(x), do: if(is_float(x), do: :math.floor(x), else: x)
    def unquote(:"ceil#{suffix}")(x), do: if(is_float(x), do: :math.ceil(x), else: x)
    def unquote(:"round#{suffix}")(x), do: if(is_float(x), do: round_away(x), else: x)
    def unquote(:"fabs#{suffix}")(x), do: magnitude(x)

    for {target, width} <- [uint8: 8, uint16: 16, uint32: 32, uint64: 64, usize: 64] do
      def unquote(:"lean_#{type}_to_#{target}")(x), do: truncate(x, 0, unquote((1 <<< width) - 1))
    end

    for {target, width} <- [int8: 8, int16: 16, int32: 32, int64: 64, isize: 64] do
      def unquote(:"lean_#{type}_to_#{target}")(x) do
        truncate(x, unquote(-(1 <<< (width - 1))), unquote((1 <<< (width - 1)) - 1)) &&&
          unquote((1 <<< width) - 1)
      end
    end
  end

  def lean_float_of_bits(bits), do: FloatBits.decode(bits, :f64)
  def lean_float_to_bits(x), do: FloatBits.encode(x, :f64)
  def lean_float32_of_bits(bits), do: FloatBits.decode(bits, :f32)
  def lean_float32_to_bits(x), do: FloatBits.encode(x, :f32)
  def lean_float_to_float32(x), do: round32(x)
  def lean_float32_to_float(x), do: x
  def lean_float_scaleb(x, n), do: scale(x, n, :f64)
  def lean_float32_scaleb(x, n), do: scale(x, n, :f32)

  defp itself(x), do: x

  defp infinity(0), do: :infinity
  defp infinity(1), do: :neg_infinity

  # `0.0 - x` would lose the sign of a zero.
  defp negate(x) when is_float(x), do: -x
  defp negate(:infinity), do: :neg_infinity
  defp negate(:neg_infinity), do: :infinity
  defp negate(:nan), do: :nan

  # -0.0 is less than 0.0, and a NaN gives a NaN.
  defp minimum(x, y) do
    cond do
      x == :nan or y == :nan -> :nan
      x == y -> if FloatBits.sign(x) == 1, do: x, else: y
      less(x, y) -> x
      true -> y
    end
  end

  defp maximum(x, y), do: negate(minimum(negate(x), negate(y)))

  # The BEAM raises on overflow, where both terms of a sum have the same sign.
  defp add(x, y) when is_float(x) and is_float(y) do
    x + y
  rescue
    ArithmeticError -> infinity(FloatBits.sign(x))
  end

  defp add(:nan, _), do: :nan
  defp add(_, :nan), do: :nan
  defp add(:infinity, :neg_infinity), do: :nan
  defp add(:neg_infinity, :infinity), do: :nan
  defp add(x, y), do: if(is_float(x), do: y, else: x)

  defp multiply(x, y) when is_float(x) and is_float(y) do
    x * y
  rescue
    ArithmeticError -> infinity(product_sign(x, y))
  end

  defp multiply(:nan, _), do: :nan
  defp multiply(_, :nan), do: :nan

  defp multiply(x, y) do
    if zero?(x) or zero?(y), do: :nan, else: infinity(product_sign(x, y))
  end

  defp divide(x, y) when is_float(x) and is_float(y) and y != 0.0 do
    x / y
  rescue
    ArithmeticError -> infinity(product_sign(x, y))
  end

  defp divide(:nan, _), do: :nan
  defp divide(_, :nan), do: :nan

  defp divide(x, y) do
    cond do
      is_float(y) -> if zero?(x), do: :nan, else: infinity(product_sign(x, y))
      is_float(x) -> if product_sign(x, y) == 1, do: -0.0, else: 0.0
      true -> :nan
    end
  end

  defp product_sign(x, y), do: bxor(FloatBits.sign(x), FloatBits.sign(y))

  # `==` holds for both zeros.
  defp zero?(x), do: is_float(x) and x == 0.0

  defp less(x, y) when is_float(x) and is_float(y), do: x < y
  defp less(x, y) when x == :nan or y == :nan, do: false
  defp less(x, y), do: x != y and (x == :neg_infinity or y == :infinity)

  defp square_root(x) when is_float(x), do: if(x < 0, do: :nan, else: :math.sqrt(x))
  defp square_root(:infinity), do: :infinity
  defp square_root(_), do: :nan

  defp magnitude(x) when is_float(x), do: if(FloatBits.sign(x) == 1, do: -x, else: x)
  defp magnitude(:nan), do: :nan
  defp magnitude(_), do: :infinity

  # Halves round away from zero. Doubles from 2^52 are integers.
  defp round_away(x) do
    size = magnitude(x)
    whole = :math.floor(size)
    result = if size < 0x10000000000000 and size - whole >= 0.5, do: whole + 1, else: whole
    if FloatBits.sign(x) == 1, do: -result, else: result
  end

  defp truncate(x, low, high) when is_float(x), do: x |> trunc() |> max(low) |> min(high)
  defp truncate(:infinity, _, high), do: high
  defp truncate(:neg_infinity, low, _), do: low
  defp truncate(:nan, _, _), do: 0

  # x = m * 2^e with 1/2 <= |m| < 1. Zeros, infinities and NaN have the exponent 0.
  defp frexp(x) when is_float(x) and x != 0.0 do
    {m, e} = FloatBits.split(x)
    length = Leanfran.RT.Integer.bit_length(m)
    fraction = m / (1 <<< length)
    {0, if(x < 0, do: -fraction, else: fraction), e + length}
  end

  defp frexp(x), do: {0, x, 0}

  # Lean returns 0 for every number, infinity and NaN when the exponent is below the range of int, and
  # for a negative zero when it is above.
  defp scale(_, n, _) when n < -0x80000000, do: 0.0

  defp scale(x, n, format) when is_float(x) do
    cond do
      x != 0.0 -> FloatBits.scale(x, n, format)
      n > 0x7FFFFFFF -> 0.0
      true -> x
    end
  end

  defp scale(x, _, _), do: x
end
