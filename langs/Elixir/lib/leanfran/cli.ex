defmodule Leanfran.CLI do
  @moduledoc false
  # The commands `scan` and `translate`, which `leanfran --lang elixir sync`, `check` and `status` run with
  # `elixir -pa <ebin> -e 'Leanfran.CLI.main(System.argv())' -- <command>`.
  alias Leanfran.CLI.{ContentError, Scan}
  alias Leanfran.{Json, ValidationError, Version}

  @minimum_otp 27

  @doc "Runs a command and stops the VM with its exit code."
  @spec main([String.t()]) :: no_return()
  def main(arguments) do
    # A `.beam` file of the project must not replace a module.
    :code.del_path(~c".")
    :io.setopts(:standard_error, encoding: :unicode)
    System.halt(run(arguments))
  end

  @spec run([String.t()]) :: 0 | 252 | 254 | 255
  def run([]) do
    IO.puts(:stderr, "usage: leanfran-elixir <command>")
    252
  end

  def run(["--version" | _]), do: print(Version.version())

  def run([command | _]) when command in ["-h", "--help"],
    do: print("usage: leanfran-elixir <command>")

  def run([command | _]) when command in ["sync", "check", "status"] do
    error(
      255,
      "the leanfran compiler that ran this module tool is older than leanfran-elixir #{Version.version()}; upgrade"
    )
  end

  def run([command, option]) when command in ["scan", "translate"] and option in ["-h", "--help"],
    do: print("usage: leanfran-elixir #{command}")

  def run([command | options]) when command in ["scan", "translate"] do
    cond do
      message = platform(System.otp_release(), :erlang.system_info(:wordsize)) ->
        error(255, message)

      message = versions() ->
        error(255, message)

      options != [] ->
        error(252, "unknown option '#{hd(options)}' for #{command}")

      true ->
        input(command)
    end
  end

  def run([command | _]), do: error(252, "unknown command '#{command}'")

  @doc "The reason why the package does not run on a BEAM."
  def platform(otp, wordsize) do
    cond do
      String.to_integer(otp) < @minimum_otp ->
        "leanfran needs Erlang/OTP #{@minimum_otp} or later, not #{otp}"

      wordsize != 8 ->
        "leanfran needs a 64-bit BEAM"

      true ->
        nil
    end
  end

  defp versions do
    Enum.find_value(
      [
        {"LEANFRAN_VERSION", "release", Version.version()},
        {"LEANFRAN_GENERATOR_VERSION", "generator", "#{Version.generator_version()}"},
        {"LEANFRAN_LEAN_VERSION", "Lean", Version.lean_version()}
      ],
      fn {name, label, expected} ->
        case System.get_env(name) do
          ^expected -> nil
          nil -> "run leanfran --lang elixir sync, check or status in the Elixir project"
          value -> "compiler #{label} version \"#{value}\", expected #{expected}; upgrade"
        end
      end
    )
  end

  defp input(command) do
    case Json.parse(read()) do
      %{"root" => root} = input when is_binary(root) ->
        cond do
          input["format"] != {:int, "1"} -> error(252, "expected format 1")
          not File.dir?(root) -> error(254, "not a directory: #{root}")
          true -> execute(command, input)
        end

      _ ->
        error(252, "the input of #{command} must be an object with the string \"root\"")
    end
  rescue
    e in ValidationError ->
      error(252, "the input of #{command} is not JSON: #{Exception.message(e)}")
  end

  defp execute(command, input) do
    result = if command == "scan", do: Scan.run(input), else: translate(input)
    print(Json.encode(strings(result)))
  rescue
    e in ContentError ->
      IO.puts(:stderr, e.message)
      254

    e ->
      error(255, Exception.message(e))
  end

  defp translate(input) do
    if Code.ensure_loaded?(Leanfran.CLI.Translate),
      do: apply(Leanfran.CLI.Translate, :run, [input]),
      else: %{format: 1, modules: [], aggregates: [], functions: [], errors: []}
  end

  # The writer of JSON takes only strings as keys.
  defp strings(map) when is_map(map),
    do: Map.new(map, fn {key, value} -> {to_string(key), strings(value)} end)

  defp strings(list) when is_list(list), do: Enum.map(list, &strings/1)
  defp strings(value), do: value

  # The VM can start to read before a change of the encoding, so the text has the encoding of the locale.
  defp read do
    case {IO.read(:stdio, :eof), :io.getopts()[:encoding]} do
      {text, :unicode} when is_binary(text) -> text
      {text, _} when is_binary(text) -> :unicode.characters_to_binary(text, :utf8, :latin1)
      _ -> ""
    end
  end

  # The output is UTF-8 in every locale.
  defp print(text) do
    :ok = :io.setopts(:standard_io, encoding: :latin1)
    IO.binwrite(:stdio, [text, "\n"])
    0
  end

  defp error(code, message) do
    IO.puts(:stderr, "leanfran: #{message}")
    code
  end
end
