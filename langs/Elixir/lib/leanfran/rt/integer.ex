defmodule Leanfran.RT.Integer do
  @moduledoc false
  # Nat and Int. Division by zero gives 0 and leaves the dividend as the remainder.
  import Bitwise
  alias Leanfran.PanicError

  for type <- [:nat, :int] do
    def unquote(:"lean_#{type}_add")(x, y), do: x + y
    def unquote(:"lean_#{type}_mul")(x, y), do: x * y
    def unquote(:"lean_#{type}_pow")(x, y), do: power(x, y)
    def unquote(:"lean_#{type}_land")(x, y), do: x &&& y
    def unquote(:"lean_#{type}_lor")(x, y), do: x ||| y
    def unquote(:"lean_#{type}_repr")(x), do: Integer.to_string(x)
    def unquote(:"lean_#{type}_dec_eq")(x, y), do: if(x == y, do: 1, else: 0)
    def unquote(:"lean_#{type}_dec_le")(x, y), do: if(x <= y, do: 1, else: 0)
    def unquote(:"lean_#{type}_dec_lt")(x, y), do: if(x < y, do: 1, else: 0)
    def unquote(:"lean_#{type}_div")(x, y), do: if(y == 0, do: 0, else: div(x, y))
    def unquote(:"lean_#{type}_div_exact")(x, y), do: if(y == 0, do: 0, else: div(x, y))
    def unquote(:"lean_#{type}_mod")(x, y), do: if(y == 0, do: x, else: rem(x, y))
  end

  def lean_nat_sub(x, y), do: max(x - y, 0)
  def lean_nat_succ(x), do: x + 1
  def lean_nat_pred(x), do: max(x - 1, 0)
  def lean_nat_gcd(x, y), do: Integer.gcd(x, y)
  def lean_nat_lxor(x, y), do: bxor(x, y)
  def lean_nat_log2(x), do: max(bit_length(x) - 1, 0)
  def lean_nat_trailing_zeros(x), do: lean_nat_log2(x &&& -x)
  def lean_int_trailing_zeros(x), do: lean_nat_log2(x &&& -x)
  def lean_nat_extended_gcd(x, y), do: extended_gcd({x, 1, 0}, {y, 0, 1})

  # Each row is a remainder with its coefficients.
  defp extended_gcd({0, _, _}, {r, s, t}), do: {0, r, s, t}

  defp extended_gcd({r, s, t} = row, {last_r, last_s, last_t}) do
    q = div(last_r, r)
    extended_gcd({last_r - q * r, last_s - q * s, last_t - q * t}, row)
  end

  def lean_nat_to_int(x), do: x
  def lean_nat_abs(x), do: abs(x)

  def lean_nat_shiftl(0, _), do: 0
  def lean_nat_shiftl(x, y), do: x <<< exponent(y)
  def lean_nat_shiftr(x, y), do: if(y >= bit_length(x), do: 0, else: x >>> y)

  def lean_nat_powmod(x, y, 0), do: power(x, y)
  def lean_nat_powmod(x, y, m), do: power_mod(rem(x, m), y, m, rem(1, m))

  defp power_mod(_, 0, _, result), do: result

  defp power_mod(x, y, m, result) do
    result = if (y &&& 1) == 1, do: rem(result * x, m), else: result
    power_mod(rem(x * x, m), y >>> 1, m, result)
  end

  def lean_int_sub(x, y), do: x - y
  def lean_int_neg(x), do: -x
  def lean_int_neg_succ_of_nat(x), do: -x - 1
  def lean_int_to_nat(x), do: abs(x)
  def lean_int_xor(x, y), do: bxor(x, y)
  def lean_int_dec_nonneg(x), do: if(x >= 0, do: 1, else: 0)

  # The Euclidean remainder is never negative.
  def lean_int_emod(x, 0), do: x
  def lean_int_emod(x, y), do: Integer.mod(x, abs(y))
  def lean_int_ediv(_, 0), do: 0
  def lean_int_ediv(x, y), do: div(x - lean_int_emod(x, y), y)

  @doc "The number of binary digits of a natural number."
  def bit_length(x) when x < 0x100000000, do: small_length(x, 0)

  def bit_length(x) do
    <<first, rest::binary>> = :binary.encode_unsigned(x)
    small_length(first, 8 * byte_size(rest))
  end

  defp small_length(0, n), do: n
  defp small_length(x, n) when x >= 0x100, do: small_length(x >>> 8, n + 8)
  defp small_length(x, n), do: small_length(x >>> 1, n + 1)

  # Powers of 0, 1 and -1 stay small for every exponent.
  defp power(x, y) when x in -1..1, do: Integer.pow(x, y)
  defp power(x, y), do: Integer.pow(x, exponent(y))

  defp exponent(n) when n <= 0xFFFFFFFF, do: n
  defp exponent(_), do: raise(PanicError, message: "exponent is too big")
end
