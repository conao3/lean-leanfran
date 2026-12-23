Code.ensure_loaded?(Example.Boundaries) || raise "run maint/Elixir/test-boundaries.sh first"

defmodule BoundariesTest do
  use ExUnit.Case, async: true
  alias Example.Boundaries, as: Api
  alias Leanfran.{Bytes, IOError, PanicError, ValidationError}

  @output Path.expand("../..", :code.which(Api))
  @max64 0xFFFFFFFFFFFFFFFF
  @min64 -0x8000000000000000

  defp invalid(path, function) do
    error = assert_raise(ValidationError, function)
    assert error.path == path, "expected #{path}, found #{Exception.message(error)}"
  end

  defp invalid_json(path, type, text) do
    assert {:error, %ValidationError{path: ^path}} = type.from_json(text)
    invalid(path, fn -> type.from_json!(text) end)
  end

  defp data, do: Bytes.new(<<0, 255>>)

  defp packet(children) do
    Api.Packet.new(
      data: data(),
      tree: %Api.Tree.Branch{children: children},
      color: :red,
      nested: [:none, {:some, :none}, {:some, {:some, data()}}],
      unit: {:some, :unit},
      pair: {data(), {:ok, data()}},
      small: Api.Small.new(1)
    )
  end

  defp mixed(fields \\ []) do
    [obj: 5, size: @max64, idx: @min64, f: 1.5, f32: -2.0, flag: true, cp: "🍎", signed: -128]
    |> Keyword.merge(fields)
    |> Api.Mixed.new()
  end

  defp limits(fields \\ []) do
    [
      json_schema: 3,
      to_json: "猫",
      from_json: [1, 2],
      xs: [true],
      big: 2 ** 64,
      inline_value: {:some, 3}
    ]
    |> Keyword.merge(fields)
    |> Api.Limits.new()
  end

  defp widths do
    %Api.Widths{
      u8: 255,
      u16: 65_535,
      u32: 0xFFFFFFFF,
      u64: @max64,
      i8: -128,
      i16: -32_768,
      i32: -2_147_483_648,
      i64: @min64,
      signed: -1,
      bound: 4
    }
  end

  defp forest do
    %Api.Forest.More{json_schema: %Api.Grove.ToJson{from_json: :empty}}
  end

  test "Bytes accepts only the Base64 of RFC 4648" do
    assert Bytes.to_base64(data()) == "AP8=" and Bytes.from_base64("AP8=") == data()
    assert Bytes.size(data()) == 2 and Bytes.to_binary(data()) == <<0, 255>>
    assert Bytes.from_base64("") == Bytes.new("")

    for text <- ["AP8", "AP8=\n", " AP8=", "_w==", "AA=A", "====", "AP9=", "/x==", nil] do
      invalid("$.x", fn -> Bytes.from_base64(text, "$.x") end)
    end

    invalid("$", fn -> Bytes.new(1) end)
    invalid("$", fn -> Bytes.new(<<1::1>>) end)
  end

  test "constructors check the fields and the invariants" do
    assert Api.Small.new(2) == %Api.Small{value: 2}
    invalid("$.value", fn -> Api.Small.new(3) end)
    invalid("$.value", fn -> Api.Small.new("1") end)
    assert limits() == Api.Limits.new(Map.from_struct(limits()))
    invalid("$.lower", fn -> limits(json_schema: 2) end)
    invalid("$.short", fn -> limits(to_json: "abcd") end)
    invalid("$.few", fn -> limits(from_json: [1, 2, 3]) end)
    invalid("$.inlineValue.value", fn -> limits(inline_value: {:some, 4}) end)
    invalid("$.big", fn -> limits(big: 2 ** 64 + 1) end)
    invalid("$.toJson", fn -> limits(to_json: <<0xED, 0xA0, 0x80>>) end)
    invalid("$.fromJson", fn -> limits(from_json: nil) end)
    invalid("$.fromJson", fn -> limits(from_json: [1 | 2]) end)
    invalid("$.fromJson[1]", fn -> limits(from_json: [1, -1]) end)
    invalid("$.jsonSchema", fn -> Api.Limits.new(%{}) end)
    invalid("$", fn -> limits(other: 1) end)
    invalid("$", fn -> Api.Reserved.new(hash: 1, hash: 1, class: 2, to_h: 3) end)
    invalid("$", fn -> Api.Reserved.new([1]) end)
    invalid("$.fields.children", fn -> Api.Tree.Branch.new(children: nil) end)
    leaf = Api.Tree.Leaf.new(data: data())
    invalid("$.fields.children[1]", fn -> Api.Tree.Branch.new(children: [leaf, nil]) end)
    assert Api.nothing(%Api.Nothing{}) == Api.Nothing.new([])
    assert Api.nothings([%Api.Nothing{}, %Api.Nothing{}]) == [%Api.Nothing{}, %Api.Nothing{}]
  end

  test "validate/1 checks a value" do
    assert Api.Small.validate(%Api.Small{value: 1}) == {:ok, %Api.Small{value: 1}}
    assert {:error, %ValidationError{path: "$.value"}} = Api.Small.validate(%Api.Small{value: 3})
    assert Api.Color.validate(:red) == {:ok, :red}
    assert {:error, %ValidationError{path: "$"}} = Api.Color.validate(:blue)
    leaf = %Api.Tree.Leaf{data: data()}
    assert Api.Tree.validate(leaf) == {:ok, leaf} and Api.Tree.Leaf.validate(leaf) == {:ok, leaf}
    assert {:error, %ValidationError{path: "$"}} = Api.Tree.Branch.validate(leaf)
    invalid("$", fn -> Api.Tree.Branch.to_json(leaf) end)
  end

  test "functions and to_json/1 reject forged structs" do
    small = Api.Small.new(1)

    # The compiler sees these errors in literal structs.
    for forged <- [
          Map.put(small, :other, 1),
          Map.delete(small, :value),
          Map.put(small, :value, 3),
          Map.put(small, :value, 1.0),
          Map.put(small, :__struct__, Api.Nothing),
          Map.from_struct(small),
          nil
        ] do
      error = assert_raise(ValidationError, fn -> Api.alias_(forged) end)
      assert String.starts_with?(error.path, "$.x")
      assert_raise(ValidationError, fn -> Api.Small.to_json(forged) end)
      assert {:error, _} = Api.Small.validate(forged)
    end

    invalid("$.b", fn -> Api.append(Map.put(data(), :other, 1)) end)
    invalid("$.b", fn -> Api.append(<<0, 255>>) end)

    leaf = Map.put(%Api.Tree.Leaf{data: data()}, :data, "text")
    invalid("$.t.fields.data", fn -> Api.tree(leaf) end)
  end

  test "functions convert their arguments and results" do
    packet = packet([%Api.Tree.Leaf{data: data()}])
    assert Api.packet(packet) == [packet]
    trees = [%Api.Tree.Leaf{data: data()}, %Api.Tree.Branch{children: []}]
    assert Api.trees(trees, 1) == Enum.reverse(trees) and Api.trees(trees, 0) == trees
    invalid("$.x", fn -> Api.refined(data()) end)
    invalid("$.x", fn -> Api.zero_bound(0) end)
    invalid("$.x", fn -> Api.unused(4, 1) end)
    invalid("$.s", fn -> Api.text(<<255>>) end)
    invalid("$.xs[1]", fn -> Api.trees([hd(trees), nil], 0) end)
    invalid("$.x", fn -> Api.echo(nil) end)
    assert Api.unused(3, 1) == 1
    assert Api.text("é猫🌱") == {3, 9}
    assert Api.echo(mixed()) == mixed()
    assert Api.project(mixed()) == {@max64, {@min64, {"🍎", true}}}
    assert Api.huge(2 ** 63) == 2 ** 63
    assert Api.errors({:error, 3}) == {:error, 3} and Api.errors({:ok, 3}) == {:ok, 3}
    invalid("$.x.value", fn -> Api.errors({:ok, -1}) end)
    single = %Api.Single.Wrap{value: 77}

    assert Api.unwrap(single) == 77 and
             Api.Single.from_json!(Api.Single.to_json(single)) == single

    assert Api.append(data()) == Bytes.new(<<0, 255, 255>>)
  end

  test "names that Elixir reserves" do
    for {atom, name} <- [
          nil_: "Nil",
          true_: "True",
          end_: "End",
          foo_bar: "FooBar",
          foo_bar2: "FooBar2"
        ] do
      assert Api.collision(atom) == atom
      assert Api.Collision.to_json(atom) == ~s({"ctor":"#{name}","fields":{}})
      assert Api.Collision.from_json!(Api.Collision.to_json(atom)) == atom
    end

    invalid("$.x", fn -> Api.collision(nil) end)
    row = Api.Collision.Row.new(value: 1, end_: 2, struct__: 3, camel_case: 4, camel_case2: 5)
    text = Api.Collision.to_json(row)
    assert text =~ ~s("fields":{"value":1,"end":2,"__struct__":3,"camelCase":4,"camel_case":5})
    assert Api.collision(row) == row and Api.Collision.from_json!(text) == row
    assert Api.collision(%Api.Collision.Row2{value: 1}) == %Api.Collision.Row2{value: 1}

    assert Api.def_(1, 2, 3, 4) == 4 and Api.max(5, 3) == 2 and Api.elem(5, 3) == 8 and
             Api.answer() == 42
  end

  test "a constructor without values can have a proof" do
    invalid("$.x.fields.h", fn -> Api.guarded(:never) end)
    invalid_json("$.fields.h", Api.Guarded, ~s({"ctor":"Never","fields":{}}))
    invalid("$.fields.h", fn -> Api.Guarded.Value.new(n: 1) end)
    assert Api.guarded(%Api.Guarded.Value{n: 2}) == %Api.Guarded.Value{n: 2}
  end

  test "numbers without a finite value" do
    assert Api.negate(:infinity, :nan) == {:neg_infinity, :nan}
    {zero, zero32} = Api.negate(0.0, 0.0)
    assert <<zero::float-64, zero32::float-32>> == <<1::1, 0::63, 1::1, 0::31>>
    invalid("$.x", fn -> Api.negate(1, 1.0) end)
    invalid("$.x", fn -> Api.negate(:none, 1.0) end)
    # The numbers from 2^128 - 2^103 round to an infinity.
    <<limit::float-64>> = <<0x47EFFFFFF0000000::64>>
    <<below::float-64>> = <<0x47EFFFFFEFFFFFFF::64>>
    <<max::float-32>> = <<0x7F7FFFFF::32>>
    invalid("$.y", fn -> Api.negate(1.0, limit) end)
    invalid("$.x[1]", fn -> Api.singles([0.0, -limit]) end)
    assert Api.singles([below, 0.1]) == [max, 0.10000000149011612]
    assert mixed(f32: 0.1) == mixed(f32: 0.10000000149011612)
    assert Api.of_bits(0x7FF0000000000001, 0xFFC00000) == {:nan, :nan}
    assert Api.bits(:nan, :nan) == {0x7FF8000000000000, 0x7FC00000}
    assert Api.bits(-0.0, :neg_infinity) == {0x8000000000000000, 0xFF800000}
  end

  test "scaleB and single rounding" do
    zero = fn x -> <<x::float-64>> end

    for scale <- [&Api.scale_b/2, &Api.scale_b32/2] do
      for x <- [1.0, -1.0, -0.0, :infinity, :nan], n <- [-0x80000001, -(2 ** 70)] do
        assert zero.(scale.(x, n)) == zero.(0.0)
      end

      assert zero.(scale.(-0.0, 0x80000000)) == zero.(0.0)
      assert zero.(scale.(-0.0, 0x7FFFFFFF)) == zero.(-0.0)
      assert zero.(scale.(-1.0, -0x80000000)) == zero.(-0.0)
      assert scale.(-1.0, 2 ** 70) == :neg_infinity and scale.(:nan, 1) == :nan
      assert scale.(0.75, 2) == 3.0
    end

    # Through a Float, the first number would round to 2^63 and the second to -2^62.
    assert Api.single(0x8000008000000001, -0x4000004000000001) ==
             {9_223_373_136_366_403_584.0, -4_611_686_568_183_201_792.0}
  end

  test "JSON has the names of Lean" do
    packet = packet([%Api.Tree.Leaf{data: data()}])
    text = Api.Packet.to_json(packet)
    assert Api.Packet.from_json(text) == {:ok, packet}

    assert text =~
             ~s("tree":{"ctor":"Branch","fields":{"children":[{"ctor":"Leaf","fields":{"data":"AP8="}}]}},) <>
               ~s("color":"Red","nested":[{},{"value":{}},{"value":{"value":"AP8="}}],"unit":{"value":null},) <>
               ~s("pair":{"fst":"AP8=","snd":{"value":"AP8="}})

    for {path, from, to} <- [
          {"$.data", ~s("data":"AP8=","tree), ~s("data":"AP9=","tree)},
          {"$.color", "Red", "Blue"},
          {"$.tree.ctor", "Branch", "Twig"},
          {"$.tree.other", ~s("ctor":"Branch"), ~s("ctor":"Branch","other":1)},
          {"$.nested[1].value", ~s({"value":{}}), ~s({"value":null})},
          {"$.nested[1].value", ~s({"value":{}}), ~s({"value":{},"value":{}})},
          {"$.pair.snd.value", ~s("snd":{), ~s("snd":{"error":"",)},
          {"$.small.value", ~s("small":{"value":1}), ~s("small":{"value":3})},
          {"$.unit.value", ~s("unit":{"value":null}), ~s("unit":{"value":{}})}
        ] do
      assert text =~ from
      invalid_json(path, Api.Packet, String.replace(text, from, to))
    end

    assert Api.Reserved.to_json(%Api.Reserved{hash: 1, class: 2, to_h: 3, deconstruct_keys: 4}) ==
             ~s({"hash":1,"class":2,"to_h":3,"deconstruct_keys":4})

    assert Api.Names.from_json!(~s("ToJson")) == :to_json
    assert Api.Forest.from_json!(Api.Forest.to_json(forest())) == forest()
  end

  test "JSON keeps the ranges of integers" do
    text = Api.Widths.to_json(widths())
    assert Api.Widths.from_json!(text) == widths()

    for {name, from, to} <- [
          {"u8", "255", "256"},
          {"u16", "65535", "65536"},
          {"u32", "4294967295", "4294967296"},
          {"u64", "18446744073709551615", "18446744073709551616"},
          {"i8", "-128", "-129"},
          {"i16", "-32768", "-32769"},
          {"i32", "-2147483648", "-2147483649"},
          {"i64", "-9223372036854775808", "-9223372036854775809"},
          {"signed", "-1", "-1.0"},
          {"signed", "-1", "-1e0"},
          {"signed", "-1", ~s("-1")},
          {"signed", "-1", String.duplicate("9", 4097)},
          {"bound", "4", "5"},
          {"bound", "4", "-1"},
          {"u8", "255", "null"}
        ] do
      from = ~s("#{name}":#{from})
      assert text =~ from
      invalid_json("$.#{name}", Api.Widths, String.replace(text, from, ~s("#{name}":#{to})))
    end
  end

  test "JSON numbers and characters" do
    <<least::float-64>> = <<1::64>>
    <<least32::float-32>> = <<1::32>>

    for {f, f32} <- [
          {1.5, -2.0},
          {-0.0, 0.1},
          {1.7976931348623157e308, 3.4028234663852886e38},
          {least, least32}
        ] do
      value = mixed(f: f, f32: f32)
      read = Api.Mixed.from_json!(Api.Mixed.to_json(value))
      assert read == value and <<read.f::float>> == <<f::float>>
    end

    text = Api.Mixed.to_json(mixed())

    for {path, from, to} <- [
          {"$.f", "1.5", "1e999"},
          {"$.f", "1.5", ~s("NaN")},
          {"$.f32", ~s("f32":-2.0), ~s("f32":1e39)},
          {"$.cp", "🍎", "🍎🍎"},
          {"$.cp", "🍎", ""},
          {"$.cp", "🍎", ~S(\ud83c)}
        ] do
      assert text =~ from
      invalid_json(path, Api.Mixed, String.replace(text, from, to))
    end

    invalid("$.f", fn -> Api.Mixed.to_json(mixed(f: :nan)) end)
    invalid("$.f32", fn -> Api.Mixed.to_json(mixed(f32: :neg_infinity)) end)

    for text <- [
          "",
          "{",
          ~s({"value":1,}),
          ~s({"value":1} 1),
          "[1]",
          "1",
          "null",
          ~S({"\udc00":1}),
          nil
        ] do
      invalid_json("$", Api.Small, text)
    end

    for text <- [
          "01",
          "+1",
          ".5",
          "1.",
          "NaN",
          "-",
          "0x1",
          "1e0",
          "1.0",
          "true",
          "[1]",
          "{}",
          ~s("1")
        ] do
      assert {:error, %ValidationError{}} = Api.Small.from_json(~s({"value":#{text}}))
    end

    assert Api.Small.from_json!(~S( { "va\u006cue" : 1 } )) == Api.Small.new(1)
  end

  test "JSON creates no atoms" do
    name = "atom_#{System.unique_integer([:positive])}_of_json"
    invalid_json("$.#{name}", Api.Small, ~s({"value":1,"#{name}":1}))
    invalid_json("$.ctor", Api.Tree, ~s({"ctor":"#{name}","fields":{}}))
    assert_raise ArgumentError, fn -> String.to_existing_atom(name) end
  end

  test "deep values" do
    deep = fn n -> Enum.reduce(1..n, %Api.Tree.Leaf{data: data()}, &branch/2) end
    tree = deep.(100_000)
    assert Api.tree(tree) == tree
    assert byte_size(Api.Tree.to_json(tree)) > 3_000_000
    shallow = deep.(40)
    assert Api.Tree.from_json!(Api.Tree.to_json(shallow)) == shallow
    assert {:error, _} = Api.Tree.from_json(Api.Tree.to_json(deep.(500)))
  end

  defp branch(_, tree), do: %Api.Tree.Branch{children: [tree]}

  test "a small result does not keep a large argument alive" do
    text = Api.first_chars(String.duplicate("a", 1_000_000), 100)
    bytes = Api.first_bytes(Bytes.new(:binary.copy(<<1>>, 1_000_000)), 100)
    assert byte_size(text) == 100 and Bytes.size(bytes) == 100
    assert :binary.referenced_byte_size(text) < 1000
    assert :binary.referenced_byte_size(bytes.data) < 1000
  end

  test "files, the environment and the clock" do
    path = Path.join([@output, "files", "file"])
    assert Api.base(8) == 8 and Api.infallible(9) == 9 and Api.effect(3) == 3
    assert Api.clock() <= Api.clock()
    assert Api.env("LEANFRAN_MISSING") == :none and Api.env("a\0b") == :none
    assert Api.env("PATH") == {:some, System.get_env("PATH")}
    assert_raise IOError, "expected", fn -> Api.fail_with("expected") end

    for bytes <- [data(), Bytes.new(""), Bytes.new(:rand.bytes(200_000))] do
      Api.write_bytes(path, bytes)
      assert Api.read_bytes(path) == bytes
    end

    assert Api.write_text(path, "猫\n") == :unit
    assert Api.read_text(path) == "猫\n"
    assert Api.append_lines(path, ["a", "b"]) == "猫\na\nb\n"
    File.rm(path <> ".new")
    assert Api.create_new(path) == false and Api.create_new(path <> ".new") == true
    error = assert_raise IOError, fn -> Api.read_text(path <> ".missing") end
    assert error.message == "no such file or directory (error code: 2)\n  file: #{path}.missing"
    assert_raise IOError, fn -> Api.read_text(@output) end
    assert_raise IOError, fn -> Api.read_text("a\0b") end
    Api.write_bytes(path, Bytes.new(<<255>>))
    assert_raise IOError, fn -> Api.read_text(path) end
    assert ExUnit.CaptureIO.capture_io(fn -> Api.say("猫") end) == "猫\n"
  end

  test "a call releases its files and cells" do
    path = Path.join([@output, "files", "panic"])
    Api.write_text(path, "line\n")
    keys = Process.get_keys()
    ports = Port.list()
    for _ <- 1..50, do: assert_raise(PanicError, fn -> Api.panic_with_file(path) end)
    for _ <- 1..50, do: Api.read_text(path)
    assert descriptors(path) == 0
    assert Api.bump(7) == 8 and Api.cells(4) == {true, {false, 13}}
    assert Process.get_keys() -- keys == [] and Port.list() -- ports == []

    # The outermost call releases the file of an inner call.
    Leanfran.RT.scope(fn ->
      assert_raise PanicError, fn -> Api.panic_with_file(path) end
      if File.dir?("/proc/self/fd"), do: assert(descriptors(path) == 1)
    end)

    assert descriptors(path) == 0
  end

  # The descriptors of the VM that refer to the file, on systems that list them.
  defp descriptors(path) do
    directory = "/proc/self/fd"
    files = if File.dir?(directory), do: File.ls!(directory), else: []
    Enum.count(files, &(File.read_link(Path.join(directory, &1)) == {:ok, path}))
  end

  test "a constant can use a cell but cannot hold it" do
    assert Api.constant_cell() == 21
    keys = Process.get_keys()

    for _ <- 1..2 do
      assert_raise PanicError, ~r/constant/, fn -> Api.read_held() end
      assert Api.bump(1) == 2
    end

    assert Process.get_keys() -- keys == []
  end

  test "schemas" do
    assert_raise ArgumentError, fn -> Api.Packet.json_schema("draft-04") end
    assert Api.Packet.json_schema() == Api.Packet.json_schema("draft-2020-12")
    zeros = Map.new(Map.from_struct(widths()), fn {key, _} -> {key, 0} end)

    lines =
      for target <- ["draft-2020-12", "draft-07", "openapi-3.0"],
          {type, value} <- [
            {Api.Packet, packet([%Api.Tree.Leaf{data: data()}])},
            {Api.Limits, limits()},
            {Api.Mixed, mixed()},
            {Api.Widths, Api.Widths.new(zeros)},
            {Api.Forest, forest()}
          ] do
        name = type |> Module.split() |> List.last()

        [
          Enum.intersperse([name, target, type.json_schema(target), type.to_json(value)], ?\t),
          ?\n
        ]
      end

    File.write!(Path.join(@output, "values"), lines)
  end
end
