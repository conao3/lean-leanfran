defmodule Leanfran.CLI.Translate do
  @moduledoc false
  # Translates the functions with a model to Lean, from the syntax of the source.
  #
  # Each function becomes a definition in the monad `Elixir.M`. An expression becomes a value: its Lean term,
  # its type, whether the term is pure (a term that can fail has the type `Elixir.M t`), and a proposition
  # for a condition that has one. An integer type of a contract is an `Int` between the arguments and the
  # result, as in Elixir.
  #
  # The types of a value are :int, :bool, :string, :atom, :unit, {:list, t}, {:option, t}, {:except, e, t},
  # {:tuple, ts}, {:named, name} and :any, a part that the syntax does not tell.
  #
  # A function that calls itself becomes a recursive definition, whose termination Lean proves or rejects.
  # There is no limit of steps, so a statement about all arguments can hold.

  alias Leanfran.CLI.Models

  @root "LeanElixirModel"
  @max_cases 5000
  @max_rounds 8

  @comparisons ~w(< <= > >= == != === !==)a
  @environment ~w(__MODULE__ __DIR__ __ENV__ __CALLER__ __STACKTRACE__)a
  @kernel [div: 2, rem: 2, abs: 1, min: 2, max: 2, length: 1, hd: 1, tl: 1, elem: 2] ++
            [is_integer: 1, is_boolean: 1]
  @forms [+: 2, -: 2, *: 2, -: 1, and: 2, or: 2, not: 1, if: 2, case: 2, cond: 1, |>: 2] ++
           Enum.map(@comparisons, &{&1, 2})
  @bitwise [band: 2, bor: 2, bxor: 2, bnot: 1, bsl: 2, bsr: 2]
  @enum [reduce: 3, map: 2, filter: 2, sum: 1]
  @implicit_step "implicit range step in a..b; use explicit step a..b//1"
  @guards [+: 2, -: 2, *: 2, -: 1, and: 2, or: 2, not: 1, when: 2, length: 1] ++
            [is_integer: 1, is_boolean: 1] ++ Enum.map(@comparisons, &{&1, 2})

  @doc """
  Translates the functions of a scan, for the input and the output of the `translate` command.

  Next to the `functions` that the compiler reads, `errors` lists the functions without a translation.
  """
  @spec run(map()) :: map()
  def run(%{"root" => root, "scan" => %{"functions" => functions}} = payload) do
    modules =
      functions
      |> Enum.map(& &1["origin"]["file"])
      |> Enum.uniq()
      |> Enum.flat_map(&(root |> Path.join(&1) |> File.read!() |> Models.modules(&1)))
      |> Enum.group_by(& &1.name)
      |> Enum.map(&single/1)

    ids = MapSet.new(functions, & &1["id"])
    translated = Map.new(modules, &{&1.name, translate(&1, ids)})
    results = Enum.map(functions, &{&1, result(&1, modules, translated)})
    blocks = payload |> Map.get("blocks", %{}) |> Map.values() |> Enum.map(& &1["module"])

    project = %{
      "module" => "#{@root}.Project",
      "path" => "#{@root}/Project.lean",
      "text" => header(["LeanElixirLib.Elixir" | Enum.sort(blocks)]),
      "functions" => ids |> MapSet.to_list() |> Enum.sort(),
      "parts" => parts(translated)
    }

    aggregate = %{
      "module" => "LeanElixirModels",
      "path" => "LeanElixirModels.lean",
      "text" => "import #{@root}.Project\n"
    }

    %{
      "format" => 1,
      "modules" => if(functions == [], do: [], else: [project]),
      "aggregates" => if(functions == [], do: [], else: [aggregate]),
      "functions" => for({f, result} <- results, do: row(f, result)),
      "errors" =>
        for(
          {f, %{error: e}} when e != nil <- results,
          do: f["origin"] |> Map.merge(e) |> Map.put("id", f["id"])
        )
    }
  end

  defp header(imports) do
    Enum.map_join(imports, &"import #{&1}\n") <> "\nset_option linter.unusedVariables false\n\n"
  end

  defp result(%{"id" => id}, modules, translated) do
    with %{name: name} <- Enum.find(modules, fn m -> Enum.any?(m.models, &(&1.id == id)) end) do
      translated[name].functions[id]
    else
      nil -> %{error: %{"message" => "the source changed after the scan"}, dependencies: []}
    end
  end

  defp single({_, [module]}), do: module

  defp single({name, modules}) do
    models = Enum.flat_map(modules, & &1.models)
    %{hd(modules) | models: Enum.map(models, &%{&1 | error: "#{name} has two definitions"})}
  end

  defp row(f, result) do
    row = %{
      "id" => f["id"],
      "model" => "#{@root}.#{f["id"]}",
      "dependencies" => result.dependencies
    }

    case result do
      %{error: nil, csimp: spec} when spec != nil ->
        csimp = %{"label" => "refines", "spec" => spec, "extern" => "elixir:#{f["id"]}"}
        Map.put(row, "csimp", [csimp])

      %{error: nil} ->
        row

      %{error: error} ->
        Map.put(row, "error", Map.merge(f["origin"], error))
    end
  end

  defp parts(translated) do
    for {_, %{definitions: definitions}} <- Enum.sort(translated),
        %{users: [_ | _]} = d <- definitions,
        do: %{"text" => d.text, "functions" => d.users}
  end

  # One module. The process dictionary has the definitions, because the type of a private function is known
  # only after its translation, in the middle of the caller.

  defp translate(module, ids) do
    Process.put(__MODULE__, %{
      module: module,
      done: %{},
      order: [],
      active: [],
      uses: [],
      fresh: 0,
      cases: 0,
      self: nil,
      calls: [],
      parents: %{},
      dependent: false,
      probe: false
    })

    models = Enum.filter(module.models, &(&1.id in ids))
    results = for model <- models, do: {model, model(model)}
    %{done: done, order: order} = Process.delete(__MODULE__)
    names = names(module, done)

    needs =
      for {model, {:ok, key}} <- results, into: %{}, do: {model.id, needed([key], done, [])}

    functions =
      for {model, result} <- results, into: %{} do
        {model.id,
         Map.put(outcome(model, result), :dependencies, dependencies(module, model, ids))}
      end

    definitions =
      for key <- Enum.reverse(order), %{text: text} <- [done[key]] do
        users = for {id, keys} <- needs, key in keys, do: id
        %{text: rename(text, names), users: Enum.sort(users)}
      end

    %{functions: functions, definitions: definitions}
  end

  defp model(%{error: error, line: line, column: column}) when error != nil,
    do: {:error, {line, column, error}}

  defp model(%{contract: contract} = model) do
    key = {contract.name, length(contract.params), :model}

    case define(key) do
      %{error: {line, column, message}} ->
        {:error, {line || model.line, column || model.column, message}}

      _ ->
        {:ok, key}
    end
  end

  defp outcome(model, {:ok, _}) do
    %{refines: refines, requires: requires, params: params} = model.contract
    %{error: nil, csimp: if(requires == nil and params != [], do: refines)}
  end

  defp outcome(_, {:error, {line, column, message}}),
    do: %{error: %{"line" => line, "column" => column, "message" => message}, csimp: nil}

  defp needed([], _, seen), do: seen

  defp needed([key | rest], done, seen) do
    if key in seen,
      do: needed(rest, done, seen),
      else: needed(done[key].uses ++ rest, done, [key | seen])
  end

  defp dependencies(_, %{contract: nil}, _), do: []

  defp dependencies(module, model, ids) do
    reachable = Models.reachable(module, {model.name, length(model.contract.params)})
    names = Enum.map(reachable, &elem(&1, 0))

    for other <- module.models,
        other.id != model.id,
        other.id in ids,
        other.name in names,
        do: other.id
  end

  # The name of a private function has its types only if the module uses it with several types.
  defp names(module, done) do
    helpers =
      for {{name, arity, types} = key, %{text: _}} <- done,
          types != :model,
          do: {key, name, arity}

    for {{_, _, types} = key, name, arity} <- helpers, into: %{} do
      base = "#{@root}.#{module.name}.#{name}"
      base = if arities(module, name) == [arity], do: base, else: "#{base}'#{arity}"
      several? = Enum.count(helpers, &(elem(&1, 1) == name and elem(&1, 2) == arity)) > 1

      {token(key),
       if(several?, do: "#{base}'#{Enum.map_join(types, "_", &type_name/1)}", else: base)}
    end
  end

  defp arities(module, name), do: for({{^name, arity}, _} <- module.clauses, do: arity)

  defp type_name({:tuple, types}),
    do: "tuple#{length(types)}_#{Enum.map_join(types, "_", &type_name/1)}"

  defp type_name({:named, name}), do: String.replace(name, ".", "_")
  defp type_name({kind, t}), do: "#{kind}_#{type_name(t)}"
  defp type_name({kind, a, b}), do: "#{kind}_#{type_name(a)}_#{type_name(b)}"
  defp type_name(t), do: to_string(t)

  # A source cannot contain the control characters, because the translation escapes them.
  defp token(key),
    do: "\x01" <> Base.encode16(:erlang.term_to_binary(key, [:deterministic])) <> "\x02"

  defp rename(text, names),
    do: Regex.replace(~r/\x01[0-9A-F]*\x02/, text, &Map.fetch!(names, &1))

  defp state(key), do: Map.fetch!(Process.get(__MODULE__), key)

  defp update(changes),
    do: Process.put(__MODULE__, Map.merge(Process.get(__MODULE__), Map.new(changes)))

  defp fresh(prefix) do
    n = state(:fresh) + 1
    update(fresh: n)
    "#{prefix}#{n}"
  end

  # Definitions

  defp define(key) do
    cond do
      found = state(:done)[key] ->
        found

      active?(key) ->
        %{error: {nil, nil, "mutual recursion is not supported"}}

      true ->
        before = Process.get(__MODULE__)
        update(active: [key | before.active], self: nil, probe: false)

        result =
          try do
            definition(key)
          rescue
            # An error of the translation of one function leaves the others.
            e -> %{error: {nil, nil, "the translation failed: #{Exception.message(e)}"}}
          catch
            {:unsupported, line, column, message} -> %{error: {line, column, message}}
          end

        order = if result[:text], do: [key | state(:order)], else: state(:order)
        restore(before)
        update(done: Map.put(state(:done), key, result), order: order)

        result
    end
  end

  # Everything but the finished definitions.
  defp restore(before), do: update(Map.drop(before, [:done, :order]))

  # Recursion can change the types of the arguments.
  defp active?({name, arity, _}),
    do: Enum.any?(state(:active), &match?({^name, ^arity, _}, &1))

  defp definition({name, arity, types} = key) do
    module = state(:module)
    clauses = Map.get(module.clauses, {name, arity}, [])
    {clauses, heads} = Enum.split_with(clauses, & &1.body)
    if clauses == [], do: unsupported(nil, "expected a function #{name}/#{arity}")

    if types == :model and hd(clauses).kind != :def,
      do: unsupported(hd(clauses).node, "expected a public function #{name}/#{arity}")

    for clause <- clauses ++ heads,
        {:\\, _, _} = node <- clause.args,
        do: unsupported(node, "default arguments are not supported")

    unless "#{module.name}.#{name}" =~ ~r/\A[A-Za-z_][\w.]*[?!]?\z/,
      do: unsupported(hd(clauses).node, "expected a name in ASCII")

    contract =
      if types == :model,
        do: Enum.find(module.models, &(&1.name == name and &1.contract)).contract

    params =
      if contract,
        do: for({param, t} <- contract.params, do: {"v_#{param}", t}),
        else: Enum.zip(parameters(hd(clauses).args), types)

    occurrences =
      for {param, t} <- params,
          do: if(contract, do: value(from_lean(t, param), internal(t)), else: value(param, t))

    self = %{
      key: key,
      lean_name: if(contract, do: "#{@root}.#{module.name}.#{name}", else: token(key)),
      types:
        if(contract, do: Keyword.values(contract.params), else: Enum.map(types, fn _ -> nil end)),
      occurrences: occurrences,
      type: if(contract, do: internal(contract.returns), else: :any)
    }

    build = fn self, dependent ->
      update(
        fresh: 0,
        cases: 0,
        uses: [],
        calls: [],
        parents: %{},
        self: self,
        dependent: dependent
      )

      clauses |> Enum.map(&clause_row(&1, occurrences)) |> cases(failure("functionClause"))
    end

    body =
      cond do
        not Enum.any?(clauses, &Models.mentions?(&1, name)) ->
          build.(self, false)

        contract ->
          build.(self, true)

        true ->
          type = settle(:any, hd(clauses).node, &build.(%{self | type: &1}, true).type)
          body = build.(%{self | type: type}, true)
          %{body | type: join!(type, body.type, nil, "the result of #{name}/#{arity}")}
      end

    measure = measure(self, Enum.map(params, &elem(&1, 0)), hd(clauses).node)

    {body, result, lean} =
      if contract do
        type = join!(body.type, internal(contract.returns), nil, "the result of #{name}/#{arity}")
        body = %{body | type: type}
        convert = to_lean(contract.returns)

        result =
          if convert,
            do: strict([body], type, true, fn [x] -> apply_to(convert, x) end),
            else: body

        {result, type, model_type(contract.returns)}
      else
        known!(
          body.type,
          hd(clauses).node,
          "the type of the result of #{name}/#{arity} is not known"
        )

        {body, body.type, lean_type(body.type)}
      end

    binders =
      Enum.map(params, fn {p, t} ->
        "(#{p} : #{if contract, do: model_type(t), else: lean_type(t)})"
      end)

    lean_name = self.lean_name
    signature = Enum.join([lean_name | binders], " ")
    text = "def #{signature} : Elixir.M #{lean} :=\n  #{monadic(body)}\n#{measure}\n"

    text =
      if contract,
        do: text <> obligations(lean_name, contract, binders, Enum.map(params, &elem(&1, 0))),
        else: text

    %{text: text, type: result, uses: Enum.uniq(state(:uses))}
  end

  # The annotation of a recursive definition. Lean finds a recursion on the tail of a list without one, and
  # needs it for an integer that decreases. It rejects a definition that it cannot prove to terminate.
  defp measure(self, params, node) do
    calls = state(:calls)
    columns = Enum.zip([params, self.occurrences, self.types]) |> Enum.with_index()
    every? = fn i, test -> Enum.all?(calls, &test.(Enum.at(&1, i))) end

    lists =
      for {{param, occurrence, t}, i} <- columns,
          every?.(i, &descends?(&1, occurrence.code)),
          do: {param == occurrence.code, t}

    integer =
      Enum.find_value(columns, fn {{param, occurrence, t}, i} ->
        if t in [nil, :int, :nat] and occurrence.type == :int and
             every?.(i, &decreases?(&1, occurrence.code)),
           do: if(t == :nat, do: param, else: "#{param}.toNat")
      end)

    cond do
      calls == [] or Enum.any?(lists, &elem(&1, 0)) ->
        ""

      integer ->
        """
        termination_by #{integer}
        decreasing_by all_goals (simp_wf; (try simp only [decide_eq_true_eq] at *) <;> omega)
        """

      lists != [] ->
        {_, t} = hd(lists)

        unsupported(
          node,
          "recursion on #{inspect(t)} is not supported in a function with a model; " <>
            "call a private function that has the recursion"
        )

      true ->
        ""
    end
  end

  # Whether the term is a tail of the list, which a match gave.
  defp descends?(code, list) do
    case state(:parents) do
      %{^code => ^list} -> true
      %{^code => parent} -> descends?(parent, list)
      _ -> false
    end
  end

  defp decreases?(nil, _), do: false

  defp decreases?(code, variable) do
    with prefix = "(#{variable} - (",
         true <- String.starts_with?(code, prefix),
         {k, " : Int))"} <- code |> String.replace_prefix(prefix, "") |> Integer.parse() do
      k > 0
    else
      _ -> false
    end
  end

  # The type of a value that depends on its own type, as the result of a recursion and an accumulator.
  defp settle(type, node, fun, rounds \\ @max_rounds)

  defp settle(_, node, _, 0),
    do: unsupported(node, "the type of a recursive value is not known")

  defp settle(type, node, fun, rounds) do
    case join(type, probe(fn -> fun.(type) end)) do
      found when found in [nil, type] -> type
      found -> settle(found, node, fun, rounds - 1)
    end
  end

  # Finds a type. An alternative that needs a type that is not known yet has the type :any.
  defp probe(fun) do
    before = Process.get(__MODULE__)
    update(probe: true)

    try do
      fun.()
    catch
      {:unsupported, _, _, _} -> :any
    after
      restore(before)
    end
  end

  defp alternative(fun) do
    if state(:probe) do
      try do
        fun.()
      catch
        {:unsupported, _, _, _} -> value("_", :any, false)
      end
    else
      fun.()
    end
  end

  # Readable names for the parameters of a private function.
  defp parameters(args) do
    names =
      for {arg, i} <- Enum.with_index(args, 1) do
        case arg do
          {name, _, context} when is_atom(name) and is_atom(context) and name != :_ ->
            variable(name)

          _ ->
            "a#{i}"
        end
      end

    if Enum.uniq(names) == names, do: names, else: Enum.map(1..length(args)//1, &"a#{&1}")
  end

  defp variable(name) do
    if "#{name}" =~ ~r/\A[A-Za-z0-9_]+[?!]?\z/,
      do: "v_#{name}",
      else: "v_X" <> Base.encode16("#{name}")
  end

  defp obligations(name, contract, binders, params) do
    args = Enum.join(params, " ")
    call = "(#{Enum.join([name | params], " ")})"
    all = if binders == [], do: "", else: "∀ #{Enum.join(binders, " ")}, "
    pre = if contract.requires, do: "(#{spec(contract.requires, args)}) = true → ", else: ""

    refines =
      if contract.refines,
        do: [{"refines", "#{call} = Except.ok (#{spec(contract.refines, args)})"}],
        else: []

    ensures =
      for {label, post} <- contract.ensures,
          do: {label, "Elixir.Ensures #{call} (#{spec(post, args)})"}

    for {label, statement} <- refines ++ ensures, into: "" do
      "def #{name}.obligation.#{label} : Prop :=\n  #{all}#{pre}#{statement}\n\n"
    end
  end

  defp spec(name, ""), do: "_root_.#{name}"
  defp spec(name, args), do: "_root_.#{name} #{args}"

  # Types

  defp internal(t) when t in [:int, :bool, :string, :unit], do: t
  defp internal(:char), do: :string
  defp internal(t) when is_atom(t), do: :int
  defp internal({kind, t}) when kind in [:list, :array], do: {:list, internal(t)}
  defp internal({:option, t}), do: {:option, internal(t)}
  defp internal({:prod, a, b}), do: {:tuple, [internal(a), internal(b)]}
  defp internal({:except, e, a}), do: {:except, internal(e), internal(a)}
  defp internal({:named, name}), do: {:named, name}

  @names %{int: "Int", nat: "Nat", bool: "Bool", string: "String", char: "Char", unit: "Unit"}
         |> Map.merge(%{isize: "ISize", usize: "USize"})
         |> Map.merge(for n <- [8, 16, 32, 64], into: %{}, do: {:"int#{n}", "Int#{n}"})
         |> Map.merge(for n <- [8, 16, 32, 64], into: %{}, do: {:"uint#{n}", "UInt#{n}"})

  defp model_type({:list, t}), do: "(List #{model_type(t)})"
  defp model_type({:array, t}), do: "(Array #{model_type(t)})"
  defp model_type({:option, t}), do: "(Option #{model_type(t)})"
  defp model_type({:prod, a, b}), do: "(#{model_type(a)} × #{model_type(b)})"
  defp model_type({:except, e, a}), do: "(Except #{model_type(e)} #{model_type(a)})"
  defp model_type({:named, name}), do: "_root_.#{name}"
  defp model_type(t), do: Map.fetch!(@names, t)

  defp lean_type(:any), do: "_"
  defp lean_type(:atom), do: "String"
  defp lean_type({:list, t}), do: "(List #{lean_type(t)})"
  defp lean_type({:option, t}), do: "(Option #{lean_type(t)})"
  defp lean_type({:except, e, a}), do: "(Except #{lean_type(e)} #{lean_type(a)})"
  defp lean_type({:tuple, types}), do: "(#{Enum.map_join(types, " × ", &lean_type/1)})"
  defp lean_type(t), do: model_type(t)

  # The term of an argument, with integers for the integer types.
  defp from_lean(:nat, code), do: "(#{code} : Int)"

  defp from_lean(t, code) when t in [:uint8, :uint16, :uint32, :uint64, :usize],
    do: "(#{@names[t]}.toNat #{code} : Int)"

  defp from_lean(t, code) do
    case from_lean(t) do
      nil -> code
      f -> "(#{f} #{code})"
    end
  end

  defp from_lean(t) when t in [:int, :bool, :string, :unit], do: nil
  defp from_lean(:nat), do: "(fun (x : Nat) => (x : Int))"
  defp from_lean(:char), do: "String.singleton"
  defp from_lean({:named, _}), do: nil
  defp from_lean({:list, t}), do: lift("List.map", from_lean(t))

  defp from_lean({:array, t}) do
    if f = from_lean(t), do: "(fun x => List.map #{f} (Array.toList x))", else: "Array.toList"
  end

  defp from_lean({:option, t}), do: lift("Option.map", from_lean(t))
  defp from_lean({:prod, a, b}), do: lift("Prod.map", from_lean(a), from_lean(b), "id")
  defp from_lean({:except, e, a}), do: lift("Elixir.mapExcept", from_lean(e), from_lean(a), "id")

  defp from_lean(t) do
    if String.starts_with?("#{t}", "u"),
      do: "(fun x => (#{@names[t]}.toNat x : Int))",
      else: "#{@names[t]}.toInt"
  end

  # The function that checks a result and makes its Lean value, of the type `Elixir.M`.
  defp to_lean(t) when t in [:int, :bool, :string, :unit], do: nil
  defp to_lean({:named, _}), do: nil
  defp to_lean({:list, t}), do: lift("List.mapM", to_lean(t))

  defp to_lean({:array, t}) do
    if f = to_lean(t),
      do: "(fun x => List.toArray <$> List.mapM #{f} x)",
      else: "(fun x => Except.ok (List.toArray x))"
  end

  defp to_lean({:option, t}), do: lift("Elixir.optionM", to_lean(t))
  defp to_lean({:prod, a, b}), do: lift("Elixir.prodM", to_lean(a), to_lean(b), "Except.ok")
  defp to_lean({:except, e, a}), do: lift("Elixir.exceptM", to_lean(e), to_lean(a), "Except.ok")
  defp to_lean(t), do: "Elixir.#{t}"

  defp lift(_, nil), do: nil
  defp lift(map, f), do: "(#{map} #{f})"
  defp lift(_, nil, nil, _), do: nil
  defp lift(map, f, g, default), do: "(#{map} #{f || default} #{g || default})"

  defp apply_to(f, x), do: "(#{f} #{x})"

  defp join(t, t), do: t
  defp join(:any, t), do: t
  defp join(t, :any), do: t
  defp join({:list, a}, {:list, b}), do: wrap(:list, join(a, b))
  defp join({:option, a}, {:option, b}), do: wrap(:option, join(a, b))

  defp join({:except, e, a}, {:except, f, b}) do
    case {join(e, f), join(a, b)} do
      {e, a} when e == nil or a == nil -> nil
      {e, a} -> {:except, e, a}
    end
  end

  defp join({:tuple, a}, {:tuple, b}) when length(a) == length(b) do
    types = Enum.zip_with(a, b, &join/2)
    if nil in types, do: nil, else: {:tuple, types}
  end

  defp join(_, _), do: nil

  defp wrap(_, nil), do: nil
  defp wrap(kind, t), do: {kind, t}

  defp join!(a, b, node, what) do
    join(a, b) || unsupported(node, "#{what} has the types #{describe(a)} and #{describe(b)}")
  end

  defp describe(:any), do: "unknown"
  defp describe({:named, name}), do: name
  defp describe({:tuple, types}), do: "{#{Enum.map_join(types, ", ", &describe/1)}}"
  defp describe({kind, t}), do: "#{kind} of #{describe(t)}"
  defp describe({:except, e, a}), do: "{:error, #{describe(e)}} or {:ok, #{describe(a)}}"
  defp describe(t), do: to_string(t)

  defp known?(:any), do: false
  defp known?({:named, _}), do: true
  defp known?({:tuple, types}), do: Enum.all?(types, &known?/1)
  defp known?({_, t}), do: known?(t)
  defp known?({_, a, b}), do: known?(a) and known?(b)
  defp known?(_), do: true

  defp known!(t, node, message), do: unless(known?(t), do: unsupported(node, message))

  # Values

  defp value(code, type, pure \\ true, prop \\ nil),
    do: %{code: code, type: type, pure: pure, prop: prop}

  defp failure(kind), do: value("(Except.error Elixir.Exc.#{kind})", :any, false)

  defp monadic(%{pure: true, code: code}), do: "(Except.ok #{code})"
  defp monadic(%{code: code}), do: code

  # Evaluates the values from left to right and gives their terms to `fun`, whose term can fail if `fails`.
  defp strict(values, type, fails, fun) do
    {codes, binds} =
      Enum.map_reduce(values, [], fn
        %{pure: true, code: code}, binds ->
          {code, binds}

        %{code: code}, binds ->
          name = fresh("t")
          {name, ["let #{name} ← #{code}; " | binds]}
      end)

    result = value(fun.(codes), type, not fails)

    if binds == [],
      do: result,
      else: value("(do #{Enum.reverse(binds)}#{monadic(result)})", type, false)
  end

  # Alternatives, of which only one is evaluated.
  defp choose(values, node, fun) do
    type = Enum.reduce(values, :any, &join!(&2, &1.type, node, "an alternative"))

    if Enum.all?(values, & &1.pure),
      do: value(fun.(Enum.map(values, & &1.code)), type),
      else: value(fun.(Enum.map(values, &monadic/1)), type, false)
  end

  defp branch(%{code: "true"}, yes, _, _), do: yes
  defp branch(%{code: "false"}, _, no, _), do: no

  defp branch(condition, yes, no, node) do
    # The proof of termination needs the condition.
    name = if state(:dependent), do: "h : ", else: ""

    choice =
      &choose([yes, no], node, fn [yes, no] -> "(if #{name}#{&1} then #{yes} else #{no})" end)

    if condition.pure do
      choice.(condition.prop || condition.code)
    else
      name = fresh("t")
      choice = choice.(name)
      value("(do let #{name} ← #{condition.code}; #{monadic(choice)})", choice.type, false)
    end
  end

  # `rest` has the type of the whole term.
  defp bind(name, bound, rest) do
    if bound.pure do
      type = if known?(bound.type), do: " : #{lean_type(bound.type)}", else: ""
      %{rest | code: "(let #{name}#{type} := #{bound.code}; #{rest.code})", prop: nil}
    else
      value("(do let #{name} ← #{bound.code}; #{monadic(rest)})", rest.type, false)
    end
  end

  # Statements

  defp body(node, env), do: node |> sequence() |> block(env)

  defp sequence({:__block__, _, nodes}), do: nodes
  defp sequence(node), do: [node]

  defp block([], _), do: unsupported(nil, "an empty body returns nil, which has no Lean type")

  defp block([{:=, _, [pattern, right]} = node | rest], env) do
    continue = fn env, bound -> if rest == [], do: bound, else: block(rest, env) end

    case pattern do
      {name, _, context}
      when is_atom(name) and is_atom(context) and name != :_ and name not in @environment ->
        right = expr(right, env)
        name_in_lean = fresh(variable(name) <> "'")
        bound = value(name_in_lean, right.type)
        bind(name_in_lean, right, continue.(Map.put(env, name, bound), bound))

      _ ->
        scrutinee(right, env, fn occurrence ->
          row = %{
            tests: [{occurrence, pattern}],
            env: env,
            bound: %{},
            conditions: [],
            guard: nil,
            node: node,
            body: &continue.(&1, whole(occurrence))
          }

          cases([row], failure("noMatch"))
        end)
    end
  end

  defp block([node], env), do: expr(node, env)

  defp block([node | rest], env) do
    dropped = expr(node, env)
    rest = block(rest, env)
    if dropped.pure, do: rest, else: bind("_", dropped, rest)
  end

  # Gives `fun` an occurrence of the value: a value without evaluation, or the occurrences of a tuple.
  defp scrutinee(node, env, fun) do
    tagged? = match?({tag, _} when tag in [:some, :ok, :error], node)

    if items = not tagged? && tuple_items(node) do
      scrutinees(items, env, [], &fun.({:tuple, &1}))
    else
      bound = expr(node, env)

      if bound.pure and bound.code =~ ~r/\A[A-Za-z0-9_'?!.]+\z/ do
        fun.(bound)
      else
        name = fresh("t")
        bind(name, bound, fun.(value(name, bound.type)))
      end
    end
  end

  defp scrutinees([], _, seen, fun), do: fun.(Enum.reverse(seen))

  defp scrutinees([item | rest], env, seen, fun),
    do: scrutinee(item, env, &scrutinees(rest, env, [&1 | seen], fun))

  defp tuple_items({a, b}), do: [a, b]
  defp tuple_items({:{}, _, [_, _, _ | _] = items}), do: items
  defp tuple_items(_), do: nil

  defp whole({:tuple, items}) do
    items = Enum.map(items, &whole/1)
    value("(#{Enum.map_join(items, ", ", & &1.code)})", {:tuple, Enum.map(items, & &1.type)})
  end

  defp whole(value), do: value

  # Patterns

  defp clause_row(clause, occurrences) do
    unless match?([do: _], clause.body),
      do: unsupported(clause.node, "rescue, catch, else and after are not supported")

    [do: body] = clause.body

    %{
      tests: Enum.zip(occurrences, clause.args),
      env: %{{:clause} => clause.index},
      bound: %{},
      conditions: [],
      guard: clause.guard,
      node: clause.node,
      body: &body(body, &1)
    }
  end

  # The first row whose tests and guard succeed gives the result. Each test of a value appears once on a path,
  # so no path has an alternative that cannot happen.
  defp cases([], failure), do: failure

  defp cases([row | rest], failure) do
    count = state(:cases) + 1
    update(cases: count)
    if count > @max_cases, do: unsupported(row.node, "the clauses have too many cases")

    case simplify(row) do
      %{tests: []} = row ->
        env = Map.merge(row.env, row.bound)
        guard = if row.guard, do: [guard(row.guard, env)], else: []

        case Enum.reverse(row.conditions) ++ guard do
          [] ->
            alternative(fn -> row.body.(env) end)

          conditions ->
            condition = Enum.reduce(conditions, &both(&2, &1))
            yes = alternative(fn -> row.body.(env) end)
            branch(condition, yes, cases(rest, failure), row.node)
        end

      %{tests: [{occurrence, test} | _]} = row ->
        split(occurrence, test, [row | Enum.map(rest, &simplify/1)], failure, row.node)
    end
  end

  defp split(occurrence, %{literal: code} = test, rows, failure, node) do
    yes = rows |> Enum.flat_map(&select(&1, occurrence, test, [])) |> cases(failure)

    no =
      rows
      |> Enum.reject(&({occurrence.code, test} in tests(&1)))
      |> cases(failure)

    condition = "#{occurrence.code} = #{code}"
    branch(value("(decide (#{condition}))", :bool, true, condition), yes, no, node)
  end

  defp split(occurrence, _, rows, failure, node) do
    {arms, values} =
      for {constructor, lean, types} <- constructors(occurrence.type) do
        parts = Enum.map(types, &value(fresh("p"), &1))

        if constructor == :cons,
          do: update(parents: Map.put(state(:parents), List.last(parts).code, occurrence.code))

        rows = Enum.flat_map(rows, &select(&1, occurrence, constructor, parts))
        {fill(lean, parts), cases(rows, failure)}
      end
      |> Enum.unzip()

    choose(values, node, fn codes ->
      arms = Enum.zip_with(arms, codes, &" | #{&1} => #{&2}")
      "(match #{occurrence.code} with#{arms})"
    end)
  end

  defp fill(lean, parts),
    do: Enum.reduce(parts, lean, &String.replace(&2, "%", &1.code, global: false))

  defp constructors({:list, t}), do: [{nil, "[]", []}, {:cons, "% :: %", [t, {:list, t}]}]
  defp constructors({:option, t}), do: [{:none, "Option.none", []}, {:some, "Option.some %", [t]}]

  defp constructors({:except, e, a}),
    do: [{:error, "Except.error %", [e]}, {:ok, "Except.ok %", [a]}]

  defp constructors(:bool), do: [{true, "true", []}, {false, "false", []}]

  defp constructor(name, patterns), do: %{constructor: name, patterns: patterns}

  defp tests(row) do
    for {occurrence, test} <- row.tests, do: {occurrence.code, test}
  end

  # The row after the value has the result `known` of a test, or nothing if the row cannot match it.
  defp select(row, occurrence, known, parts) do
    row.tests
    |> Enum.reduce_while([], fn {other, test} = kept, tests ->
      cond do
        other.code != occurrence.code ->
          {:cont, [kept | tests]}

        test == known ->
          {:cont, tests}

        test[:constructor] == known and is_map_key(test, :constructor) ->
          {:cont, Enum.reverse(Enum.zip(parts, test.patterns)) ++ tests}

        true ->
          {:halt, nil}
      end
    end)
    |> case do
      nil -> []
      tests -> [%{row | tests: Enum.reverse(tests)}]
    end
  end

  # Leaves only the tests that can fail, as maps, which no syntax tree contains.
  defp simplify(row) do
    {tests, row} = Enum.flat_map_reduce(row.tests, row, &test/2)
    %{row | tests: tests}
  end

  defp test({_, %{}} = test, row), do: {[test], row}

  defp test({_, {:_, _, context}}, row) when is_atom(context), do: {[], row}

  defp test({occurrence, {:=, _, [left, right]}}, row) do
    {first, row} = test({occurrence, left}, row)
    {second, row} = test({occurrence, right}, row)
    {first ++ second, row}
  end

  defp test({occurrence, {:^, _, [{name, _, context} = node]}}, row) when is_atom(context),
    do: {[], condition(row, occurrence, lookup(name, row.env, node), node)}

  defp test({occurrence, {:@, _, _} = node}, row),
    do: test({occurrence, attribute(node, row.env)}, row)

  defp test({occurrence, {name, _, context} = node}, row)
       when name in @environment and is_atom(context),
       do: mismatch(node, whole(occurrence), row)

  defp test({occurrence, {name, _, context} = node}, row)
       when is_atom(name) and is_atom(context) do
    case row.bound do
      %{^name => bound} -> {[], condition(row, occurrence, bound, node)}
      bound -> {[], %{row | bound: Map.put(bound, name, whole(occurrence))}}
    end
  end

  defp test({{:tuple, items}, pattern}, row) do
    patterns = tuple_items(pattern)

    if patterns && length(patterns) == length(items),
      do: Enum.zip(items, patterns) |> Enum.flat_map_reduce(row, &test/2),
      else: mismatch(pattern, whole({:tuple, items}), row)
  end

  defp test({%{type: {:tuple, types}} = occurrence, pattern}, row) do
    patterns = tuple_items(pattern)

    if patterns && length(patterns) == length(types) do
      last = length(types) - 1

      items =
        for {t, i} <- Enum.with_index(types) do
          path = String.duplicate(".2", i) <> if(i == last, do: "", else: ".1")
          value(occurrence.code <> path, t)
        end

      Enum.zip(items, patterns) |> Enum.flat_map_reduce(row, &test/2)
    else
      mismatch(pattern, occurrence, row)
    end
  end

  defp test({%{type: type} = occurrence, pattern}, row) do
    test =
      case {type, pattern} do
        {{:list, _}, []} ->
          constructor(nil, [])

        {{:list, _}, [{:|, _, [head, tail]}]} ->
          constructor(:cons, [head, tail])

        {{:list, _}, [head | tail]} ->
          constructor(:cons, [head, tail])

        {{:option, _}, :none} ->
          constructor(:none, [])

        {{:option, _}, {:some, x}} ->
          constructor(:some, [x])

        {{:except, _, _}, {tag, x}} when tag in [:ok, :error] ->
          constructor(tag, [x])

        {:bool, x} when is_boolean(x) ->
          constructor(x, [])

        {:int, {:-, _, [x]}} when is_integer(x) ->
          %{literal: integer(-x)}

        {:int, x} when is_integer(x) ->
          %{literal: integer(x)}

        {:string, x} when is_binary(x) ->
          %{literal: string(x, row.node)}

        {:atom, x} when is_atom(x) and x not in [nil, true, false, :none, :unit] ->
          %{literal: string("#{x}", nil)}

        {:unit, :unit} ->
          nil

        _ ->
          mismatch(pattern, occurrence, row)
      end

    {if(test, do: [{occurrence, test}], else: []), row}
  end

  @spec mismatch(Macro.t(), map(), map()) :: no_return()
  defp mismatch(pattern, occurrence, row) do
    node = if is_tuple(pattern) and tuple_size(pattern) == 3, do: pattern, else: row.node

    unsupported(
      node,
      "unsupported pattern #{source(pattern)} for a value of type #{describe(occurrence.type)}"
    )
  end

  defp condition(row, occurrence, other, node) do
    %{row | conditions: [equal(whole(occurrence), other, node) | row.conditions]}
  end

  defp both(%{code: "true"}, b), do: b
  defp both(a, %{code: "true"}), do: a

  defp both(a, b) do
    prop = if a.prop && b.prop, do: "(#{a.prop}) ∧ (#{b.prop})"
    value("(#{a.code} && #{b.code})", :bool, true, prop)
  end

  # Expressions

  defp guard(node, env) do
    allowed!(node)
    guard_value(node, env)
  end

  defp guard_value({:when, _, [left, right]}, env) do
    {left, right} = {guard_value(left, env), guard_value(right, env)}
    either(left, right)
  end

  defp guard_value(node, env), do: boolean(node, env)

  defp either(a, b) do
    prop = if a.prop && b.prop, do: "(#{a.prop}) ∨ (#{b.prop})"
    value("(#{a.code} || #{b.code})", :bool, true, prop)
  end

  # An operation that raises makes a guard false, so a guard has only operations that cannot raise.
  defp allowed!(node) do
    Macro.prewalk(node, fn
      {name, _, args} = node when is_atom(name) and is_list(args) ->
        if {name, length(args)} not in @guards and name not in [:@, :{}],
          do: unsupported(node, "unsupported guard #{source(node)}")

        if name == :@, do: nil, else: node

      {{:., _, _}, _, _} = node ->
        unsupported(node, "unsupported guard #{source(node)}")

      node ->
        node
    end)
  end

  defp boolean(node, env) do
    result = expr(node, env)

    if result.type != :bool,
      do:
        unsupported(
          node,
          "expected a boolean, got #{source(node)} of type #{describe(result.type)}"
        )

    result
  end

  defp expr(x, _) when is_integer(x), do: value(integer(x), :int)
  defp expr(x, _) when is_boolean(x), do: value("#{x}", :bool)
  defp expr(:unit, _), do: value("()", :unit)
  defp expr(:none, _), do: value("Option.none", {:option, :any})
  defp expr(nil, _), do: unsupported(nil, "nil has no Lean type")
  defp expr(x, _) when is_atom(x), do: value(string("#{x}", nil), :atom)
  defp expr(x, _) when is_binary(x), do: value(string(x, nil), :string)

  defp expr(x, _) when is_float(x),
    do: unsupported(nil, "floating-point numbers are not supported")

  defp expr([], _), do: value("[]", {:list, :any})

  defp expr(list, env) when is_list(list) do
    {items, tail} =
      case List.last(list) do
        {:|, _, [last, tail]} -> {Enum.drop(list, -1) ++ [last], tail}
        _ -> {list, []}
      end

    values = Enum.map(items ++ [tail], &expr(&1, env))
    {items, [tail]} = Enum.split(values, -1)
    item = Enum.reduce(items, :any, &join!(&2, &1.type, nil, "an element of a list"))
    type = join!({:list, item}, tail.type, nil, "a list")

    strict(values, type, false, fn codes ->
      if tail.code == "[]",
        do: "[#{codes |> Enum.drop(-1) |> Enum.join(", ")}]",
        else: "(#{Enum.join(codes, " :: ")})"
    end)
  end

  defp expr({:some, x}, env), do: constructor("Option.some", x, env, &{:option, &1})
  defp expr({:ok, x}, env), do: constructor("Except.ok", x, env, &{:except, :any, &1})
  defp expr({:error, x}, env), do: constructor("Except.error", x, env, &{:except, &1, :any})
  defp expr({a, b}, env), do: tuple([a, b], env)
  defp expr({:{}, _, [_, _, _ | _] = items}, env), do: tuple(items, env)

  defp expr({name, _, context} = node, env) when is_atom(name) and is_atom(context),
    do: lookup(name, env, node)

  defp expr({:@, _, _} = node, env), do: node |> attribute(env) |> expr(env)

  defp expr({:__block__, _, nodes} = node, env) do
    if Enum.any?(nodes, &match?({:=, _, _}, &1)),
      do: unsupported(node, "a match inside an expression is not supported")

    block(nodes, env)
  end

  defp expr({:=, _, _} = node, _),
    do: unsupported(node, "a match inside an expression is not supported")

  defp expr({:.., _, [_, _]} = node, _), do: unsupported(node, @implicit_step)

  defp expr({:..//, _, [_, _, _]} = node, _),
    do: unsupported(node, "a range is supported only as the first argument of a function of Enum")

  defp expr({name, _, args} = node, env) when is_atom(name) and is_list(args) do
    key = {name, length(args)}
    module = state(:module)
    known? = key in @forms or key in @kernel or (module.bitwise and key in @bitwise)

    cond do
      known? and is_map_key(module.clauses, key) ->
        unsupported(node, "the module defines #{name}/#{length(args)} again")

      key in @forms ->
        form(name, args, node, env)

      known? ->
        operation(name, args, node, env)

      is_map_key(module.clauses, key) ->
        call(key, args, node, env)

      true ->
        unsupported(node, "unsupported expression #{source(node)}")
    end
  end

  defp expr({{:., _, [{:__aliases__, _, [module]}, name]}, _, args} = node, env) do
    key = {name, length(args)}

    cond do
      module == :Integer and key == {:floor_div, 2} -> operation(:floorDiv, args, node, env)
      module == :Integer and key == {:mod, 2} -> operation(:mod, args, node, env)
      module == :Kernel and key in @kernel -> operation(name, args, node, env)
      module == :Bitwise and key in @bitwise -> operation(name, args, node, env)
      module == :Enum and key in @enum -> enum(name, args, node, env)
      true -> unsupported(node, "unsupported call #{source(node)}")
    end
  end

  defp expr(node, _), do: unsupported(node, "unsupported expression #{source(node)}")

  # Functions over lists and ranges

  defp enum(:sum, [xs], _, env) do
    xs = enumerable(xs, env)
    if xs.type != {:list, :int}, do: elements!(xs, "integers")
    strict([xs], :int, false, fn [xs] -> "(List.sum #{xs})" end)
  end

  defp enum(name, [xs, fun], node, env) when name in [:map, :filter] do
    {:list, item} = (xs = enumerable(xs, env)).type
    {[x], body} = lambda(fun, [item], node, env)

    if name == :filter and body.type not in [:bool, :any],
      do: unsupported(node, "expected a boolean, got a value of type #{describe(body.type)}")

    type = if name == :map, do: {:list, body.type}, else: xs.type
    apply = "List.#{name}#{unless body.pure, do: "M"} (fun #{binder(x)} => #{body.code})"
    strict([xs], type, not body.pure, fn [xs] -> "(#{apply} #{xs})" end)
  end

  defp enum(:reduce, [xs, first, fun], node, env) do
    {:list, item} = (xs = enumerable(xs, env)).type
    first = expr(first, env)
    type = settle(first.type, node, &elem(lambda(fun, [item, &1], node, env), 1).type)
    {[x, acc], body} = lambda(fun, [item, type], node, env)
    join!(type, body.type, node, "the accumulator")

    apply =
      "List.foldl#{unless body.pure, do: "M"} (fun #{binder(acc)} #{binder(x)} => #{body.code})"

    strict([xs, first], type, not body.pure, fn [xs, first] -> "(#{apply} #{first} #{xs})" end)
  end

  defp binder(x), do: "(#{x.code} : #{lean_type(x.type)})"

  defp enumerable({:..//, _, [_, _, step]} = node, env) do
    if is_map_key(state(:module).clauses, {:..//, 3}),
      do: unsupported(node, "the module defines ..///3 again")

    if step == 0, do: unsupported(node, "the step of a range cannot be 0")
    {_, _, args} = node
    range = &"(Elixir.rangeStep #{Enum.join(&1, " ")})"
    strict(integers(args, node, env), {:list, :int}, true, range)
  end

  defp enumerable(node, env) do
    xs = expr(node, env)

    unless match?({:list, _}, xs.type),
      do:
        unsupported(
          node,
          "expected a list or a range, got #{source(node)} of type #{describe(xs.type)}"
        )

    known!(xs.type, node, "the type of the elements of #{source(node)} is not known")
    xs
  end

  @spec elements!(map(), String.t()) :: no_return()
  defp elements!(xs, what),
    do: unsupported(nil, "expected a list of #{what}, got #{describe(xs.type)}")

  # The parameters and the body of an anonymous function for arguments of the types.
  defp lambda(fun, types, node, env) do
    arguments = Enum.map(types, &value(fresh("x"), &1))

    rows =
      for {args, guard, body} <- function(fun, node) do
        if length(args) != length(types),
          do: unsupported(node, "expected a function of #{length(types)} arguments")

        %{
          tests: Enum.zip(arguments, args),
          env: env,
          bound: %{},
          conditions: [],
          guard: guard,
          node: node,
          body: &body(body, &1)
        }
      end

    {arguments, cases(rows, failure("functionClause"))}
  end

  defp function({:fn, _, clauses}, _) do
    for {:->, _, [head, body]} <- clauses do
      case head do
        [{:when, _, args}] ->
          {args, [guard]} = Enum.split(args, -1)
          {args, guard, body}

        args ->
          {args, nil, body}
      end
    end
  end

  defp function({:&, _, [{:/, _, [{name, meta, context}, arity]}]}, _)
       when is_integer(arity) and (is_atom(context) or context == []) do
    args = for i <- 1..arity//1, do: placeholder(i, meta)
    [{args, nil, {name, meta, args}}]
  end

  defp function({:&, meta, [body]}, _) when not is_integer(body) do
    {body, arity} =
      Macro.prewalk(body, 0, fn
        {:&, meta, [i]}, arity when is_integer(i) -> {placeholder(i, meta), max(i, arity)}
        node, arity -> {node, arity}
      end)

    [{for(i <- 1..arity//1, do: placeholder(i, meta)), nil, body}]
  end

  defp function(_, node),
    do: unsupported(node, "expected an anonymous function or a capture in #{source(node)}")

  # No variable of a source has this name.
  defp placeholder(i, meta), do: {:"&#{i}", meta, nil}

  defp constructor(lean, x, env, type) do
    x = expr(x, env)
    strict([x], type.(x.type), false, fn [x] -> "(#{lean} #{x})" end)
  end

  defp tuple(items, env) do
    values = Enum.map(items, &expr(&1, env))
    strict(values, {:tuple, Enum.map(values, & &1.type)}, false, &"(#{Enum.join(&1, ", ")})")
  end

  defp lookup(name, env, node),
    do: env[name] || unsupported(node, "unknown variable #{name}")

  defp attribute({:@, _, [{name, _, context}]} = node, env) when is_atom(context) do
    case Models.attribute(state(:module), name, env[{:clause}]) do
      %{node: {:@, _, [{_, _, [literal]}]}} -> literal
      nil -> unsupported(node, "the attribute @#{name} has no literal value before the function")
    end
  end

  defp attribute(node, _), do: unsupported(node, "unsupported expression #{source(node)}")

  defp form(:|>, [left, right], node, env) do
    case right do
      {name, meta, args} when is_list(args) and name not in [:__block__, :{}, :%{}, :fn, :&] ->
        expr({name, meta, [left | args]}, env)

      _ ->
        unsupported(node, "unsupported pipe into #{source(right)}")
    end
  end

  defp form(:if, [condition, branches], node, env) do
    case branches do
      [do: yes, else: no] ->
        condition = boolean(condition, env)
        yes = alternative(fn -> body(yes, env) end)
        branch(condition, yes, alternative(fn -> body(no, env) end), node)

      _ ->
        unsupported(node, "an if needs an else, because its value is nil without one")
    end
  end

  defp form(:cond, [[do: clauses]], node, env) do
    {clauses, last} = Enum.split(clauses, -1)

    case last do
      [{:->, _, [[true], last]}] ->
        last = alternative(fn -> body(last, env) end)

        List.foldr(clauses, last, fn {:->, _, [[condition], yes]}, no ->
          yes = alternative(fn -> body(yes, env) end)
          branch(boolean(condition, env), yes, no, node)
        end)

      _ ->
        unsupported(node, "a cond needs `true ->` as its last clause")
    end
  end

  defp form(:case, [subject, [do: clauses]], node, env) do
    scrutinee(subject, env, fn occurrence ->
      rows =
        for {:->, _, [[head], body]} <- clauses do
          {pattern, guard} =
            case head do
              {:when, _, [pattern, guard]} -> {pattern, guard}
              pattern -> {pattern, nil}
            end

          %{
            tests: [{occurrence, pattern}],
            env: env,
            bound: %{},
            conditions: [],
            guard: guard,
            node: node,
            body: &body(body, &1)
          }
        end

      cases(rows, failure("caseClause"))
    end)
  end

  defp form(name, [left, right], node, env) when name in [:and, :or] do
    {left, right} = {boolean(left, env), boolean(right, env)}

    cond do
      left.pure and right.pure and name == :and -> both(left, right)
      left.pure and right.pure -> either(left, right)
      name == :and -> branch(left, right, value("false", :bool), node)
      true -> branch(left, value("true", :bool), right, node)
    end
  end

  defp form(:not, [x], _, env) do
    x = boolean(x, env)

    if x.pure,
      do: value("(!#{x.code})", :bool, true, if(x.prop, do: "¬(#{x.prop})")),
      else: strict([x], :bool, false, fn [x] -> "(!#{x})" end)
  end

  defp form(:-, [x], _, env) when is_integer(x), do: expr(-x, env)

  defp form(:-, [x], node, env),
    do: strict(integers([x], node, env), :int, false, fn [x] -> "(-#{x})" end)

  defp form(name, args, node, env) when name in [:+, :-, :*],
    do: strict(integers(args, node, env), :int, false, &"(#{Enum.join(&1, " #{name} ")})")

  defp form(name, [left, right], node, env) when name in @comparisons do
    {left, right} = {expr(left, env), expr(right, env)}
    compare(name, left, right, node)
  end

  defp form(_, _, node, _), do: unsupported(node, "unsupported expression #{source(node)}")

  defp equal(left, right, node), do: compare(:==, left, right, node)

  defp compare(name, left, right, node) do
    type = join!(left.type, right.type, node, "a comparison")
    known!(type, node, "the type of a comparison is not known")
    equality? = name in [:==, :!=, :===, :!==]

    unless (equality? and equatable?(type)) or type in [:int, :string, :bool],
      do: unsupported(node, "unsupported comparison of values of type #{describe(type)}")

    relation = %{<=: "≤", >=: "≥", ==: "=", ===: "=", !=: "≠", !==: "≠"}[name] || to_string(name)

    prop = fn [a, b] -> "#{a} #{relation} #{b}" end
    result = strict([left, right], :bool, false, &"(decide (#{prop.(&1)}))")
    if result.pure, do: %{result | prop: prop.([left.code, right.code])}, else: result
  end

  # Lean decides the equality of these types.
  defp equatable?({:named, _}), do: false
  defp equatable?({:except, _, _}), do: false
  defp equatable?({:tuple, types}), do: Enum.all?(types, &equatable?/1)
  defp equatable?({_, t}), do: equatable?(t)
  defp equatable?(_), do: true

  defp integers(args, node, env) do
    values = Enum.map(args, &expr(&1, env))

    for %{type: type} <- values, type != :int do
      unsupported(node, "expected integers in #{source(node)}, got #{describe(type)}")
    end

    values
  end

  defp operation(name, [x], node, env) when name in [:is_integer, :is_boolean] do
    x = expr(x, env)
    known!(x.type, node, "the type of #{source(node)} is not known")

    # The type can be another name of Int or Bool.
    if match?({:named, _}, x.type),
      do: unsupported(node, "unsupported expression #{source(node)}")

    expected = if name == :is_integer, do: :int, else: :bool
    strict([x], :bool, false, fn _ -> "#{x.type == expected}" end)
  end

  defp operation(name, [xs], node, env) when name in [:length, :hd, :tl] do
    xs = expr(xs, env)

    case {name, xs.type} do
      {:length, {:list, _}} ->
        strict([xs], :int, false, fn [xs] -> "(List.length #{xs} : Int)" end)

      {:hd, {:list, t}} ->
        strict([xs], t, true, fn [xs] -> "(Elixir.hd #{xs})" end)

      {:tl, {:list, _}} ->
        strict([xs], xs.type, true, fn [xs] -> "(Elixir.tl #{xs})" end)

      {_, type} ->
        unsupported(node, "expected a list in #{source(node)}, got #{describe(type)}")
    end
  end

  defp operation(:elem, [tuple, i], node, env) do
    tuple = expr(tuple, env)

    with {:tuple, types} when is_integer(i) and i >= 0 and i < length(types) <- tuple.type do
      path = String.duplicate(".2", i) <> if(i == length(types) - 1, do: "", else: ".1")
      strict([tuple], Enum.at(types, i), false, fn [tuple] -> tuple <> path end)
    else
      _ -> unsupported(node, "expected a tuple and a literal index in #{source(node)}")
    end
  end

  defp operation(:abs, args, node, env),
    do: strict(integers(args, node, env), :int, false, fn [x] -> "(Int.natAbs #{x} : Int)" end)

  defp operation(name, args, node, env) when name in [:min, :max],
    do: strict(integers(args, node, env), :int, false, &"(#{name} #{Enum.join(&1, " ")})")

  defp operation(name, args, node, env) do
    fails = name in [:div, :rem, :floorDiv, :mod, :bsl, :bsr]
    strict(integers(args, node, env), :int, fails, &"(Elixir.#{name} #{Enum.join(&1, " ")})")
  end

  defp call({name, arity} = key, args, node, env) do
    values = Enum.map(args, &expr(&1, env))

    case state(:self) do
      %{key: {^name, ^arity, _}} = self -> recursion(self, values, key, node)
      _ -> call_other(key, values, node)
    end
  end

  # A call of the function to itself.
  defp recursion(self, values, {name, arity}, node) do
    for {value, occurrence} <- Enum.zip(values, self.occurrences),
        join(value.type, occurrence.type) != occurrence.type do
      unsupported(
        node,
        "recursion of #{name}/#{arity} with arguments of other types is not supported"
      )
    end

    update(calls: [Enum.map(values, &if(&1.pure, do: &1.code)) | state(:calls)])

    # The proof of termination cannot see through a bind, so a condition checks a natural number.
    result =
      strict(values, self.type, true, fn codes ->
        columns = Enum.zip(codes, self.types)

        args =
          for {code, t} <- columns do
            convert = t && to_lean(t)

            cond do
              t == :nat -> value("(Int.toNat #{code})", :any)
              convert -> value(apply_to(convert, code), :any, false)
              true -> value(code, :any)
            end
          end

        call = strict(args, :any, true, &"(#{Enum.join([self.lean_name | &1], " ")})").code

        List.foldr(for({code, :nat} <- columns, do: code), call, fn code, call ->
          "(if h : (0 : Int) ≤ #{code} then #{call} else #{failure("range").code})"
        end)
      end)

    returns = if match?({_, _, :model}, self.key), do: model_of({name, arity}).contract.returns

    if returns && from_lean(returns),
      do: strict([result], self.type, false, fn [x] -> from_lean(returns, x) end),
      else: result
  end

  defp model_of({name, arity}) do
    Enum.find(
      state(:module).models,
      &((&1.name == name and &1.contract) && length(&1.contract.params) == arity)
    )
  end

  defp call_other({name, arity} = key, values, node) do
    model = model_of(key)

    if model do
      if model.error, do: unsupported(node, unextracted(model))
      callee = defined({name, arity, :model}, key, node)

      converts =
        for {{_, t}, value} <- Enum.zip(model.contract.params, values) do
          join!(value.type, internal(t), node, "an argument of #{name}/#{arity}")
          to_lean(t)
        end

      result =
        strict(values, callee.type, true, fn codes ->
          checked =
            for {code, convert} <- Enum.zip(codes, converts),
                do:
                  if(convert,
                    do: value("(#{convert} #{code})", :any, false),
                    else: value(code, :any)
                  )

          strict(checked, :any, true, &"(#{Enum.join([lean_name(model) | &1], " ")})").code
        end)

      returns = model.contract.returns

      if from_lean(returns),
        do: strict([result], callee.type, false, fn [x] -> from_lean(returns, x) end),
        else: result
    else
      types = Enum.map(values, & &1.type)

      Enum.each(
        types,
        &known!(&1, node, "the type of an argument of #{name}/#{arity} is not known")
      )

      callee = defined({name, arity, types}, key, node)
      token = token({name, arity, types})
      strict(values, callee.type, true, &"(#{Enum.join([token | &1], " ")})")
    end
  end

  # The row of the other function has the reason.
  defp unextracted(model), do: "calls #{model.id}, which is unextracted"

  defp lean_name(model), do: "#{@root}.#{model.id}"

  defp defined(key, {name, arity}, node) do
    # A model in the middle of its translation reaches itself through this call.
    other_model? = elem(key, 2) == :model and key not in state(:active)

    case define(key) do
      %{error: _} when other_model? ->
        unsupported(node, unextracted(model_of({name, arity})))

      %{error: {_, _, message}} ->
        unsupported(node, "calls #{name}/#{arity}: #{message}")

      callee ->
        update(uses: [key | state(:uses)])
        callee
    end
  end

  # Literals

  defp integer(x) when x < 0, do: "(#{x} : Int)"
  defp integer(x), do: "(#{x} : Int)"

  defp string(text, node) do
    unless String.valid?(text), do: unsupported(node, "expected a string of UTF-8")

    escaped =
      for <<c::utf8 <- text>>, into: "" do
        cond do
          c in [?", ?\\] -> <<?\\, c>>
          c < 0x20 or c == 0x7F -> "\\x" <> String.pad_leading(Integer.to_string(c, 16), 2, "0")
          true -> <<c::utf8>>
        end
      end

    "\"#{escaped}\""
  end

  defp source(node) do
    text = node |> Macro.to_string() |> String.split("\n") |> hd()
    if String.length(text) > 60, do: String.slice(text, 0, 57) <> "...", else: text
  end

  @spec unsupported(Macro.t() | nil, String.t()) :: no_return()
  # A remote call has the position of its dot.
  defp unsupported({{:., _, [{_, _, _} = module | _]}, _, _}, message),
    do: unsupported(module, message)

  defp unsupported({_, meta, _}, message) when is_list(meta),
    do: throw({:unsupported, meta[:line], meta[:column], message})

  defp unsupported(_, message), do: throw({:unsupported, nil, nil, message})
end
