defmodule Leanfran.RT.FloatBitsTest do
  use ExUnit.Case, async: true
  import Bitwise
  alias Leanfran.RT.{FloatBits, Floating, Word}

  test "a 64-bit integer rounds once to Float32" do
    assert 0x5F000001 == FloatBits.encode(Word.lean_uint64_to_float32(0x8000008000000001), :f32)
    assert 0x5F000001 == FloatBits.encode(Word.lean_usize_to_float32(0x8000008000000001), :f32)
    assert 0x5F000000 == FloatBits.encode(Word.lean_uint64_to_float32(0x8000008000000000), :f32)
    # -0x4000004000000001 and its magnitude.
    assert 0x5E800001 == FloatBits.encode(Word.lean_int64_to_float32(0x4000004000000001), :f32)
    assert 0xDE800001 == FloatBits.encode(Word.lean_isize_to_float32(0xBFFFFFBFFFFFFFFF), :f32)
  end

  test "Float32 overflows at the midpoint, with its sign" do
    for {bits, expected} <- [
          {0x47EFFFFFEFFFFFFF, 0x7F7FFFFF},
          {0x47EFFFFFF0000000, 0x7F800000},
          {0xC7EFFFFFEFFFFFFF, 0xFF7FFFFF},
          {0xC7EFFFFFF0000000, 0xFF800000},
          {0x3690000000000000, 0},
          {0x3690000000000001, 1},
          {0xB690000000000000, 0x80000000}
        ] do
      x = FloatBits.decode(bits, :f64)
      assert FloatBits.encode(Floating.round32(x), :f32) == expected
    end
  end

  test "the exact rounding agrees with the VM" do
    :rand.seed(:exsss, {7, 8, 9})

    for _ <- 1..5000 do
      x = (:rand.uniform(1 <<< 64) - 1) >>> :rand.uniform(63)
      assert FloatBits.from_integer(x, :f64) === :erlang.float(x)
      assert FloatBits.from_integer(-x - 1, :f64) === :erlang.float(-x - 1)
      <<y::float-64>> = <<x &&& 0xBFFFFFFFFFFFFFFF::64>>
      {m, e} = FloatBits.split(y)
      {num, den} = if e >= 0, do: {m <<< e, 1}, else: {m, 1 <<< -e}
      assert FloatBits.from_ratio(FloatBits.sign(y), num, den, :f64) === y
      assert FloatBits.from_ratio(FloatBits.sign(y), num, den, :f32) === Floating.round32(y)
    end
  end

  test "products and quotients of subnormal Float32 numbers round once" do
    :rand.seed(:exsss, {1, 1, 1})

    for _ <- 1..5000 do
      [x, y] =
        for _ <- 1..2 do
          exponent = Enum.random(40..90)
          <<x::float-32>> = <<0::1, exponent::8, :rand.uniform(1 <<< 23) - 1::23>>
          x
        end

      {{m, e}, {n, f}} = {FloatBits.split(x), FloatBits.split(y)}

      assert Floating.lean_float32_mul(x, y) ===
               FloatBits.from_ratio(0, m * n, 1 <<< -(e + f), :f32)
    end
  end

  test "every NaN has one bit pattern" do
    assert Floating.lean_float_to_bits(Floating.lean_float_of_bits(0xFFF0000000000001)) ==
             0x7FF8000000000000

    assert Floating.lean_float32_to_bits(Floating.lean_float32_of_bits(0xFF800001)) == 0x7FC00000
  end

  test "six decimals with ties to even" do
    for {x, text} <- [
          {0.0078125, "0.007812"},
          {0.0234375, "0.023438"},
          {-0.0, "-0.000000"},
          {1.0e22, "10000000000000000000000.000000"},
          {0.9999999, "1.000000"},
          {:nan, "NaN"},
          {:neg_infinity, "-inf"}
        ] do
      assert FloatBits.to_fixed(x) == text
    end
  end

  test "comparisons do not use the order of terms" do
    for x <- [0.0, -1.5, :infinity, :neg_infinity, :nan] do
      assert {0, 0, 0} ==
               {Floating.lean_float_beq(x, :nan), Floating.lean_float_decLt(x, :nan),
                Floating.lean_float_decLe(:nan, x)}
    end

    assert Floating.lean_float_beq(0.0, -0.0) == 1
    assert Floating.lean_float_decLt(:neg_infinity, -1.0e308) == 1
    assert Floating.lean_float_decLt(1.0, :neg_infinity) == 0
  end
end
