defmodule Leanfran.JsonTest do
  use ExUnit.Case, async: true
  alias Leanfran.{Json, ValidationError}

  defp error(text) do
    assert_raise(ValidationError, fn -> Json.parse(text) end)
  end

  test "values" do
    assert Json.parse(~S( { "a" : [ 1 , -0, 2.50, 1e3, 1E-2 ], "b":{}, "c":[],"d":null} )) == %{
             "a" => [
               {:int, "1"},
               {:int, "-0"},
               {:float, "2.50"},
               {:float, "1e3"},
               {:float, "1E-2"}
             ],
             "b" => %{},
             "c" => [],
             "d" => nil
           }

    assert Json.parse("true") == true
    assert Json.parse("\tfalse\r\n") == false
    assert Json.parse(~S("a\"\\\/\b\f\n\r\t\u0041\u00e9\uD83C\udf4e猫")) == "a\"\\/\b\f\n\r\tAé🍎猫"
  end

  test "syntax errors have a path and an offset" do
    for {text, path, reason} <- [
          {"", "$", "expected a value at byte 0"},
          {"1 2", "$", "trailing input at byte 2"},
          {"[1,]", "$[1]", "expected a value at byte 3"},
          {"[1 2]", "$", "expected comma at byte 3"},
          {~S({"a":[0,{"b":tru}]}), "$.a[1].b", "expected a value at byte 13"},
          {~S({"a" 1}), "$.a", "expected colon at byte 5"},
          {~S({"a":1,}), "$", "expected string at byte 7"},
          {~S({a:1}), "$", "expected string at byte 1"},
          {"01", "$", "trailing input at byte 1"},
          {"-", "$", "expected digit at byte 1"},
          {"1.", "$", "expected digit at byte 2"},
          {"1e+", "$", "expected digit at byte 3"},
          {".5", "$", "expected a value at byte 0"},
          {"+1", "$", "expected a value at byte 0"},
          {"NaN", "$", "expected a value at byte 0"},
          {"Infinity", "$", "expected a value at byte 0"},
          {"-Infinity", "$", "expected digit at byte 1"},
          {"\uFEFF1", "$", "expected a value at byte 0"},
          {"\"a", "$", "unterminated string at byte 2"},
          {"\"\n\"", "$", "control character at byte 1"},
          {"\"\0\"", "$", "control character at byte 1"},
          {~S("\x"), "$", "invalid escape at byte 1"},
          {~S("\u12"), "$", "invalid Unicode escape at byte 3"},
          {~S("\u+123"), "$", "invalid Unicode escape at byte 3"},
          {"\"\xFF\"", "$", "invalid UTF-8 at byte 1"},
          {"\"\xED\xA0\x80\"", "$", "invalid UTF-8 at byte 1"}
        ] do
      error = error(text)
      assert {text, error.path, error.reason} == {text, path, reason}
      assert Exception.message(error) == "#{path}: #{reason}"
    end
  end

  test "surrogates must be pairs" do
    for text <- [
          ~S("\ud800"),
          ~S("\udc00"),
          ~S("\ud800\u0041"),
          ~S("\ud800\ud800"),
          ~S("\ud800x")
        ] do
      assert error(text).reason =~ "isolated surrogate"
    end
  end

  test "a repeated key is an error after decoding" do
    error = error(~S({"x":true,"\u0078":null}))
    assert error.path == "$.x"
    assert error.reason == "duplicate field at byte 10"
  end

  test "nesting stops at 128" do
    nested = fn n -> String.duplicate("[", n) <> String.duplicate("]", n) end
    assert Json.parse(nested.(128)) |> List.flatten() == []
    assert error(nested.(129)).reason == "too deeply nested at byte 128"
    objects = String.duplicate(~S({"a":), 128)
    assert error(objects <> "{}").reason =~ "too deeply nested"
    assert error(String.duplicate("[", 1_000_000)).reason =~ "too deeply nested"
  end

  test "a number has at most 4096 characters" do
    digits = String.duplicate("9", 4096)
    assert Json.parse(digits) == {:int, digits}
    assert Json.to_integer({:int, digits}, "$") == Integer.pow(10, 4096) - 1
    assert error(digits <> "9").reason == "number longer than 4096 characters at byte 0"
    assert error("[-" <> digits <> "]").path == "$[0]"
  end

  test "integers and floats stay apart" do
    assert Json.to_integer({:int, "-12"}, "$") == -12

    assert_raise ValidationError, "$.n: expected integer", fn ->
      Json.to_integer({:float, "1.0"}, "$.n")
    end

    assert Json.to_float({:int, "3"}, :f64, "$") === 3.0

    assert_raise ValidationError, "$.n: expected number", fn ->
      Json.to_float("1", :f64, "$.n")
    end
  end

  test "floats round once, and stop outside their range" do
    assert Json.to_float({:float, "0.1"}, :f32, "$") === 0.10000000149011612
    # The nearest double is halfway between two Float32 numbers, and the text is above it.
    assert Json.to_float({:float, "1.00000005960464477540"}, :f32, "$") ===
             1.00000011920928955078125

    assert Json.to_float({:float, "-0.0"}, :f64, "$") === -0.0
    assert Json.to_float({:float, "1e-999999999999"}, :f64, "$") === 0.0
    assert Json.to_float({:float, "0e999999999999"}, :f64, "$") === 0.0

    for {text, format} <- [{"1e309", :f64}, {"-1e999999999999", :f64}, {"3.5e38", :f32}] do
      assert_raise ValidationError, "$.x: number out of range", fn ->
        Json.to_float({:float, text}, format, "$.x")
      end
    end
  end

  test "writing" do
    assert Json.encode({:object, [{"b", 1}, {"a", [nil, true, -2.5, "é\"\\\n\x01"]}]}) ==
             ~S({"b":1,"a":[null,true,-2.5,"é\"\\\n\u0001"]})

    assert Json.encode(%{"b" => [], "a" => %{}}) == ~S({"a":{},"b":[]})
    assert Json.encode(-0.0) == "-0.0"
    assert Json.encode({:float, "1.50"}) == "1.50"
    text = ~S({"a":[1,2.50,"x",{"b":null}],"c":false})
    assert text |> Json.parse() |> Json.encode() == text
  end

  test "values without JSON" do
    for {value, path} <- [
          {[1, :nan], "$[1]"},
          {%{"a" => :infinity}, "$.a"},
          {{:object, [{"a", [:neg_infinity]}]}, "$.a[0]"},
          {%{a: 1}, "$"},
          {:atom, "$"},
          {["\xFF"], "$[0]"}
        ] do
      assert assert_raise(ValidationError, fn -> Json.encode(value) end).path == path
    end
  end

  test "random floats return from their text" do
    :rand.seed(:exsss, {4, 5, 6})

    for _ <- 1..5000 do
      <<x::float-64>> = <<random_finite()::64>>
      kind = Json.parse(Json.encode(x))
      assert Json.to_float(kind, :f64, "$") === x
    end
  end

  defp random_finite do
    bits = :rand.uniform(0x10000000000000000) - 1

    if Bitwise.band(bits, 0x7FF0000000000000) == 0x7FF0000000000000,
      do: random_finite(),
      else: bits
  end
end
