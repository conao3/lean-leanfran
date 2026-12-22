defmodule Leanfran.RT.FloatBits do
  @moduledoc false
  # The bit patterns of IEEE 754 numbers, and the one function that rounds an exact number to them.
  import Bitwise
  alias Leanfran.RT.Integer, as: Int

  @type value :: float() | :infinity | :neg_infinity | :nan
  @type format :: :f64 | :f32

  # {digits of the significand, exponent of the least subnormal, bits of infinity}
  defp format(:f64), do: {53, -1074, 0x7FF0000000000000}
  defp format(:f32), do: {24, -149, 0x7F800000}

  @doc "The bits of the number nearest to `num / den`, with ties to even, for `num >= 0` and `den > 0`."
  @spec round_ratio(non_neg_integer(), pos_integer(), format()) :: non_neg_integer()
  def round_ratio(0, _, _), do: 0

  def round_ratio(num, den, format) do
    {digits, least, infinity} = format(format)
    # The unit of the last place, from the binary exponent of the number.
    unit = max(exponent(num, den) - digits + 1, least)
    {num, den} = if unit >= 0, do: {num, den <<< unit}, else: {num <<< -unit, den}
    significand = round_even(num, den)
    # The hidden bit of the significand adds 1 to the exponent field, and so does a carry.
    min(((unit - least) <<< (digits - 1)) + significand, infinity)
  end

  defp exponent(num, den) do
    k = Int.bit_length(num) - Int.bit_length(den)
    reached = if k >= 0, do: num >= den <<< k, else: num <<< -k >= den
    if reached, do: k, else: k - 1
  end

  defp round_even(num, den) do
    quotient = div(num, den)
    twice = 2 * rem(num, den)

    if twice > den or (twice == den and (quotient &&& 1) == 1),
      do: quotient + 1,
      else: quotient
  end

  @doc "The number of a bit pattern. Every NaN is `:nan`."
  @spec decode(non_neg_integer(), format()) :: value()
  def decode(bits, :f64) do
    case <<bits::64>> do
      <<x::float-64>> -> x
      <<0::1, _::11, 0::52>> -> :infinity
      <<1::1, _::11, 0::52>> -> :neg_infinity
      _ -> :nan
    end
  end

  def decode(bits, :f32) do
    case <<bits::32>> do
      <<x::float-32>> -> x
      <<0::1, _::8, 0::23>> -> :infinity
      <<1::1, _::8, 0::23>> -> :neg_infinity
      _ -> :nan
    end
  end

  @doc "The bit pattern of a number, where NaN is the one that Lean prints."
  @spec encode(value(), format()) :: non_neg_integer()
  def encode(:infinity, :f64), do: 0x7FF0000000000000
  def encode(:neg_infinity, :f64), do: 0xFFF0000000000000
  def encode(:nan, :f64), do: 0x7FF8000000000000
  def encode(:infinity, :f32), do: 0x7F800000
  def encode(:neg_infinity, :f32), do: 0xFF800000
  def encode(:nan, :f32), do: 0x7FC00000

  def encode(x, :f64) do
    <<bits::64>> = <<x::float-64>>
    bits
  end

  def encode(x, :f32) do
    <<bits::32>> = <<x::float-32>>
    bits
  end

  @doc "1 for a negative number or a negative zero, and 0 otherwise."
  @spec sign(value()) :: 0 | 1
  def sign(:infinity), do: 0
  def sign(:neg_infinity), do: 1

  def sign(x) when is_float(x) do
    <<sign::1, _::63>> = <<x::float-64>>
    sign
  end

  @doc "The integers with `abs(x) = m * 2^e`."
  @spec split(float()) :: {non_neg_integer(), integer()}
  def split(x) do
    case <<x::float-64>> do
      <<_::1, 0::11, m::52>> -> {m, -1074}
      <<_::1, e::11, m::52>> -> {m ||| 1 <<< 52, e - 1075}
    end
  end

  @doc "The number nearest to `num / den` with the sign bit `sign`."
  @spec from_ratio(0 | 1, non_neg_integer(), pos_integer(), format()) :: value()
  def from_ratio(sign, num, den, format) do
    shift = if format == :f64, do: 63, else: 31
    decode(sign <<< shift ||| round_ratio(num, den, format), format)
  end

  @spec from_integer(integer(), format()) :: value()
  def from_integer(x, format), do: from_ratio(if(x < 0, do: 1, else: 0), abs(x), 1, format)

  @doc "`x * 2^n` after one rounding."
  @spec scale(float(), integer(), format()) :: value()
  def scale(x, n, format) do
    {m, e} = split(x)
    # Every double is zero or infinite well before these exponents.
    e = e + min(max(n, -5000), 5000)

    if e >= 0,
      do: from_ratio(sign(x), m <<< e, 1, format),
      else: from_ratio(sign(x), m, 1 <<< -e, format)
  end

  @doc "The number nearest to a decimal number in the syntax of JSON."
  @spec from_decimal(String.t(), format()) :: value()
  def from_decimal(text, format) do
    {sign, text} =
      case text do
        "-" <> rest -> {1, rest}
        _ -> {0, text}
      end

    {number, power} =
      case String.split(text, ["e", "E"]) do
        [number, power] -> {number, String.to_integer(power)}
        [number] -> {number, 0}
      end

    {digits, power} =
      case String.split(number, ".") do
        [whole, fraction] -> {whole <> fraction, power - byte_size(fraction)}
        [whole] -> {whole, power}
      end

    m = String.to_integer(digits)

    cond do
      m == 0 -> from_ratio(sign, 0, 1, format)
      # Stop before computing a huge power: 0.0...1 has the leading digits as zeros.
      byte_size(digits) + power < -400 -> from_ratio(sign, 0, 1, format)
      byte_size(Integer.to_string(m)) + power > 400 -> overflow(sign)
      power >= 0 -> from_ratio(sign, m * Integer.pow(10, power), 1, format)
      true -> from_ratio(sign, m, Integer.pow(10, -power), format)
    end
  end

  defp overflow(0), do: :infinity
  defp overflow(1), do: :neg_infinity

  @doc "The format `%f` of C: six decimals of the exact number, with ties to even."
  @spec to_fixed(value()) :: String.t()
  def to_fixed(:nan), do: "NaN"
  def to_fixed(:infinity), do: "inf"
  def to_fixed(:neg_infinity), do: "-inf"

  def to_fixed(x) do
    {m, e} = split(x)
    m = m * 1_000_000
    scaled = if e >= 0, do: m <<< e, else: round_even(m, 1 <<< -e)
    fraction = scaled |> rem(1_000_000) |> Integer.to_string() |> String.pad_leading(6, "0")
    sign = if sign(x) == 1, do: "-", else: ""
    "#{sign}#{div(scaled, 1_000_000)}.#{fraction}"
  end
end
