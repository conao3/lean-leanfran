defmodule Leanfran.CLI.ContentError do
  @moduledoc false
  # An error of the project. `at/4` makes the message `<file>:<line>:<column>: error: <message>`.
  defexception [:message]

  @spec at(String.t(), pos_integer(), pos_integer(), String.t()) :: no_return()
  def at(file, line, column, message) do
    raise __MODULE__, message: "#{file}:#{line}:#{column}: error: #{message}"
  end
end

defmodule Leanfran.CLI.Source do
  @moduledoc false
  # Reads Elixir source as a syntax tree, without expanding or running it.
  alias Leanfran.CLI.ContentError

  @options [columns: true, token_metadata: true, emit_warnings: false]

  @doc """
  The syntax tree of a source, with columns in code points.

  Elixir counts the graphemes of a string and the code points of the rest. In a copy of the source with one
  letter for each character beyond ASCII, both are the same, so the tree gets the metadata of that copy.
  """
  @spec parse(String.t(), String.t()) :: Macro.t()
  def parse(source, file) do
    unless String.valid?(source) do
      {line, column} = invalid(source)
      ContentError.at(file, line, column, "expected UTF-8")
    end

    ascii? = source == for(<<c <- source>>, c < 0x80, into: "", do: <<c>>)
    copy = if ascii?, do: source, else: copy(source)

    case Code.string_to_quoted(source, @options) do
      {:ok, tree} when ascii? ->
        tree

      {:ok, tree} ->
        case Code.string_to_quoted(copy, @options) do
          {:ok, located} -> relocate(tree, located)
          {:error, _} -> tree
        end

      {:error, {meta, message, token}} ->
        {line, column} = error_position(copy, meta)
        ContentError.at(file, line, column, text(message, token))
    end
  end

  @doc "The first position of an argument of the call at a line and a column, for arguments without metadata."
  @spec argument(String.t(), {pos_integer(), pos_integer()}, non_neg_integer()) ::
          {pos_integer(), pos_integer()}
  def argument(source, position, index) do
    options = [literal_encoder: &{:ok, {:__block__, &2, [&1]}}] ++ @options

    with {:ok, tree} <- Code.string_to_quoted(copy(source), options),
         {_, arguments} when is_list(arguments) <-
           Macro.prewalk(tree, nil, &call(&1, &2, position)),
         {_, first} when first != nil <- Macro.prewalk(Enum.at(arguments, index), nil, &first/2) do
      first
    else
      _ -> position
    end
  end

  defp call({_, meta, arguments} = node, nil, position) when is_list(arguments) do
    if arguments != [] and match?([_, _ | _], arguments) and position(meta) == position,
      do: {node, arguments},
      else: {node, nil}
  end

  defp call(node, found, _), do: {node, found}

  defp first({_, meta, _} = node, found) do
    case position(meta) do
      {nil, _} -> {node, found}
      position -> {node, if(found, do: min(found, position), else: position)}
    end
  end

  defp first(node, found), do: {node, found}

  @doc "The line and the column of metadata."
  def position(meta), do: {meta[:line], meta[:column]}

  defp copy(source) do
    for <<c::utf8 <- source>>, into: "", do: if(c < 0x80, do: <<c>>, else: "猫")
  end

  defp relocate({name, _, arguments}, {located, meta, others}) when is_list(meta),
    do: {relocate(name, located), meta, relocate(arguments, others)}

  defp relocate({a, b}, {c, d}), do: {relocate(a, c), relocate(b, d)}
  defp relocate([a | rest], [b | others]), do: [relocate(a, b) | relocate(rest, others)]
  defp relocate(node, _), do: node

  # Only the original source has every error, such as a character that Elixir does not know.
  defp error_position(copy, meta) do
    with {:error, {located, _, _}} <- Code.string_to_quoted(copy, @options),
         true <- located[:line] == meta[:line] do
      {located[:line], located[:column] || 1}
    else
      _ -> {meta[:line] || 1, meta[:column] || 1}
    end
  end

  defp text({before, rest}, token), do: text(before <> token <> rest, "")
  defp text(message, token), do: (message <> token) |> String.split("\n") |> hd()

  defp invalid(source) do
    {_, valid, _} = :unicode.characters_to_binary(source)
    lines = String.split(valid, "\n")
    {length(lines), length(String.codepoints(List.last(lines))) + 1}
  end
end
