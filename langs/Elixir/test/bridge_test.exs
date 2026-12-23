defmodule Leanfran.RT.BridgeTest do
  use ExUnit.Case, async: true
  alias Leanfran.RT.Bridge
  alias Leanfran.ValidationError

  defmodule Host do
    use Leanfran.Verify

    model(:narrow, params: [x: :int8, n: :nat, s: :string], returns: :int, refines: "narrow")
    def narrow(x, n, s), do: x + n + byte_size(s)

    model(:nested,
      params: [xs: {:list, {:prod, :uint8, {:option, :isize}}}, e: {:except, :int16, :usize}],
      returns: :nat,
      refines: "nested"
    )

    def nested(xs, _), do: length(xs)

    model(:fails, params: [x: :int], returns: :int, refines: "fails")
    def fails(x), do: raise("fails for #{x}")

    model(:wrong, params: [x: :int], returns: :int, refines: "wrong")
    def wrong(x), do: x

    def plain(x), do: {:some, x}
  end

  defp call(name, params, result, raw, module \\ Host),
    do: Bridge.call(module, name, params, result, raw, fn -> :original end)

  test "a function gets public values, and its result becomes a value of generated code" do
    params = [{:sint, 8}, :nat, :string]
    assert call(:narrow, params, {:sint, 8}, [0xFF, 3, "é"]) == 4
    assert call(:narrow, params, {:sint, 8}, [0x80, 0, ""]) == 0x80

    assert call(:plain, [{:array, :bool}], {:option, {:list, :bool}}, [:array.from_list([1])]) ==
             {1, {1, 1, 0}}
  end

  test "the Lean definition computes the result for an argument outside of the contract" do
    params = [:int, :int, :string]
    assert call(:narrow, params, :int, [127, 0, ""]) == 127
    assert call(:narrow, params, :int, [128, 0, ""]) == :original
    assert call(:narrow, params, :int, [-129, 0, ""]) == :original
    assert call(:narrow, params, :int, [0, -1, ""]) == :original
  end

  test "the parts of a value can be outside of the contract" do
    params = [{:list, {:prod, :int, {:option, :int}}}, {:except, :int, :int}]
    pairs = fn xs -> List.foldr(xs, 0, fn {a, b}, rest -> {1, {0, a, b}, rest} end) end
    ok = pairs.([{255, 0}, {0, {1, -(2 ** 63)}}])
    assert call(:nested, params, :nat, [ok, {1, 2 ** 64 - 1}]) == 2
    assert call(:nested, params, :nat, [ok, {0, -(2 ** 15)}]) == 2
    assert call(:nested, params, :nat, [ok, {1, 2 ** 64}]) == :original
    assert call(:nested, params, :nat, [ok, {0, 2 ** 15}]) == :original
    assert call(:nested, params, :nat, [pairs.([{0, 0}, {256, 0}]), {1, 0}]) == :original
    assert call(:nested, params, :nat, [pairs.([{0, {1, 2 ** 63}}]), {1, 0}]) == :original
  end

  test "errors reach the caller" do
    assert_raise RuntimeError, "fails for 1", fn -> call(:fails, [:int], :int, [1]) end
    assert_raise UndefinedFunctionError, fn -> call(:missing, [:int], :int, [1]) end
    assert_raise UndefinedFunctionError, fn -> call(:f, [:int], :int, [1], Missing.Host) end
    error = assert_raise ValidationError, fn -> call(:wrong, [:int], :nat, [-1]) end
    assert error.path == "$result"
  end
end
