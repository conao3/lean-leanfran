defmodule Leanfran.ModelTranslateTest do
  use ExUnit.Case, async: true
  alias Leanfran.CLI.{Models, Translate}
  alias Leanfran.Json

  @file_name "lib/calc.ex"

  setup do
    dir =
      Path.join(
        System.tmp_dir!(),
        "leanfran-#{System.unique_integer([:positive])}-#{:os.getpid()}"
      )

    on_exit(fn -> File.rm_rf!(dir) end)
    %{tmp_dir: dir}
  end

  defp scan(source, name \\ "Calc") do
    ast = Code.string_to_quoted!(source, columns: true, token_metadata: true)
    [%{line: line}] = for m <- Models.modules(source, @file_name), m.name == name, do: m
    Models.scan_module(%{module: name, line: line, column: 1}, ast, source, @file_name)
  end

  defp translate(source, dir, name \\ "Calc") do
    path = Path.join(dir, @file_name)
    File.mkdir_p!(Path.dirname(path))
    File.write!(path, source)

    blocks = %{
      "b" => %{"module" => "LeanElixirEmbed.b"},
      "a" => %{"module" => "LeanElixirEmbed.a"}
    }

    payload = %{"root" => dir, "scan" => %{"functions" => scan(source, name)}, "blocks" => blocks}
    payload |> Json.encode() |> Json.parse() |> Translate.run() |> Json.encode() |> Json.parse()
  end

  # A module with one model of `f`, for the error of its translation.
  defp module(body, params \\ "x: :int") do
    """
    defmodule Calc do
      use Leanfran.Verify
      import Bitwise
      @names [:a]
      model :f, params: [#{params}], returns: :int, refines: "spec"
    #{body}
    end
    """
  end

  defp error(source, dir) do
    case translate(source, dir) do
      %{"errors" => [error], "functions" => [%{"error" => row}], "modules" => [%{"parts" => []}]} ->
        assert Map.delete(error, "id") == row
        error["message"]

      %{"errors" => []} ->
        nil
    end
  end

  defp hash(source, id \\ "Calc.f") do
    [hash] = for %{"id" => ^id, "hash" => hash} <- scan(source), do: hash
    hash
  end

  test "a function without a translation leaves the others", %{tmp_dir: dir} do
    output =
      translate(
        ~S'''
        defmodule Calc do
          @moduledoc "Models."
          use Leanfran.Verify

          model :good, params: [x: :int], returns: :int, refines: "spec.good"
          def good(x), do: shared(x) + 1

          model :io, params: [x: :int], returns: :int, refines: "spec.io"

          def io(x) do
            IO.puts(x)
            shared(x)
          end

          model :caller, params: [x: :int], returns: :int, refines: "spec.caller"
          def caller(x), do: io(x)

          model :limited, params: [x: :nat], returns: :int, requires: "pre", refines: "spec.limited"
          def limited(x), do: x

          model :constant, params: [], returns: :int, refines: "spec.constant", ensures: [small: "small"]
          def constant, do: 1

          defp shared(x), do: x * 2
          defp unused(x), do: send(self(), x)
          def other(x), do: unused(x)
        end
        ''',
        dir
      )

    assert %{"format" => {:int, "1"}, "modules" => [project], "aggregates" => [aggregate]} =
             output

    assert %{"module" => "LeanElixirModel.Project", "path" => "LeanElixirModel/Project.lean"} =
             project

    assert aggregate["text"] == "import LeanElixirModel.Project\n"

    assert String.starts_with?(
             project["text"],
             "import LeanElixirLib.Elixir\nimport LeanElixirEmbed.a\nimport LeanElixirEmbed.b\n"
           )

    assert [
             {"def LeanElixirModel.Calc.shared ", ["Calc.good"]},
             {"def LeanElixirModel.Calc.good ", ["Calc.good"]},
             {"def LeanElixirModel.Calc.limited ", ["Calc.limited"]},
             {"def LeanElixirModel.Calc.constant ", ["Calc.constant"]}
           ] =
             for(
               p <- project["parts"],
               do: {Regex.run(~r/\Adef \S+ /, p["text"]) |> hd(), p["functions"]}
             )

    rows = Map.new(output["functions"], &{&1["id"], &1})

    assert %{"message" => "unsupported call IO.puts(x)", "file" => @file_name} =
             rows["Calc.io"]["error"]

    assert {rows["Calc.io"]["error"]["line"], rows["Calc.io"]["error"]["column"]} ==
             {{:int, "11"}, {:int, "5"}}

    assert rows["Calc.caller"]["error"]["message"] =~ "calls io/1: unsupported call IO.puts(x)"
    assert rows["Calc.caller"]["dependencies"] == ["Calc.io"]
    assert Enum.map(output["errors"], & &1["id"]) == ["Calc.io", "Calc.caller"]

    assert rows["Calc.good"]["csimp"] == [
             %{"label" => "refines", "spec" => "spec.good", "extern" => "elixir:Calc.good"}
           ]

    # A model with `requires`, or without arguments, does not replace its specification.
    for id <- ~w(Calc.io Calc.limited Calc.constant), do: refute(is_map_key(rows[id], "csimp"))
  end

  test "the whole translation of a function", %{tmp_dir: dir} do
    %{"modules" => [%{"parts" => [part]}]} =
      translate(
        module("  def f(x) when x > 0, do: div(x, 2)\n  def f(x), do: -x", "x: :nat"),
        dir
      )

    assert part["text"] == """
           def LeanElixirModel.Calc.f (v_x : Nat) : Elixir.M Int :=
             (if (v_x : Int) > (0 : Int) then (Elixir.div (v_x : Int) (2 : Int)) else (Except.ok (-(v_x : Int))))

           def LeanElixirModel.Calc.f.obligation.refines : Prop :=
             ∀ (v_x : Nat), (LeanElixirModel.Calc.f v_x) = Except.ok (_root_.spec v_x)

           """
  end

  test "a recursion has a measure that Lean checks", %{tmp_dir: dir} do
    decreasing =
      "decreasing_by all_goals (simp_wf; (try simp only [decide_eq_true_eq] at *) <;> omega)\n"

    for {body, params, measure} <- [
          {"def f(0), do: 0\n def f(x), do: f(x - 1)", "x: :nat", "termination_by v_x\n"},
          {"def f(x) when x > 0, do: f(x - 2)\n def f(x), do: x", "x: :int",
           "termination_by v_x.toNat\n"},
          {"def f(x, n) when n > 0, do: f(x + 1, n - 1)\n def f(x, _), do: x", "x: :int, n: :int",
           "termination_by v_n.toNat\n"},
          # Lean finds the recursion on a list, and rejects one without a measure.
          {"def f([]), do: 0\n def f([x, _ | t]), do: x + f(t)\n def f([x]), do: x",
           "x: {:list, :int}", nil},
          {"def f([], n), do: n\n def f([_ | t], n), do: f(t, n - 1)",
           "x: {:list, :int}, n: :int", nil},
          {"def f(x), do: f(x)", "x: :int", nil},
          {"def f(x), do: f(x + 1)", "x: :int", nil},
          {"def f(x), do: f(x - 0)", "x: :int", nil}
        ] do
      assert %{"modules" => [%{"parts" => [%{"text" => text}]}], "errors" => []} =
               translate(module("  " <> body, params), dir)

      if measure,
        do: assert(text =~ "\n" <> measure <> decreasing, body),
        else: refute(text =~ "termination_by", body)

      refute text =~ "(if v_", body
    end

    body = "  def f([]), do: 0\n  def f([x | t]), do: x + f(t)"
    assert error(module(body, "x: {:list, :nat}"), dir) =~ "call a private function that has"
  end

  test "a captured function counts as a call" do
    body = "  def f(x), do: Enum.sum(Enum.map([x], &g/1))\n  defp g(x), do: x + 1"
    source = module(body)
    assert hash(source) != hash(String.replace(source, "x + 1", "x + 2"))
  end

  test "unsupported syntax has a reason", %{tmp_dir: dir} do
    for {body, message} <- [
          {"def f(x), do: send(self(), x)", "unsupported expression send"},
          {"def f(x), do: apply(Calc, :g, [x])", "unsupported expression apply"},
          {"def f(x), do: receive(do: (_ -> x))", "unsupported expression receive"},
          {"def f(x), do: unknown(x)", "unsupported expression unknown(x)"},
          {"def f(x), do: Enum.count([x])", "unsupported call Enum.count"},
          {"def f(x), do: if(x == 1.5, do: 1, else: 2)", "floating-point"},
          {"def f(x), do: if(x == \"1\", do: 1, else: 2)", "types int and string"},
          {"def f(x), do: if(x == true, do: 1, else: 2)", "types int and bool"},
          {"def f(x), do: if([x] < [1], do: 1, else: 2)", "unsupported comparison"},
          {"def f(x), do: if(x > 0, do: 1)", "needs an else"},
          {"def f(x), do: if(x, do: 1, else: 2)", "expected a boolean"},
          {"def f(x), do: if(x > 0, do: 1, else: \"a\")", "types int and string"},
          {"def f(x) do\n cond do\n x > 0 -> 1\n end\n end", "a cond needs"},
          {"def f(x) when div(x, 2) == 1, do: 1", "unsupported guard div(x, 2)"},
          {"def f(x) when hd([x]) == 1, do: 1", "unsupported guard hd([x])"},
          {"def f(x) when x in [1], do: 1", "unsupported guard"},
          {"def f(x) when x.y, do: 1", "unsupported guard"},
          {"def f(x), do: g(x)\n defp g(x), do: f(x)", "mutual recursion is not supported"},
          {"def f(x), do: g(x, x)\n defp g(x, n), do: g([x], n - 1)",
           "arguments of other types is not supported"},
          {"def f(x), do: g(x)\n defp g(x), do: g(x)", "result of g/1 is not known"},
          {"def f(x), do: length(g(x))\n defp g(x), do: [g(x)]", "recursive value is not known"},
          {"def f(x), do: g(x)\n defp g(x) when x > 0, do: send(self(), g(x - 1))\n defp g(x), do: x",
           "unsupported expression send"},
          {"def f(x), do: g(x)\n defp g(0), do: 0\n defp g(x), do: [g(x - 1)]",
           "types int and list of"},
          {"def f(x), do: Enum.sum(1..x)",
           "implicit range step in a..b; use explicit step a..b//1"},
          {"def f(x), do: Enum.reduce(1..x, 0, &+/2)", "implicit range step in a..b"},
          {"def f(x), do: 1..x |> Enum.sum()", "implicit range step in a..b"},
          {"def f(x), do: Enum.sum(1..x//0)", "the step of a range cannot be 0"},
          {"def f(x), do: length(1..x//1)", "only as the first argument of a function of Enum"},
          {"def f(x), do: Enum.sum(x)", "expected a list or a range, got x of type int"},
          {"def f(x), do: Enum.sum([[x]])", "expected a list of integers"},
          {"def f(x), do: Enum.sum([])", "the type of the elements of [] is not known"},
          {"def f(x), do: Enum.reduce([x], 0, x)", "expected an anonymous function"},
          {"def f(x), do: Enum.reduce([x], 0, fn y -> y end)", "a function of 2 arguments"},
          {"def f(x), do: Enum.reduce([x], 0, &abs/1)", "a function of 2 arguments"},
          {"def f(x), do: Enum.reduce([x], 0, fn y, _ -> [y] end)", "types int and list of"},
          {"def f(x), do: Enum.reduce([x], 0, fn y, acc -> [y | acc] end)", "int"},
          {"def f(x), do: length(Enum.filter([x], fn y -> y end))", "expected a boolean"},
          {"def f(x), do: Enum.sum(Enum.map([x], &unknown/1))", "unsupported expression unknown"},
          {"def f(__MODULE__), do: 1", "unsupported pattern __MODULE__"},
          {"def f(x) do\n __DIR__ = x\n x\n end", "unsupported pattern __DIR__"},
          {"def f(x \\\\ 1), do: x", "default arguments"},
          {"def f(x) do\n x\n rescue\n _ -> 1\n end", "rescue"},
          {"def f(x), do: (y = x) + 1", "match inside an expression"},
          {"def f(x), do: (y = x; y) + 1", "match inside an expression"},
          {"def f(x), do: y", "unknown variable y"},
          {"def f(x), do: @missing", "@missing has no literal value"},
          {"def f(x), do: @later\n @later 1", "@later has no literal value"},
          {"def f(1.0), do: 1", "unsupported pattern"},
          {"def f(\"a\" <> _), do: 1", "unsupported pattern"},
          {"def f(%{}), do: 1", "unsupported pattern"},
          {"def f(x), do: \"\#{x}\"", "unsupported expression"},
          {"def f(x), do: {:ok, x}", "the result of f/1"},
          {"def f(_), do: length(g([]))\n defp g(x), do: x", "argument of g/1 is not known"},
          {"def f(x), do: band(x, 1)\n defp band(x, _), do: x", "defines band/2 again"},
          {"defp f(x), do: x", "expected a public function f/1"},
          {"def f(x, y), do: x + y", "expected a function f/1"},
          {"def f(x), do: x |> abs", "unsupported pipe"},
          {"def f(x), do: \"\\xFF\"", "UTF-8"}
        ] do
      assert {body, found} = {body, error(module("  " <> body), dir)}
      assert is_binary(found) and found =~ message, "#{body}: #{inspect(found)}"
    end
  end

  test "a value of a named type has no known representation", %{tmp_dir: dir} do
    params = "x: {:named, \"Color\"}"

    for guard <- ["is_integer(x)", "is_boolean(x)", "x == :red", "x == x"] do
      body = "  def f(x) when #{guard}, do: 1\n  def f(_), do: 2"
      assert is_binary(error(module(body, params), dir)), guard
    end

    assert error(module("  def f(:red), do: 1", params), dir) =~ "unsupported pattern :red"
    assert error(module("  def f(_), do: 1", params), dir) == nil
  end

  test "a module with two definitions has no translation", %{tmp_dir: dir} do
    source = module("  def f(x), do: x") <> "defmodule Calc do\nend\n"
    path = Path.join(dir, @file_name)
    File.mkdir_p!(Path.dirname(path))
    File.write!(path, source)
    [%{line: line} | _] = Models.modules(source, @file_name)
    functions = Models.scan_module(%{module: "Calc", line: line}, nil, source, @file_name)
    output = Translate.run(%{"root" => dir, "scan" => %{"functions" => functions}})
    assert [%{"message" => "Calc has two definitions"}] = output["errors"]
  end

  test "supported syntax", %{tmp_dir: dir} do
    for body <- [
          "def f(x), do: x\n def g(x), do: IO.inspect(x)",
          "@spec f(integer()) :: integer()\n @doc \"\"\"\n Text\n \"\"\"\n def f(x), do: (x)",
          "@doc false\n def f(x), do: x &&& 1" |> String.replace("x &&& 1", "Bitwise.band(x, 1)"),
          "alias Foo.{Bar, Baz}\n alias Foo.Bar, as: Other\n require Logger\n def f(x), do: x",
          "lean :facts, ~S\"def spec (x : Int) := x\"\n def f(x), do: x",
          "def f(constructor), do: constructor + 1",
          "def f(x) do\n {:literal, y} = {:literal, x}\n case {y, [y]} do\n {literal, [constructor | _]} -> literal + constructor\n end\n end",
          "def f(x)\n def f(x), do: x |> g(1)\n defp g(x, y), do: x - y\n defp g(x), do: x"
        ] do
      assert {body, error(module("  " <> body), dir)} == {body, nil}
    end
  end

  test "another macro in the module rejects all its models", %{tmp_dir: dir} do
    for statement <- [
          "use GenServer",
          "use Leanfran.Verify, x: 1",
          "import Kernel, except: [+: 2]",
          "import Foo",
          "import Bitwise, only: [band: 2]",
          "alias Foo.Integer",
          "alias Foo.Enum",
          "alias Foo, as: Bitwise",
          "alias Foo.{Bar, Integer}",
          "require Foo, as: Kernel",
          "lean :integer, ~S\"\"",
          "lean :facts, ~S\"\", as: Integer",
          "@before_compile Foo",
          "@on_definition {Foo, :f}",
          "@compile :inline",
          "@limit System.get_env(\"X\")",
          "@doc IO.puts(1)",
          "defoverridable f: 1",
          "defmacro a + b, do: {a, b}",
          "defstruct [:a]",
          "def unquote(:g)(x), do: x",
          "if true, do: 1",
          "Foo.run()"
        ] do
      body =
        "  def f(x), do: x\n  model :g, params: [], returns: :int, refines: \"s\"\n  #{statement}"

      functions = scan(module(body))
      assert ["Calc.f", "Calc.g"] = Enum.map(functions, & &1["id"])
      for f <- functions, do: assert("line 8: " <> _ = f["data"]["rejected"], statement)
      assert [_, _] = translate(module(body), dir)["errors"]
    end
  end

  test "the scope around the module counts, too", %{tmp_dir: dir} do
    inner =
      "defmodule Calc do\nuse Leanfran.Verify\nmodel :f, params: [x: :int], returns: :int, refines: \"s\"\ndef f(x), do: x\nend"

    for {before, rejected} <- [
          {"import Foo", true},
          {"alias Foo, as: Integer", true},
          {"alias Foo.Bar", false},
          {"defmodule Integer do\nend", true},
          {"@x 1\ndef g(x), do: x", false}
        ] do
      source = "defmodule Outer do\n#{before}\n#{inner}\nend"
      errors = translate(source, dir, "Outer.Calc")["errors"]
      assert {before, errors != []} == {before, rejected}
    end

    source = "if true do\n#{inner}\nend"

    assert [%{"message" => "line 1: the module is inside another expression"}] =
             translate(source, dir)["errors"]
  end

  test "a contract keeps the order of its lists" do
    params = for i <- 60..1//-1, do: {"p#{i}", ":int"}
    ensures = for i <- 60..1//-1, do: {"l#{i}", "\"post\""}
    list = fn pairs -> Enum.map_join(pairs, ", ", fn {k, v} -> "#{k}: #{v}" end) end

    source = """
    defmodule Leanfran.ModelTranslateTest.Order do
      use Leanfran.Verify
      model :f, params: [#{list.(params)}], returns: {:list, {:prod, :nat, {:named, "Color"}}}, ensures: [#{list.(ensures)}]
      def f(#{Enum.map_join(params, ", ", &elem(&1, 0))}), do: [{p1#{for {p, _} <- tl(Enum.reverse(params)), do: " + " <> p}, :red}]
      model :g, params: [], returns: :int, refines: "s"
      def g, do: 1
    end
    """

    [{module, _}] = Code.compile_string(source)
    assert [f, g] = module.__leanfran_models__()
    assert Enum.map(f.params, &to_string(elem(&1, 0))) == Enum.map(params, &elem(&1, 0))
    assert Enum.map(f.ensures, &to_string(elem(&1, 0))) == Enum.map(ensures, &elem(&1, 0))
    assert g == %{name: :g, params: [], returns: :int, refines: "s", requires: nil, ensures: []}

    [row, _] = scan(source, "Leanfran.ModelTranslateTest.Order")
    assert row["data"]["params"] == for({p, _} <- params, do: [p, "int"])
    assert row["data"]["returns"] == ["list", ["prod", "nat", ["named", "Color"]]]
    assert row["labels"] == Enum.map(ensures, &elem(&1, 0))
  end

  test "an invalid contract is an error of the compilation and of the translation", %{
    tmp_dir: dir
  } do
    for {options, message} <- [
          {~s|params: %{x: :int}, returns: :int, refines: "s"|, "a map loses the order"},
          {~s|params: [x: :int], returns: :int, ensures: %{a: "s"}|, "a map loses the order"},
          {~s|params: [x: :int, x: :int], returns: :int, refines: "s"|, "repeated key x"},
          {~s|params: [x: :int], returns: :int, ensures: [a: "s", a: "t"]|, "repeated key a"},
          {~s|params: [x: :int], returns: :int|, "expected refines or ensures"},
          {~s|params: [x: :int], refines: "s"|, "missing returns"},
          {~s|params: [x: :float], returns: :int, refines: "s"|, "unknown model type :float"},
          {~s|params: [x: {:list}], returns: :int, refines: "s"|, "unknown model type"},
          {~s|params: [x: type()], returns: :int, refines: "s"|, "unknown model type type()"},
          {~s|params: [x: :int], returns: :int, refines: name()|, "expected a literal Lean name"},
          {~s|params: [x: :int], returns: :int, refines: "a b"|, "expected a literal Lean name"},
          {~s|params: [x: :int], returns: :int, ensures: [refines: "s"]|, "cannot be refines"},
          {~s|params: [x: :int], returns: :int, refines: "s", extra: 1|,
           "unsupported model option extra"},
          {~s|params: [x: :int], returns: :int, refines: "s", refines: "t"|,
           "repeated key refines"}
        ] do
      source =
        "defmodule Calc do\nuse Leanfran.Verify\nmodel :f, #{options}\ndef f(x), do: x\nend"

      error = assert_raise CompileError, fn -> Code.compile_string(source) end
      assert {error.line, Exception.message(error) =~ message} == {3, true}, message
      assert error(source, dir) =~ message
    end

    model = "model :f, params: [x: :int], returns: :int, refines: \"s\""

    for {body, message} <- [
          {"#{model}\ndefp f(x), do: x", "expected a public function f/1"},
          {"#{model}\n#{model}\ndef f(x), do: x", "duplicate model of f"}
        ] do
      source = "defmodule Calc do\nuse Leanfran.Verify\n#{body}\ndef g(x), do: f(x)\nend"
      error = assert_raise CompileError, fn -> Code.compile_string(source) end
      assert Exception.message(error) =~ message
      assert error(source, dir) =~ message
    end
  end

  @source ~S'''
  defmodule Outer do
    alias Foo.Bar

    defmodule Calc do
      @moduledoc """
      Text
      """
      use Leanfran.Verify
      import Bitwise

      @limit 10
      @text """
      heredoc é
      """

      # A comment before the model.
      model :f,
        params: [x: :int, y: {:list, :string}],
        returns: :bool,
        ensures: [ok: "post"]

      def f(x, [y | _])
          when x > @limit and
                 is_integer(x) do
        y == @text and helper(x)
      end

      def f(_, _), do: false

      @limit 20
      defp helper(x), do: band(x, 1) == @limit # The end.

      model :g, params: [x: :int], returns: :string, refines: "s"
      def g(x),
        do:
          (case x do
             0 -> "a\
  b"
             _ -> @text
           end)

      # The last comment.
    end
  end
  '''

  # The test runs with each supported version of Elixir, whose syntax trees differ.
  test "every version of Elixir gives the same hashes" do
    assert for(f <- scan(@source, "Outer.Calc"), do: {f["id"], f["hash"], f["origin"]["line"]}) ==
             [
               {"Outer.Calc.f",
                "e5d3c132874748cecac69db4c1a0eb5061d7a21f827b0fb4109c3b16234f0fd2", 17},
               {"Outer.Calc.g",
                "ef6576052de6ab52d5c97800799640d8ff54b3aaed976e6107ac11c0cab89e31", 33}
             ]
  end

  test "the hash covers what the meaning of a function depends on" do
    body = """
      @k 1
      @k 2
      def f(x), do: g(x) + @k
      defp g(x), do: x
      @doc "Text"
      def other(x), do: x
    """

    base = hash(module(body))

    for {from, to, changes} <- [
          {"x: :int]", "x: :nat]", true},
          {"@k 2", "@k 3", true},
          {"@k 1", "@k 0", false},
          {"g(x), do: x\n", "g(x), do: x + 1\n", true},
          {"import Bitwise\n", "", true},
          {"  @doc", "  @on_load :x\n  @doc", true},
          {"  @doc", "  alias A.B\n  @doc", true},
          {"  @doc", "  defp g(x, y), do: x + y\n  @doc", true},
          {"other(x), do: x", "other(x), do: x + 1", false},
          {"Text", "Changed", false},
          {"  @k 1", "\n  # A comment\n\n  @k 1", false}
        ] do
      source = module(body)
      changed = String.replace(source, from, to)
      assert changed != source
      assert {to, hash(changed) != base} == {to, changes}
    end
  end

  test "a module without models has no functions" do
    assert Models.scan_module(
             %{module: "A", line: 1},
             nil,
             "defmodule A do\nuse GenServer\nend",
             "a.ex"
           ) == []

    assert Models.scan_module(%{module: "A", line: 1}, nil, "defmodule A do", "a.ex") == []
  end
end
