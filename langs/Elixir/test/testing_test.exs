defmodule Leanfran.TestingTest do
  # The tests set variables of the environment and read the standard error.
  use ExUnit.Case, async: false
  import ExUnit.CaptureIO
  alias Leanfran.{PanicError, Testing}

  # The parts of a generated module that the tests read. The functions take the values of generated code,
  # where a Bool is 0 or 1.
  defmodule Facts do
    def __leanfran_specs__ do
      %{
        "next" => {&next/1, [:int], :int},
        "even" => {&if(rem(&1, 2) == 0, do: 1, else: 0), [:int], :bool},
        "fails" => {&fails/1, [:int], :int},
        "zLast" => {fn _, _ -> 0 end, [:int, :int], :bool},
        "aFirst" => {fn _, _ -> 0 end, [:int, :int], :bool},
        "sameBool" => {& &1, [:bool], :bool},
        "never" => {fn _ -> 0 end, [:int], :bool},
        "sort" => {&sort/1, [{:array, {:sint, 8}}], {:array, {:sint, 8}}},
        "small" => {& &1, [{:uint, 8}], {:uint, 8}}
      }
    end

    defp next(x), do: if(x > 100, do: 103, else: x + 1)

    defp fails(x) when x > 100,
      do: raise(PanicError, message: "PANIC at fails Facts:3:41: bad specification")

    defp fails(x), do: x + 1

    # Signed numbers are bit patterns.
    defp sort(xs) do
      signed = &if(&1 > 127, do: &1 - 256, else: &1)
      xs |> :array.to_list() |> Enum.sort_by(signed) |> :array.from_list()
    end
  end

  defmodule Blocks do
    defmacro __using__(modules) do
      quote do
        def __leanfran_blocks__,
          do: for(m <- unquote(modules), do: %{id: "lib.facts", module: m, hash: ""})
      end
    end
  end

  defmodule Calc do
    use Leanfran.Verify
    use Blocks, [Facts]

    model(:wrong, params: [x: :int], returns: :int, refines: "next", requires: "even")
    def wrong(x), do: if(x > 100, do: 102, else: x + 1)

    model(:host_panic, params: [x: :int], returns: :int, refines: "next", requires: "even")
    def host_panic(x), do: if(x > 100, do: raise("bad\n  function"), else: x + 1)

    model(:spec_panic, params: [x: :int], returns: :int, refines: "fails", requires: "even")
    def spec_panic(x), do: if(x > 100, do: 103, else: x + 1)

    model(:ordered,
      params: [x: :int],
      returns: :int,
      ensures: [z_last: "zLast", a_first: "aFirst"]
    )

    def ordered(x), do: x

    # The translation rejects this function, and the tests still run it.
    model(:counted, params: [x: :bool], returns: :bool, refines: "sameBool")

    def counted(x) do
      send(self(), {:counted, x})
      x
    end
  end

  defmodule Good do
    use Leanfran.Verify
    use Blocks, [Facts]

    model(:sorted, params: [xs: {:array, :int8}], returns: {:array, :int8}, refines: "sort")
    def sorted(xs), do: Enum.sort(xs)
  end

  # The specs of a test, as functions of public values.
  defmodule Local do
    use Leanfran.Verify

    model(:seen, params: [x: :int], returns: :int, refines: "id")

    def seen(x) do
      send(self(), {:seen, x})
      x
    end

    model(:rejected, params: [x: :int], returns: :int, refines: "id", requires: "never")
    def rejected(x), do: x

    model(:thrown, params: [x: :nat], returns: :nat, refines: "id")
    def thrown(x), do: throw({:no, x})

    model(:negative, params: [x: :int], returns: :nat, refines: "id")
    def negative(x), do: x

    model(:list, params: [xs: {:list, :int}], returns: {:list, :int}, refines: "id")
    def list(xs), do: if(length(xs) > 2, do: [], else: xs)

    model(:text, params: [s: :string], returns: :string, refines: "id")
    def text(s), do: if(s =~ "é", do: "", else: s)

    model(:below, params: [x: :int], returns: :int, refines: "id")
    def below(x), do: if(x < -77, do: 0, else: x)

    model(:typed,
      params: [a: {:option, :uint8}, b: {:except, :char, :usize}, c: {:prod, :unit, :isize}],
      returns:
        {:prod, {:option, :uint8}, {:prod, {:except, :char, :usize}, {:prod, :unit, :isize}}},
      refines: "tuple"
    )

    def typed(a, b, c) do
      send(self(), {:typed, a, b, c})
      {a, {b, c}}
    end

    model(:color, params: [x: {:named, "Color"}], returns: :int, refines: "zero")
    def color(_), do: 0

    model(:post, params: [x: :int], returns: :int, refines: "id", ensures: [ok: "text"])
    def post(x), do: x
  end

  defp specs do
    %{
      "id" => & &1,
      "never" => fn _ -> false end,
      "tuple" => fn a, b, c -> {a, {b, c}} end,
      "zero" => fn _ -> 0 end,
      "text" => fn _, _ -> "true" end
    }
  end

  defp run(module, name, opts \\ []) do
    opts = Keyword.merge([seed: 1, runs: 200, specs: specs()], opts)
    with_io(:stderr, fn -> Testing.check_model(module, name, opts) end)
  end

  defp received(tag, found \\ []) do
    receive do
      {^tag, x} -> received(tag, [x | found])
      message when elem(message, 0) == tag -> received(tag, [message | found])
    after
      0 -> Enum.reverse(found)
    end
  end

  defp environment(variables) do
    for {name, value} <- variables do
      before = System.get_env(name)
      System.put_env(name, value)

      on_exit(fn ->
        if before, do: System.put_env(name, before), else: System.delete_env(name)
      end)
    end
  end

  # The checks of maint/test-property-parity.sh.
  test "each failing model prints its smallest counterexample, with the same text each time" do
    environment(%{"LEANFRAN_RUNS" => "", "LEANFRAN_SEED" => ""})
    {false, output} = with_io(:stderr, fn -> Calc.check_models() end)
    assert length(received(:counted)) == 200
    assert {false, ^output} = with_io(:stderr, fn -> Testing.check_models(Calc) end)

    assert [
             [_, "wrong [refines]: mismatch", "x=102", "expected: 103, got: 102"],
             [_, "host_panic [refines]: mismatch", "x=102", panic],
             [_, "spec_panic [refines]: the spec failed", "x=102", spec_panic],
             [_, "ordered [z_last]: zLast does not hold", "x=0", "got: 0"]
           ] =
             Regex.scan(
               ~r/^Leanfran.TestingTest.Calc.(.*) \(seed 1, run \d+\)\n  input: (.*)\n  (.*)$/m,
               output
             )

    assert panic == "expected: 103, got: failed: bad function"
    assert spec_panic == "error: panic: bad specification"
    assert output =~ "ordered [z_last]: zLast does not hold (seed 1, run 0)\n"
    assert length(String.split(output, "\n", trim: true)) == 12
  end

  test "a passing model prints nothing" do
    assert {true, ""} = with_io(:stderr, fn -> Good.check_models() end)
    assert {true, ""} = with_io(:stderr, fn -> Good.check_model(:sorted, runs: 5) end)
    assert_raise ArgumentError, ~r/has no model of other/, fn -> Good.check_model(:other) end
    assert_raise ArgumentError, ~r/String has no models/, fn -> Testing.check_models(String) end
  end

  test "the inputs start with the bounds and depend only on the seed" do
    assert {true, ""} = run(Local, :seen)
    seen = received(:seen)
    assert length(seen) == 200
    assert Enum.take(seen, 7) == [0, 1, -1, -(2 ** 64), 2 ** 64, 2, -2]
    # Every version of Elixir and OTP has these numbers.
    assert Enum.slice(seen, 7, 4) == [17_687_805_182_389_886_557, 135, 161, 46]

    run(Local, :seen)
    assert received(:seen) == seen
    run(Local, :seen, seed: 2)
    other = received(:seen)
    assert Enum.take(other, 7) == Enum.take(seen, 7) and other != seen
  end

  test "each type has inputs of its own" do
    assert {true, ""} = run(Local, :typed)
    inputs = received(:typed)
    assert length(inputs) == 200
    a = for {_, a, _, _} <- inputs, uniq: true, do: a
    b = for {_, _, b, _} <- inputs, uniq: true, do: b
    c = for {_, _, _, {:unit, c}} <- inputs, do: c
    assert Enum.all?([:none, {:some, 0}, {:some, 255}], &(&1 in a))
    assert Enum.all?([{:ok, 0}, {:ok, 2 ** 64 - 1}, {:error, "a"}], &(&1 in b))
    assert Enum.min(c) == -(2 ** 63) and Enum.max(c) == 2 ** 63 - 1
  end

  test "the environment and the options set the runs and the seed" do
    environment(%{"LEANFRAN_RUNS" => "3", "LEANFRAN_SEED" => "7"})
    assert Testing.check_model(Local, :seen, specs: specs())
    assert received(:seen) == [0, 1, -1]
    assert Testing.check_model(Local, :seen, specs: specs(), runs: 1)
    assert received(:seen) == [0]

    {false, output} = with_io(:stderr, fn -> Calc.check_model(:ordered) end)
    assert output =~ "(seed 7, run 0)"

    for {name, value} <- [
          {"LEANFRAN_RUNS", "0"},
          {"LEANFRAN_RUNS", "10x"},
          {"LEANFRAN_SEED", "-1"},
          {"LEANFRAN_SEED", "one"},
          {"LEANFRAN_SEED", "18446744073709551616"}
        ] do
      environment(%{name => value})
      message = "leanfran: #{name} is not a valid number: #{value}"
      assert_raise ArgumentError, message, fn -> Calc.check_models() end
      environment(%{"LEANFRAN_RUNS" => "3", "LEANFRAN_SEED" => "7"})
    end

    assert_raise ArgumentError, "leanfran: :runs is not a valid number: 0", fn ->
      Calc.check_models(runs: 0)
    end
  end

  test "too many discarded inputs are a failure" do
    assert {false, output} = run(Local, :rejected, runs: 3)
    assert output =~ "rejected [requires]: too many discarded inputs (seed 1, run 0)\n"
    {:ok, calls} = Agent.start_link(fn -> 0 end)

    never = fn _ ->
      Agent.update(calls, &(&1 + 1))
      false
    end

    run(Local, :rejected, runs: 3, specs: %{"id" => & &1, "never" => never})
    assert Agent.get(calls, & &1) == 301

    Agent.update(calls, fn _ -> 0 end)

    boundary = fn _ ->
      Agent.get_and_update(calls, fn n -> {n == 0 or n > 200, n + 1} end)
    end

    assert {true, ""} =
             run(Local, :rejected, runs: 2, specs: %{"id" => & &1, "never" => boundary})

    assert Agent.get(calls, & &1) == 202
  end

  test "a failure keeps its label and its reason while the input becomes smaller" do
    for {name, input, detail} <- [
          {:thrown, "x=0", "expected: 0, got: failed: throw: {:no, 0}"},
          {:negative, "x=-1",
           "expected: -1, got: failed: the result -1 has another type: $: number out of range"},
          {:below, "x=-78", "expected: -78, got: 0"},
          {:text, ~S|s="é"|, ~S|expected: "é", got: ""|}
        ] do
      assert {false, output} = run(Local, name)

      assert [title, "  input: " <> ^input, "  " <> ^detail] =
               String.split(output, "\n", trim: true)

      assert title =~ "#{name} [refines]: mismatch (seed 1, run "
    end

    assert {false, output} = run(Local, :list)
    assert [_, list] = Regex.run(~r/input: xs=\[(.*)\]\n/, output)
    assert length(String.split(list, ", ")) == 3

    assert {false, output} = run(Local, :post)
    assert output =~ "post [ok]: the spec failed (seed 1, run 0)\n  input: x=0\n"
    assert output =~ ~S|error: expected a boolean, got "true"|
  end

  test "a model without a definition fails, and the others run" do
    assert {false, output} = run(Local, :color)
    assert output =~ "color failed: the definitions of the model do not take the type Color"

    assert {false, output} = run(Local, :seen, specs: %{})
    assert output =~ "seen failed: no Lean block of the application has id; run 'leanfran"

    {false, output} =
      with_io(:stderr, fn -> Testing.check_models(Local, specs: Map.delete(specs(), "never")) end)

    assert output =~ "rejected failed: no Lean block" and output =~ "thrown [refines]: mismatch"
  end

  test "the types of a definition limit its arguments" do
    small = Facts.__leanfran_specs__()["small"]
    assert {false, output} = run(Local, :seen, specs: %{"id" => small})
    assert output =~ "seen [refines]: the spec failed (seed 1, run 2)\n  input: x=-1\n"
    assert output =~ "  error: $: number out of range\n"

    assert {false, output} = run(Local, :typed, specs: %{"tuple" => small})
    assert output =~ "error: expected 1 arguments, got 3"
  end

  defmodule Empty do
    use Leanfran.Verify
  end

  defmodule Elsewhere do
    use Leanfran.Verify
    model(:own, params: [x: :uint8], returns: :uint8, refines: "small")
    def own(x), do: x
  end

  defmodule Doubled do
    use Leanfran.Verify
    use Blocks, [Facts, Leanfran.TestingTest.Again]
    model(:own, params: [x: :uint8], returns: :uint8, refines: "small")
    def own(x), do: x
  end

  defmodule Again do
    def __leanfran_specs__, do: %{"small" => {& &1, [{:uint, 8}], {:uint, 8}}}
  end

  test "the blocks of the module come first, then those of the application" do
    load = fn app, modules ->
      :ok = :application.load({:application, app, [vsn: ~c"1", modules: modules]})
      on_exit(fn -> :application.unload(app) end)
    end

    load.(:leanfran_test_empty, [Empty])
    refute Empty.check_models()
    refute Testing.check_all(:leanfran_test_empty)

    load.(:leanfran_test_one, [Elsewhere, Facts, String])
    assert Elsewhere.check_models()
    assert Testing.check_all(:leanfran_test_one)
    :application.unload(:leanfran_test_one)

    load.(:leanfran_test_two, [Elsewhere, Good, Facts, Again])
    {false, output} = with_io(:stderr, fn -> Testing.check_all(:leanfran_test_two) end)

    assert output ==
             "Leanfran.TestingTest.Elsewhere.own failed: the Lean name small is ambiguous: " <>
               "Leanfran.TestingTest.Again, Leanfran.TestingTest.Facts\n"

    assert {false, output} = with_io(:stderr, fn -> Doubled.check_models() end)
    assert output =~ "the Lean name small is ambiguous"
    # A definition of the test comes before those of the blocks.
    assert Doubled.check_models(specs: %{"small" => & &1})

    assert_raise ArgumentError, ~r/cannot load the application/, fn ->
      Testing.check_all(:leanfran_test_none)
    end
  end

  # A named type, as in a generated module.
  defmodule Shape do
    def __leanfran__ do
      positive = {:r, "expected 0 < r", fn r -> if(r > 0, do: 1, else: 0) end, [0]}
      radius = [{:r, "r", :nat, 1, []}]

      {:sum,
       [
         {"Empty", 0, {:atom, :empty}, 0, nil, [], []},
         {"Circle", 1, {:struct, Module.concat(__MODULE__, Circle)}, 1, nil, radius, [positive]}
       ]}
    end
  end

  defmodule Shape.Circle do
    defstruct [:r]
  end

  defmodule Shapes do
    use Leanfran.Verify
    model(:area, params: [x: {:named, "Shape"}], returns: :nat, refines: "area")
    def area(:empty), do: 0
    def area(%Shape.Circle{r: r}) when r > 0, do: r * r * 3
  end

  test "a definition describes a named type" do
    area = fn
      0 -> 0
      {1, r} -> if r == 9, do: 0, else: 3 * r ** 2
    end

    spec = {area, [{:named, Shape}], :nat}
    assert {false, output} = run(Shapes, :area, runs: 5000, specs: %{"area" => spec})
    assert output =~ "input: x=%Leanfran.TestingTest.Shape.Circle{r: 9}\n  expected: 0, got: 243"
  end

  defmodule Real do
    defstruct [:f]

    def __leanfran__,
      do: {:record, [{"mk", 0, {:struct, __MODULE__}, 1, 0, [{:f, "f", :float, nil, []}], []}]}
  end

  defmodule Reals do
    use Leanfran.Verify
    model(:zero, params: [x: :int], returns: {:named, "Real"}, refines: "zero")
    def zero(_), do: %Real{f: -0.0}
  end

  test "floats are compared by their bits" do
    zero = fn x -> %{"zero" => {fn _ -> x end, [:int], {:named, Real}}} end
    assert {true, ""} = run(Reals, :zero, specs: zero.(-0.0))
    assert {false, output} = run(Reals, :zero, specs: zero.(0.0))
    assert output =~ "f: 0.0}, got: %Leanfran.TestingTest.Real{f: -0.0}"
  end
end
