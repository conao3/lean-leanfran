defmodule Mix.Tasks.Compile.Leanfran do
  @shortdoc "Generates the code of the Lean blocks with LEANFRAN_AUTO_SYNC=1"
  @moduledoc """
  Runs `leanfran --lang elixir sync` before the sources are compiled.

  Add the compiler to the project of `mix.exs`:

      compilers: [:leanfran] ++ Mix.compilers()

  It does nothing unless the environment has `LEANFRAN_AUTO_SYNC=1`. `LEANFRAN_CLI` is the path of the
  leanfran compiler, `leanfran` by default.
  """
  use Mix.Task.Compiler

  @impl true
  def run(_arguments) do
    if System.get_env("LEANFRAN_AUTO_SYNC") == "1", do: sync(File.cwd!()), else: {:noop, []}
  end

  defp sync(root) do
    arguments = ["--lang", "elixir", "sync", "--dir", root]
    # The sync must not start another one, or wait for the compilation of the project.
    environment = [{"LEANFRAN_AUTO_SYNC", "0"}, {"LEANFRAN_SYNC_MODELS", "0"}]
    program = System.get_env("LEANFRAN_CLI", "leanfran")

    case execute(program, arguments, environment) do
      0 -> {:ok, []}
      status -> failed("leanfran #{Enum.join(arguments, " ")} failed (exit #{status})")
    end
  end

  # 127 is the status of a shell for a missing program.
  defp execute(program, arguments, environment) do
    {_, status} = System.cmd(program, arguments, env: environment, into: IO.stream())
    status
  rescue
    e in ErlangError ->
      IO.puts(:stderr, "leanfran: could not run #{program}: #{inspect(e.original)}")
      127
  end

  defp failed(message) do
    IO.puts(:stderr, "leanfran: #{message}")

    {:error,
     [
       %Mix.Task.Compiler.Diagnostic{
         compiler_name: "leanfran",
         file: nil,
         position: 0,
         message: message,
         severity: :error
       }
     ]}
  end
end
