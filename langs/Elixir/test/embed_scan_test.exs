defmodule Leanfran.EmbedScanTest do
  use ExUnit.Case, async: true
  alias Leanfran.CLI
  alias Leanfran.CLI.{ContentError, Scan}
  alias Leanfran.Sha256

  @quotes ~s(""")

  setup do
    root =
      Path.join(
        System.tmp_dir!(),
        "leanfran-scan-#{System.pid()}-#{System.unique_integer([:positive])}"
      )

    File.mkdir_p!(root)
    on_exit(fn -> File.rm_rf!(root) end)
    {:ok, tmp_dir: root}
  end

  defp write(root, path, text) do
    path = Path.join(root, path)
    File.mkdir_p!(Path.dirname(path))
    File.write!(path, text)
  end

  defp scan(root, config \\ %{}), do: Scan.run(%{"root" => root, "config" => config})

  # Scans one module with the body, whose first line is the second one of the file.
  defp body(root, body) do
    write(root, "lib/a.ex", "defmodule A do use Leanfran\n#{body}\nend\n")
    scan(root).blocks
  end

  defp rejects(root, body, position, message) do
    error = assert_raise ContentError, fn -> body(root, body) end
    assert String.starts_with?(error.message, "lib/a.ex:#{position}: error: "), error.message
    assert error.message =~ message
  end

  # Leanfran.Embed.Diagnostics.locate, for the first occurrence of a text.
  defp locate(block, needle) do
    {offset, _} = :binary.match(block.text, needle)
    [start, line, column] = block.map |> Enum.filter(&(hd(&1) <= offset)) |> List.last()
    text = binary_part(block.text, start, offset - start)
    {line, column + length(String.codepoints(text))}
  end

  test "a heredoc", %{tmp_dir: root} do
    source = """
      x = "猫\u0301"; lean :one, ~S#{@quotes}
        def 猫 := 1
          \\n \#{x} \\\\ /\\ e\u0301z

      \t
        quoted \\#{@quotes} and \\#{@quotes} end
       less
        #{@quotes}, as: Other
    """

    [block] = body(root, source)

    assert block.text ==
             ~s(def 猫 := 1\n  \\n \#{x} \\\\ /\\ e\u0301z\n\n\nquoted """ and """ end\nless\n)

    # The text after a combined character has a column in code points.
    assert block.origin == %{file: "lib/a.ex", line: 2, column: 13}
    assert locate(block, "def") == {3, 5}
    assert locate(block, ":= 1") == {3, 11}
    assert locate(block, "\\n") == {4, 7}
    assert locate(block, "z") == {4, 23}
    assert locate(block, ~s(""")) == {7, 13}
    assert locate(block, "and") == {7, 17}
    assert locate(block, "end") == {7, 26}
    assert locate(block, "less") == {8, 4}
    assert List.last(block.map) == [byte_size(block.text), 9, 5]
  end

  test "line ends do not change a block", %{tmp_dir: root} do
    source = "  lean :one, ~S#{@quotes}\n    a\n\n      b \\#{@quotes}\n    #{@quotes}"
    [block] = body(root, source)
    assert body(root, String.replace(source, "\n", "\r\n")) == [block]
    assert block.hash == Sha256.hexdigest("a\n\n  b \"\"\"\n")
  end

  test "one line and an empty heredoc", %{tmp_dir: root} do
    [one, two] =
      body(root, "lean(:one, ~S\"a 猫 \\\\ \\n b\")\nLeanfran.lean :two, ~S#{@quotes}\n#{@quotes}")

    assert one.text == "a 猫 \\\\ \\n b"
    assert one.map == [[0, 2, 15]]
    assert locate(one, "b") == {2, 25}
    assert {two.text, two.map} == {"", [[0, 4, 1]]}
    assert two.origin.column == 1
  end

  test "literals that are not ~S", %{tmp_dir: root} do
    literal = "literal ~S"
    rejects(root, ~s(  lean :a, "text"), "2:12", literal)
    rejects(root, ~s(lean :a, """\n  text\n  """), "2:10", literal)
    rejects(root, ~s(lean :a, ~s"text"), "2:10", literal)
    rejects(root, ~s[lean :a, ~S(text)], "2:10", literal)
    rejects(root, ~s(lean :a, ~S'''\ntext\n'''), "2:10", literal)
    rejects(root, ~s(lean :a, @text), "2:10", literal)
    rejects(root, ~s(lean :a, text), "2:10", literal)
    rejects(root, ~s[lean(:a, read("a"))], "2:10", literal)
    rejects(root, ~s(lean :a, "a" <> "b"), "2:10", literal)
    rejects(root, ~s(Leanfran.lean :a, ~S"a" <> "b"), "2:19", literal)
    rejects(root, ~s(lean :a, nil), "2:10", literal)
    rejects(root, ~s(lean :a, "a \#{b}"), "2:13", "interpolation")
    rejects(root, ~s(lean :a, ~s"猫e\u0301 \#{b}"), "2:17", "interpolation")
    rejects(root, ~s(lean :a, """\n  é\n   e\u0301 \#{b}\n  """), "4:7", "interpolation")
    rejects(root, ~s(lean :a, ~S"a"x), "2:10", "modifiers")
    rejects(root, ~s(lean :a, ~S"a \\" b"), "2:10", "escaped quote")
    rejects(root, ~s(lean :a, ~S"a\nb"), "2:10", "one line")
  end

  test "names, options and places", %{tmp_dir: root} do
    for name <- ~w(:A :a_ :_a :a__b :aB :a? :é "a" name nil :"a-b") do
      rejects(root, ~s(lean #{name}, ~S"a"), "2:6", "snake_case atom")
    end

    for options <- ["as: :B", "as: A.B", "uses: []", "as: B, as: C", "[]", "x"] do
      assert_raise ContentError, ~r/lib\/a\.ex:2:1\d: error: .*as: Name/, fn ->
        body(root, ~s(lean :a, ~S"a", #{options}))
      end
    end

    place = "directly in the body of a defmodule"
    rejects(root, ~s(def f, do: lean :a, ~S"a"), "2:12", place)
    rejects(root, ~s(def f do\n  Leanfran.lean :a, ~S"a"\nend), "3:3", place)
    rejects(root, ~s(if true do\n  lean :a, ~S"a"\nend), "3:3", place)
    rejects(root, ~s(end\nLeanfran.lean :a, ~S"a"\ndefmodule B do), "3:1", place)
    rejects(root, ~s(end\ndefmodule :b do\nLeanfran.lean :a, ~S"a"), "4:1", "literal name")
  end

  test "only the macro of Leanfran is a block", %{tmp_dir: root} do
    write(root, "lib/a.ex", """
    # lean :comment, "a"
    defmodule A do
      @doc "lean :text, x"
      def lean(a, b), do: Other.lean(a, b)
      lean :one, "a"
    end
    """)

    assert scan(root).blocks == []
    write(root, "lib/a.ex", ~s(defmodule A, do: Leanfran.lean\(:one, ~S"a"\)))
    assert [%{name: "lib.one"}] = scan(root).blocks
    write(root, "lib/a.ex", "")
    assert scan(root).blocks == []
  end

  test "the names of modules", %{tmp_dir: root} do
    write(root, "lib/a.ex", """
    if true do
      defmodule A.B do
        use Leanfran
        lean :one, ~S"a"
        defmodule C.D do
          lean :sum_to2, ~S"a"
        end
        defmodule Elixir.E, do: lean(:three, ~S"a")
        defmodule __MODULE__.F, do: lean(:four, ~S"a")
      end
    end
    """)

    assert for(b <- scan(root).blocks, do: b.job.path) ==
             ~w(A.B.Lean.One A.B.C.D.Lean.SumTo2 E.Lean.Three A.B.F.Lean.Four)
  end

  test "collisions", %{tmp_dir: root} do
    rejects(root, ~s(lean :a, ~S"a"\nlean :a, ~S"a"), "3:1", "duplicate Lean block lib.a")
    rejects(root, ~s(lean :a_1, ~S"a"\n lean :a1, ~S"a"), "3:2", "generates the module A.Lean.A1")
    module = ~s(end\ndefmodule A.Lean.One do)
    rejects(root, ~s(lean :one, ~S"a"\n#{module}), "2:1", "A.Lean.One, which a source defines")
    write(root, "lib/b.ex", ~s(defmodule B do\n  Leanfran.lean :a, ~S"a"\nend))
    write(root, "lib/a.ex", ~s(defmodule A do\n  Leanfran.lean :a, ~S"a"\nend))
    assert_raise ContentError, ~r/\Alib\/b.ex:2:3: .*duplicate/, fn -> scan(root) end
  end

  test "imports", %{tmp_dir: root} do
    source = """
    lean :base, ~S"def a := 1"
    lean :user, ~S#{@quotes}
      /- import LeanElixirEmbed.lib.none /- -/ -/
      module -- import LeanElixirEmbed.lib.none
      import Lean public import LeanElixirEmbed.lib.base
      import LeanElixirEmbed.«lib».base
      def text := 1
      /-
      import LeanElixirEmbed.lib.none
      -/
      #{@quotes}
    lean :proofs, ~S#{@quotes}
      import LeanElixirModels
      import LeanElixirEmbed.lib.user
      #{@quotes}
    """

    [base, user, proofs] = body(root, source)
    assert {base.uses, base.needs_models} == {[], false}
    assert {user.uses, user.needs_models} == {["lib.base"], false}
    assert {proofs.uses, proofs.needs_models} == {["lib.user"], true}

    rejects(
      root,
      ~s(lean :a, ~S"""\n  -- 猫\n  import LeanElixirEmbed.lib.b\n  """),
      "4:10",
      "unknown Lean block lib.b"
    )

    import = &~s(lean :#{&1}, ~S"import LeanElixirEmbed.lib.#{&2}")
    rejects(root, import.("a", "a"), "2:20", "lib.a -> lib.a")
    cycle = Enum.join([import.("a", "b"), import.("b", "c"), import.("c", "b")], "\n")
    rejects(root, cycle, "4:20", "lib.b -> lib.c -> lib.b")
  end

  test "syntax errors", %{tmp_dir: root} do
    rejects(root, ~s(x = "猫e\u0301"; foo\(), "2:15", "unexpected reserved word: end")
    rejects(root, ~s(x = “a”), "2:5", "unexpected token")
    rejects(root, "# é \xFF", "2:5", "UTF-8")
  end

  test "directories", %{tmp_dir: root} do
    source = ~s(defmodule A do\n  Leanfran.lean :a, ~S"a"\nend)
    assert %{blocks: [], scope: ["lib"], stray: []} = scan(root)

    for d <- ~w(_build deps .git .leanfran .lake node_modules),
        do: write(root, "lib/#{d}/a.ex", source)

    write(root, "lib/My-App/a.ex", source)
    write(root, "lib/My-App/_lean/a.ex", "")
    write(root, "lib/_lean/old.ex", "syntax error (")
    write(root, "lib/a.exs", source)
    write(root, "other/a.ex", String.replace(source, "A", "B"))
    File.ln_s!(Path.join(root, "other"), Path.join(root, "lib/link"))
    File.ln_s!(Path.join(root, "other/a.ex"), Path.join(root, "lib/link.ex"))
    assert %{blocks: [block], stray: ["lib/_lean/old.ex"]} = scan(root)
    assert block.name == "lib.X4d792d417070.a"
    assert block.path == "LeanElixirEmbed/lib/X4d792d417070/a.lean"
    assert block.output == %{file: "lib/My-App/_lean/a.ex"}

    scan = scan(root, %{"paths" => ["./other/", "lib", "other"]})
    assert scan.scope == ["lib", "other"]
    assert for(b <- scan.blocks, do: b.origin.file) == ["lib/My-App/a.ex", "other/a.ex"]
    write(root, "a.ex", String.replace(source, "A", "C"))
    File.rm_rf!(Path.join(root, "lib"))
    scan = scan(root, %{"paths" => ["."]})
    assert scan.scope == ["."]

    assert for(b <- scan.blocks, do: {b.name, b.output.file}) == [
             {"a", "_lean/a.ex"},
             {"other.a", "other/_lean/a.ex"}
           ]

    for path <- ["missing", "a.ex", "../x", "/tmp", 1] do
      assert_raise ContentError, ~r/\Aleanfran.toml:1:1: error: expected a directory/, fn ->
        scan(root, %{"paths" => [path]})
      end
    end
  end

  test "the platform" do
    assert CLI.platform("27", 8) == nil
    assert CLI.platform("26", 8) =~ "OTP 27 or later"
    assert CLI.platform("27", 4) =~ "64-bit"
  end
end
