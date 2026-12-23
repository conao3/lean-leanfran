defmodule Leanfran.CLI.Models do
  @moduledoc false
  # Finds the models of a source without running it. A module that has a model may contain only the
  # statements that `check/1` accepts, so that no macro can change the meaning of an operator.
  #
  # The syntax tree of a source depends on the version of Elixir, so the hash of a function covers the
  # lines of the source that its meaning depends on.

  alias Leanfran.Sha256
  alias Leanfran.Verify

  # Raise it when the translation of an unchanged function changes.
  @translator_version 2

  # The names that the translation gives a fixed meaning.
  @protected ~w(Integer Bitwise Enum Kernel Leanfran Elixir)a

  # An attribute with an effect on the compilation of the module.
  @reserved ~w(after_compile after_verify before_compile behaviour callback compile deprecated derive
               dialyzer enforce_keys external_resource fallback_to_any file impl macrocallback nifs
               on_definition on_load opaque optional_callbacks protocol since type typedoc typep vsn)a

  @type clause :: map()
  @type model :: map()

  @spec translator_version() :: pos_integer()
  def translator_version, do: @translator_version

  @doc """
  The models of one module, as the `functions` of a scan.

  `mod_info` has the full name of the module as `:module` and the line of its `defmodule` as `:line`. The
  function reads `source` again with the metadata that it needs, so `ast` may come from a parser with
  other options, and gives the line if `mod_info` has none.
  """
  @spec scan_module(map(), Macro.t(), String.t(), String.t()) :: [map()]
  def scan_module(mod_info, ast, source, rel_path) do
    name = mod_info |> Map.get(:module) |> to_string() |> String.replace_prefix("Elixir.", "")
    line = Map.get(mod_info, :line) || line(ast)

    source
    |> modules(rel_path)
    |> Enum.filter(&(&1.line == line and &1.name == name))
    |> Enum.flat_map(&functions/1)
  end

  @doc "The modules of a source, or none if it has an error of syntax."
  @spec modules(String.t(), String.t()) :: [map()]
  def modules(source, file) do
    options = [
      columns: true,
      token_metadata: true,
      emit_warnings: false,
      literal_encoder: &{:ok, {:__block__, &2, [&1]}}
    ]

    case Code.string_to_quoted(source, options) do
      {:ok, ast} ->
        lines = source |> String.split("\n") |> List.to_tuple()
        context = %{file: file, lines: lines, parent: nil, enclosing: []}
        collect(statements(ast), tuple_size(lines), context)

      {:error, _} ->
        []
    end
  end

  defp statements({:__block__, _, [{:__block__, _, _} = inner]}), do: statements(inner)
  defp statements({:__block__, _, list}), do: list
  defp statements(node), do: [node]

  # `limit` is the last line that a statement of `list` can reach.
  defp collect(list, limit, context) do
    statements = Enum.map(list, &statement(&1, limit, context.lines))

    list
    |> Enum.with_index()
    |> Enum.flat_map(fn {raw, i} ->
      nested(raw, limit, %{context | enclosing: context.enclosing ++ Enum.take(statements, i)})
    end)
  end

  defp nested(
         {:defmodule, meta, [{:__aliases__, _, path}, [{_, body} | _]]} = raw,
         limit,
         context
       ) do
    case name(path, context.parent) do
      nil ->
        []

      name ->
        limit = if line = meta[:end][:line], do: line - 1, else: limit
        inner = %{context | parent: name}
        own = body |> statements() |> Enum.map(&statement(&1, limit, context.lines))
        [module(name, line(raw), own, inner) | collect(statements(body), limit, inner)]
    end
  end

  # A module inside another expression, such as `if`, depends on what the expression does.
  defp nested(raw, limit, context) do
    {_, found} =
      Macro.traverse(
        raw,
        [],
        fn
          {:defmodule, _, _} = node, found -> {nil, [node | found]}
          node, found -> {node, found}
        end,
        &{&1, &2}
      )

    for node <- Enum.reverse(found), module <- nested(node, limit, context) do
      reason = "line #{line(raw)}: the module is inside another expression"
      models = for model <- module.models, do: %{model | error: model.error || reason}
      %{module | rejected: reason, models: models}
    end
  end

  # The name of a module, as in `Leanfran.CLI.Scan`.
  defp name([head | rest] = path, parent) do
    cond do
      not Enum.all?(rest, &is_atom/1) -> nil
      head == :"Elixir" -> Enum.join(rest, ".")
      is_atom(head) -> Enum.join(List.wrap(parent) ++ path, ".")
      match?({:__MODULE__, _, _}, head) and parent != nil -> Enum.join([parent | rest], ".")
      true -> nil
    end
  end

  defp statement(raw, limit, lines) do
    first = line(raw)
    last = max(min(last_line(raw, limit), tuple_size(lines)), first)
    text = for i <- first..last//1, do: elem(lines, i - 1)
    %{node: plain(raw), line: first, text: trim(text)}
  end

  # The range of a statement without an end in the metadata can contain comments after it.
  defp trim(lines) do
    lines
    |> Enum.reverse()
    |> Enum.drop_while(&Regex.match?(~r/\A\s*(#|\z)/, &1))
    |> Enum.reverse()
    |> Enum.join("\n")
  end

  defp line({_, meta, _}) when is_list(meta), do: meta[:line] || 1
  defp line(_), do: 1

  defp last_line({_, meta, _} = raw, limit) when is_list(meta) do
    cond do
      line = meta[:end_of_expression][:line] -> max(line, max_line(raw))
      line = meta[:end][:line] -> line
      delimited?(raw) -> limit
      true -> max_line(raw)
    end
  end

  defp last_line(_, limit), do: limit

  # The metadata has the first line of a string, and no last line.
  defp delimited?(raw) do
    {_, found} =
      Macro.prewalk(raw, false, fn
        {_, meta, _} = node, found when is_list(meta) -> {node, found or meta[:delimiter] != nil}
        node, found -> {node, found}
      end)

    found
  end

  defp max_line(raw) do
    {_, last} =
      Macro.prewalk(raw, 1, fn
        {_, meta, _} = node, last when is_list(meta) -> {node, meta_line(meta, last)}
        node, last -> {node, last}
      end)

    last
  end

  defp meta_line(meta, last) do
    Enum.reduce(meta, last, fn
      {:line, line}, last when is_integer(line) -> max(line, last)
      {_, [{key, _} | _] = nested}, last when is_atom(key) -> meta_line(nested, last)
      _, last -> last
    end)
  end

  @doc "The syntax tree without the blocks of one form, which the options of the parser add."
  @spec plain(Macro.t()) :: Macro.t()
  def plain({:__block__, _, [node]}), do: plain(node)
  def plain({form, meta, args}), do: {plain(form), meta, plain(args)}
  def plain({a, b}), do: {plain(a), plain(b)}
  def plain(list) when is_list(list), do: Enum.map(list, &plain/1)
  def plain(node), do: node

  # One module

  defp module(name, line, own, context) do
    own = Enum.with_index(own, &Map.put(&1, :index, &2))
    clauses = Enum.flat_map(own, &clause/1)

    module = %{
      name: name,
      file: context.file,
      line: line,
      statements: own,
      enclosing: Enum.filter(context.enclosing, &directive?/1),
      clauses: Enum.group_by(clauses, &{&1.name, &1.arity}),
      names: MapSet.new(clauses, & &1.name),
      bitwise: Enum.any?(context.enclosing ++ own, &bitwise?(&1.node)),
      rejected: rejected(own, context.enclosing)
    }

    Map.put(module, :models, if(verify?(own), do: models(module), else: []))
  end

  defp verify?(own),
    do: Enum.any?(own, &match?({:use, _, [{:__aliases__, _, [:Leanfran, :Verify]} | _]}, &1.node))

  defp directive?(%{node: {kind, _, _}}),
    do: kind not in ~w(def defp defmacro defmacrop defmodule @ model lean)a

  defp directive?(_), do: true

  defp rejected(own, enclosing) do
    Enum.find_value(enclosing, &reason(&1, enclosing(&1.node))) ||
      Enum.find_value(own, &reason(&1, check(&1.node)))
  end

  defp reason(_, :ok), do: nil
  defp reason(%{line: line}, {:error, message}), do: "line #{line}: #{message}"

  # A statement around the module is in its scope: an import, an alias and a macro that can contain them.
  defp enclosing({:defmodule, _, [{:__aliases__, _, [first | _]} | _]}), do: aliased([first])

  defp enclosing({kind, _, args} = node)
       when kind in ~w(def defp defmacro defmacrop defguard defguardp defstruct defexception defdelegate @)a and
              is_list(args) do
    if unquote?(node), do: {:error, "unquote outside a macro"}, else: :ok
  end

  defp enclosing(node), do: check(node)

  @doc false
  # The statements that a module with a model may have.
  @spec check(Macro.t()) :: :ok | {:error, String.t()}
  def check(node)

  def check({:use, _, [{:__aliases__, _, path}]})
      when path in [[:Leanfran], [:Leanfran, :Verify]],
      do: :ok

  def check({:import, _, _} = node), do: if(bitwise?(node), do: :ok, else: unsupported(node))

  def check({kind, _, [target | options]} = node) when kind in [:alias, :require] do
    case {target, options} do
      {{:__aliases__, _, path}, []} -> aliased([List.last(path)])
      {{{:., _, [_, :{}]}, _, list}, []} -> aliased(Enum.map(list, &last_name/1))
      {{:__aliases__, _, _}, [[as: {:__aliases__, _, [name]}]]} -> aliased([name])
      _ -> unsupported(node)
    end
  end

  def check({:@, _, [{name, _, [value]}]} = node) when name in [:doc, :moduledoc, :spec] do
    if name == :spec or literal?(value) or keyword?(value) or literal_sigil?(value),
      do: no_unquote(node),
      else: unsupported(node)
  end

  def check({:@, _, [{name, _, [value]}]} = node) when is_atom(name) do
    if name not in @reserved and literal?(value), do: :ok, else: unsupported(node)
  end

  def check({kind, _, [_ | _]} = node) when kind in [:def, :defp] do
    if head(node), do: no_unquote(node), else: unsupported(node)
  end

  def check({:model, _, [_, _]}), do: :ok
  def check({:lean, _, [name | rest]}), do: block(name, rest)

  def check({{:., _, [{:__aliases__, _, [:Leanfran]}, :lean]}, _, [name | rest]}),
    do: block(name, rest)

  def check(node), do: unsupported(node)

  # A block adds an alias for its generated module.
  defp block(name, rest) do
    as = rest |> List.last() |> List.wrap() |> List.keyfind(:as, 0)

    cond do
      as != nil -> aliased([last_name(elem(as, 1))])
      is_atom(name) -> aliased([name |> to_string() |> Macro.camelize() |> String.to_atom()])
      true -> {:error, "expected a literal block name"}
    end
  end

  defp last_name({:__aliases__, _, path}), do: List.last(path)
  defp last_name(_), do: nil

  defp aliased(names) do
    cond do
      Enum.any?(names, &(not is_atom(&1) or &1 == nil)) ->
        {:error, "expected a literal alias"}

      name = Enum.find(names, &(&1 in @protected)) ->
        {:error, "an alias changes the meaning of #{name}"}

      true ->
        :ok
    end
  end

  defp bitwise?(node), do: match?({:import, _, [{:__aliases__, _, [:Bitwise]}]}, node)

  defp unsupported(node) do
    text = node |> Macro.to_string() |> String.split("\n") |> hd() |> String.slice(0, 60)
    {:error, "a module with a model cannot contain #{text}"}
  end

  defp no_unquote(node),
    do:
      if(unquote?(node), do: {:error, "a module with a model cannot contain unquote"}, else: :ok)

  defp unquote?(node) do
    {_, found} =
      Macro.prewalk(node, false, fn
        {name, _, _} = node, _ when name in [:unquote, :unquote_splicing] -> {node, true}
        node, found -> {node, found}
      end)

    found
  end

  @doc "Whether `node` is a value without any evaluation."
  @spec literal?(Macro.t()) :: boolean()
  def literal?({:-, _, [x]}) when is_number(x), do: true
  def literal?({:{}, _, items}), do: literal?(items)
  def literal?({a, b}), do: literal?(a) and literal?(b)
  def literal?(list) when is_list(list), do: Enum.all?(list, &literal?/1)
  def literal?(node), do: is_atom(node) or is_number(node) or is_binary(node)

  defp keyword?(value),
    do: is_list(value) and Enum.all?(value, &(match?({_, _}, &1) and literal?(&1)))

  defp literal_sigil?({name, _, [{:<<>>, _, [text]}, []]}) when is_atom(name) and is_binary(text),
    do: name in [:sigil_S, :sigil_s]

  defp literal_sigil?(_), do: false

  # Functions

  defp head({_, _, [{:when, _, [call, guard]} | rest]}), do: head(call, guard, rest)
  defp head({_, _, [call | rest]}), do: head(call, nil, rest)

  defp head({name, _, args}, guard, rest) when is_atom(name) and (is_list(args) or is_atom(args)),
    do: {name, if(is_list(args), do: args, else: []), guard, List.first(rest)}

  defp head(_, _, _), do: nil

  defp clause(%{node: {kind, meta, [_ | _]} = node} = statement) when kind in [:def, :defp] do
    case head(node) do
      nil ->
        []

      {name, args, guard, body} ->
        [
          %{
            name: name,
            arity: length(args),
            kind: kind,
            args: args,
            guard: guard,
            body: body,
            meta: meta,
            index: statement.index,
            text: statement.text,
            node: node
          }
        ]
    end
  end

  defp clause(_), do: []

  @doc "The statement that gives `name` its value at the statement `index`."
  @spec attribute(map(), atom(), non_neg_integer()) :: map() | nil
  def attribute(module, name, index) do
    module.statements
    |> Enum.take(index)
    |> Enum.filter(&match?(%{node: {:@, _, [{^name, _, [_]}]}}, &1))
    |> List.last()
  end

  # The functions of the module with the name of a call in `clause`, whatever the arity.
  defp called(module, clause) do
    names = clause |> names() |> Enum.uniq() |> Enum.filter(&(&1 in module.names))
    for {{name, _} = key, _} <- module.clauses, name in names, do: key
  end

  @doc "Whether the clause has a call or a capture of a function `name`."
  @spec mentions?(clause(), atom()) :: boolean()
  def mentions?(clause, name), do: name in names(clause)

  defp names(clause) do
    {_, names} =
      Macro.prewalk(Map.take(clause, [:args, :guard, :body]) |> Map.values(), [], fn
        # The name in `&name/arity` has no arguments.
        {:&, _, [{:/, _, [{name, _, context}, _]}]} = node, names
        when is_atom(name) and is_atom(context) ->
          {node, [name | names]}

        {name, _, args} = node, names when is_atom(name) and is_list(args) ->
          {node, [name | names]}

        node, names ->
          {node, names}
      end)

    names
  end

  @doc "The functions that `key` can call, with itself."
  @spec reachable(map(), {atom(), arity()}) :: [{atom(), arity()}]
  def reachable(module, key), do: module |> reachable([key], []) |> Enum.sort()

  defp reachable(_, [], seen), do: seen

  defp reachable(module, [key | rest], seen) do
    if key in seen do
      reachable(module, rest, seen)
    else
      calls = module.clauses |> Map.get(key, []) |> Enum.flat_map(&called(module, &1))
      reachable(module, calls ++ rest, [key | seen])
    end
  end

  # Models

  defp models(module) do
    {models, _} =
      module.statements
      |> Enum.filter(&match?(%{node: {:model, _, [name, _]}} when is_atom(name), &1))
      |> Enum.map_reduce([], fn %{node: {:model, meta, [name, options]}} = statement, seen ->
        {contract, error} =
          case Verify.contract(name, options) do
            {:ok, contract} -> {contract, nil}
            {:error, message} -> {nil, message}
          end

        error = if name in seen, do: "duplicate model of #{name}", else: error

        model = %{
          id: "#{module.name}.#{name}",
          name: name,
          contract: contract,
          error: error || module.rejected,
          line: meta[:line],
          column: meta[:column],
          text: statement.text
        }

        {model, [name | seen]}
      end)

    Enum.uniq_by(Enum.reverse(models), & &1.id) |> Enum.reverse()
  end

  @doc "The models of a module, as the `functions` of a scan."
  @spec functions(map()) :: [map()]
  def functions(module) do
    for model <- module.models do
      %{
        "id" => model.id,
        "labels" => labels(model.contract),
        "hash" => hash(module, model),
        "origin" => %{"file" => module.file, "line" => model.line, "column" => model.column},
        "data" => data(model)
      }
    end
  end

  defp labels(nil), do: ["model"]

  defp labels(contract) do
    if(contract.refines, do: ["refines"], else: []) ++
      Enum.map(contract.ensures, fn {label, _} -> to_string(label) end)
  end

  defp data(model) do
    rejected = if model.error, do: %{"rejected" => model.error}, else: %{}
    if model.contract, do: Map.merge(contract(model.contract), rejected), else: rejected
  end

  # A list of pairs keeps the order of the parameters, which an object of JSON loses.
  defp contract(contract) do
    %{
      "params" => for({name, t} <- contract.params, do: [to_string(name), type(t)]),
      "returns" => type(contract.returns),
      "refines" => contract.refines,
      "requires" => contract.requires,
      "ensures" => for({label, post} <- contract.ensures, do: [to_string(label), post])
    }
  end

  defp type(t) when is_atom(t), do: to_string(t)
  defp type(t) when is_binary(t), do: t
  defp type(t) when is_tuple(t), do: t |> Tuple.to_list() |> Enum.map(&type/1)

  defp hash(module, model) do
    arity = if model.contract, do: length(model.contract.params)

    keys =
      for {name, n} = key <- Map.keys(module.clauses), name == model.name, n == arity, do: key

    reachable = keys |> Enum.flat_map(&reachable(module, &1)) |> Enum.uniq() |> Enum.sort()

    scope =
      for %{node: node, text: text} <- module.enclosing ++ module.statements,
          directive?(%{node: node}) or check(node) != :ok,
          do: ["scope", text]

    functions =
      for key <- reachable, clause <- module.clauses[key] do
        ["clause", to_string(clause.name), clause.text | attributes(module, clause)]
      end

    contracts =
      for other <- module.models,
          other.id == model.id or Enum.any?(reachable, fn {name, _} -> name == other.name end),
          do: ["model", other.id, if(other.error, do: "rejected", else: ""), other.text]

    # The arities of a name are in the names of the translated functions.
    arities =
      for {name, arity} <- module.clauses |> Map.keys() |> Enum.sort(),
          Enum.any?(reachable, fn {other, _} -> other == name end),
          do: ["arity", to_string(name), to_string(arity)]

    header = ["translator", to_string(@translator_version), model.id]

    # The length of each text keeps two lists of texts from having the same bytes.
    [header | scope ++ arities ++ functions ++ contracts]
    |> Enum.map(fn row ->
      [to_string(length(row)), ?\n | Enum.map(row, &[to_string(byte_size(&1)), ?:, &1, ?\n])]
    end)
    |> IO.iodata_to_binary()
    |> Sha256.hexdigest()
  end

  defp attributes(module, clause) do
    {_, names} =
      Macro.prewalk(clause.node, [], fn
        {:@, _, [{name, _, context}]} = node, names when is_atom(name) and is_atom(context) ->
          {node, [name | names]}

        node, names ->
          {node, names}
      end)

    for name <- names |> Enum.uniq() |> Enum.sort(),
        statement = attribute(module, name, clause.index),
        do: statement.text
  end
end
