defmodule Leanfran.Embed do
  @moduledoc false
  alias Leanfran.Embed.Literal
  alias Leanfran.Sha256

  @sync "leanfran --lang elixir sync"

  @doc "The id of a block, from the directory of its source below the project and its name."
  @spec id(Path.t(), String.t()) :: String.t()
  def id(directory, name) do
    directories = Enum.reject(Path.split(directory), &(&1 == "."))
    Enum.map_join(directories ++ [name], ".", &component/1)
  end

  # Lean and the workspace accept every name after the encoding.
  defp component(name) do
    if name =~ ~r/\A[a-z][A-Za-z0-9_]*\z/,
      do: name,
      else: "X" <> Base.encode16(name, case: :lower)
  end

  @doc "The module that the block of a module generates."
  @spec target(String.t(), String.t()) :: String.t()
  def target(caller, name), do: "#{caller}.Lean.#{pascal(name)}"

  @doc "The generated file, next to the source."
  @spec output(Path.t(), String.t()) :: Path.t()
  def output(directory, name), do: Path.join([directory, "_lean", name <> ".ex"])

  defp pascal(name), do: name |> String.split("_") |> Enum.map_join(&String.capitalize/1)

  @doc false
  def expand(arguments, caller) do
    cond do
      Path.extname(caller.file) != ".ex" ->
        fail(caller, caller.line, "a Lean block must be in a .ex file")

      caller.module == nil or caller.function != nil ->
        fail(caller, caller.line, Literal.placement())

      true ->
        case Literal.block(arguments) do
          {:ok, block} -> install(block, caller)
          {:error, {:node, meta}, message} -> fail(caller, meta[:line], message)
          {:error, {:argument, _}, message} -> fail(caller, caller.line, message)
        end
    end
  end

  defp install(%{name: name, text: text, as: as}, caller) do
    directory = Path.dirname(caller.file)
    file = output(directory, name)
    hash = Sha256.hexdigest(text)
    target = target(inspect(caller.module), name)
    id = id(below_root(directory), name)

    unless second_line(file) == "# leanfran block #{hash} #{target}" do
      fail(
        caller,
        caller.line,
        "leanfran: the Lean block #{id} is out of date; run '#{@sync}'" <> advice()
      )
    end

    register(caller.module)
    module = Module.concat([target])
    Module.put_attribute(caller.module, :external_resource, file)
    Module.put_attribute(caller.module, :leanfran_blocks, %{id: id, module: module, hash: hash})
    as = {:__aliases__, [alias: false], [as || String.to_atom(pascal(name))]}

    quote do
      alias unquote(module), as: unquote(as), warn: false
    end
  end

  defp register(module) do
    unless Module.has_attribute?(module, :leanfran_blocks) do
      Module.register_attribute(module, :leanfran_blocks, accumulate: true)
      Module.put_attribute(module, :before_compile, __MODULE__)
    end
  end

  defmacro __before_compile__(env) do
    blocks = env.module |> Module.get_attribute(:leanfran_blocks) |> Enum.reverse()

    quote do
      @doc false
      def __leanfran_blocks__, do: unquote(Macro.escape(blocks))
    end
  end

  # The generated file is read as text, so that no module waits for another one during the compilation.
  defp second_line(path) do
    with {:ok, text} <- File.read(path),
         [_, line | _] <- String.split(text, "\n", parts: 3) do
      String.trim_trailing(line, "\r")
    else
      _ -> nil
    end
  end

  defp advice do
    if System.get_env("LEANFRAN_AUTO_SYNC") == "1" do
      "\nLEANFRAN_AUTO_SYNC=1 needs `compilers: [:leanfran] ++ Mix.compilers()` in the project of mix.exs"
    else
      ""
    end
  end

  # The compiler finds the root of the project in the same way.
  defp below_root(directory) do
    root = find_up(directory, "leanfran.toml") || find_up(directory, "mix.exs") || directory
    Path.relative_to(directory, root)
  end

  defp find_up(directory, file) do
    cond do
      File.regular?(Path.join(directory, file)) -> directory
      Path.dirname(directory) == directory -> nil
      true -> find_up(Path.dirname(directory), file)
    end
  end

  defp fail(caller, line, message) do
    raise CompileError,
      file: Path.relative_to_cwd(caller.file),
      line: line,
      description: message
  end
end
