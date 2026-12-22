defmodule Leanfran.Embed.Literal do
  @moduledoc false
  # The syntax of a Lean block. The macro and the scanner read the arguments of a call with `block/1`, so that
  # they compute the same hash. Only the scanner has the source, which `map/2` needs.

  @literal ~s(expected the Lean source as a literal ~S"""...""" or ~S"...")
  @quotes ~s(""")

  @typedoc "The index of an argument, or the metadata of the node inside it."
  @type place :: {:argument, 0..2} | {:node, keyword()}
  @type block :: %{
          name: String.t(),
          text: String.t(),
          as: atom(),
          delimiter: String.t(),
          line: pos_integer(),
          column: pos_integer() | nil,
          indentation: non_neg_integer()
        }

  @doc "The error of a call at another place."
  def placement, do: "a Lean block must be directly in the body of a defmodule"

  @doc "The block of the two or three arguments of a call."
  @spec block([Macro.t()]) :: {:ok, block()} | {:error, place(), String.t()}
  def block([name, source | options]) do
    with {:ok, name} <- name(name),
         {:ok, literal} <- source(source),
         {:ok, as} <- options(options) do
      {:ok, Map.merge(literal, %{name: name, as: as})}
    end
  end

  defp name(name) do
    if is_atom(name) and name not in [nil, true, false] and
         Atom.to_string(name) =~ ~r/\A[a-z][a-z0-9]*(_[a-z0-9]+)*\z/,
       do: {:ok, Atom.to_string(name)},
       else:
         {:error, {:argument, 0},
          "expected the name of the Lean block as a snake_case atom such as :sum_to"}
  end

  defp options([]), do: {:ok, nil}
  defp options([[as: {:__aliases__, _, [as]}]]) when is_atom(as), do: {:ok, as}

  defp options(_) do
    {:error, {:argument, 2}, "expected the option as: Name, with a name of one part"}
  end

  defp source({:sigil_S, meta, [{:<<>>, inner, [text]}, modifiers]}) when is_binary(text) do
    text = String.replace(text, "\r\n", "\n")

    literal = %{
      text: text,
      delimiter: meta[:delimiter],
      line: meta[:line],
      column: meta[:column],
      indentation: inner[:indentation] || 0
    }

    # The text of a `"` sigil has a quote only when the source escapes it.
    error =
      cond do
        modifiers != [] -> "the literal of a Lean block takes no modifiers"
        meta[:delimiter] == @quotes -> nil
        meta[:delimiter] != "\"" -> @literal
        text =~ "\n" -> ~s(~S"..." must be on one line; use ~S"""...""")
        text =~ "\"" -> ~s(~S"..." cannot have an escaped quote; use ~S"""...""")
        true -> nil
      end

    if error, do: {:error, {:argument, 1}, error}, else: {:ok, literal}
  end

  defp source(node) do
    if meta = interpolation(node),
      do: {:error, {:node, meta}, "a Lean block cannot have an interpolation; " <> @literal},
      else: {:error, {:argument, 1}, @literal}
  end

  defp interpolation({:<<>>, _, parts}) do
    Enum.find_value(parts, fn
      {:"::", meta, [{{:., _, [Kernel, :to_string]}, _, _}, _]} -> meta
      _ -> nil
    end)
  end

  defp interpolation({_, _, [{:<<>>, _, _} = text, modifiers]}) when is_list(modifiers),
    do: interpolation(text)

  defp interpolation(_), do: nil

  @doc """
  The positions of the text in the source, for `Leanfran.Embed.Diagnostics.locate` of the compiler.

  An entry `[offset, line, column]` has an offset in bytes and a column in code points from 1. `lines` is the
  tuple of the lines of the source, and `block.column` is in code points too.
  """
  @spec map(block(), tuple()) ::
          {:ok, [[non_neg_integer()]]} | {:error, pos_integer(), pos_integer(), String.t()}
  def map(%{delimiter: "\"", line: line, column: column} = block, lines) do
    raw = lines |> elem(line - 1) |> drop(column - 1)

    if String.starts_with?(raw, ~s(~S") <> block.text <> "\""),
      do: {:ok, [[0, line, column + 3]]},
      else: {:error, line, column, ~s(cannot read the escapes of this literal; use ~S"""...""")}
  end

  def map(block, lines),
    do: heredoc(String.split(block.text, "\n"), block.line + 1, 0, block.indentation, lines, [])

  # The last line has the closing quotes.
  defp heredoc([""], line, offset, indentation, _, entries),
    do: {:ok, Enum.reverse(entries, [[offset, line, indentation + 1]])}

  # A heredoc removes the indentation of the closing quotes, and the backslash of an escaped `"""`.
  defp heredoc([text | rest], line, offset, indentation, lines, entries) do
    raw = elem(lines, line - 1)
    column = min(indentation, spaces(raw)) + 1
    parts = raw |> drop(column - 1) |> String.split("\\" <> @quotes)

    if Enum.join(parts, @quotes) == text do
      entries = parts(parts, line, offset, column, entries)
      heredoc(rest, line + 1, offset + byte_size(text) + 1, indentation, lines, entries)
    else
      {:error, line, column, "cannot read the escapes of this line"}
    end
  end

  defp parts([part | rest], line, offset, column, entries) do
    entries = [[offset, line, column] | entries]

    case rest do
      [] ->
        entries

      [next | rest] ->
        column = column + length(String.codepoints(part)) + 1
        parts([@quotes <> next | rest], line, offset + byte_size(part), column, entries)
    end
  end

  defp drop(text, count), do: text |> String.codepoints() |> Enum.drop(count) |> Enum.join()

  defp spaces(<<c, rest::binary>>) when c in ~c" \t", do: 1 + spaces(rest)
  defp spaces(_), do: 0
end
