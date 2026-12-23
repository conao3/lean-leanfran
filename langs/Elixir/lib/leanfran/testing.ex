defmodule Leanfran.Testing do
  @moduledoc """
  Compares functions that have a `Leanfran.Verify` model with their Lean definitions for random inputs.

      test "the models" do
        assert Leanfran.Testing.check_models(MyApp.Range)
      end

  Each function prints its first counterexample to the standard error, made smaller, and the others still
  run. The tests call the Lean body of a definition, even where the function replaces it.

  The options are:

    * `:runs`: the number of inputs that satisfy `requires`, by default `LEANFRAN_RUNS` or 200;
    * `:seed`: a number from 0 to 2^64 - 1, by default `LEANFRAN_SEED` or 1. The same seed gives the same
      inputs with every version of Elixir and OTP;
    * `:specs`: a map from Lean names to functions of public values, which are used instead of the Lean
      definitions.

  A model names a definition of the blocks of its own module, or else of the only block of the application
  that has the name.

  The inputs start with the bounds of the type, and those of `:int` and `:nat` reach 2^64. A function that
  repeats a step as often as its argument says needs a `requires` that limits the argument.
  """
  import Bitwise
  alias Leanfran.{PanicError, RT}
  alias Leanfran.RT.Codec

  @discards 100
  @max_depth 12
  @word (1 <<< 64) - 1
  @scalars ~w(int nat bool string char unit)a

  @type options :: [
          runs: pos_integer(),
          seed: non_neg_integer(),
          specs: %{String.t() => function()}
        ]

  @doc "Tests all models of a module. Returns whether they all pass."
  @spec check_models(module(), options()) :: boolean()
  def check_models(module, opts \\ []) do
    settings = settings(opts)
    results = for contract <- models(module), do: check(module, contract, settings)
    Enum.all?(results)
  end

  @doc "Tests the model of one function of a module."
  @spec check_model(module(), atom(), options()) :: boolean()
  def check_model(module, name, opts \\ []) do
    contract =
      Enum.find(models(module), &(&1.name == name)) ||
        raise ArgumentError, "#{inspect(module)} has no model of #{name}"

    check(module, contract, settings(opts))
  end

  @doc "Tests the models of all modules of an application."
  @spec check_all(atom(), options()) :: boolean()
  def check_all(app, opts \\ []) do
    settings = settings(opts)

    with {:error, reason} when reason != {:already_loaded, app} <- Application.load(app),
         do: raise(ArgumentError, "cannot load the application #{app}: #{inspect(reason)}")

    results =
      for module <- app |> Application.spec(:modules) |> Enum.sort(),
          exports?(module, :__leanfran_models__),
          contract <- models(module),
          do: check(module, contract, settings)

    Enum.all?(results)
  end

  defp models(module) do
    unless exports?(module, :__leanfran_models__),
      do: raise(ArgumentError, "#{inspect(module)} has no models; it needs `use Leanfran.Verify`")

    module.__leanfran_models__()
  end

  defp exports?(module, function),
    do: Code.ensure_loaded?(module) and function_exported?(module, function, 0)

  # Settings

  defp settings(opts) do
    opts = Keyword.validate!(opts, [:runs, :seed, specs: %{}])

    %{
      runs: setting(opts[:runs], ":runs", "LEANFRAN_RUNS", 200, 1..@word//1),
      seed: setting(opts[:seed], ":seed", "LEANFRAN_SEED", 1, 0..@word//1),
      specs: opts[:specs]
    }
  end

  defp setting(nil, _, variable, default, range) do
    text = System.get_env(variable, "")

    with false <- text == "",
         {n, ""} <- Integer.parse(text),
         true <- n in range do
      n
    else
      true -> default
      _ -> invalid(variable, text)
    end
  end

  defp setting(n, option, _, _, range),
    do: if(is_integer(n) and n in range, do: n, else: invalid(option, inspect(n)))

  @spec invalid(String.t(), String.t()) :: no_return()
  defp invalid(name, text),
    do: raise(ArgumentError, "leanfran: #{name} is not a valid number: #{text}")

  # The Lean definitions

  # A definition is `{function, parameters, result}`: `__leanfran_specs__/0` of a generated module has the
  # function on the values of generated code, and the types that `Leanfran.RT.Codec` describes. A function
  # on public values has no types.
  defp spec(name, module, specs) do
    case specs do
      %{^name => {_, _, _} = spec} -> spec
      %{^name => function} when is_function(function) -> {function, nil, nil}
      _ -> find(name, generated(module)) || find(name, application(module)) || unknown(name)
    end
  end

  defp generated(module) do
    if exports?(module, :__leanfran_blocks__),
      do: Enum.map(module.__leanfran_blocks__(), & &1.module),
      else: []
  end

  defp application(module) do
    if app = Application.get_application(module), do: Application.spec(app, :modules), else: []
  end

  defp find(name, modules) do
    found =
      for module <- modules |> Enum.uniq() |> Enum.sort(),
          exports?(module, :__leanfran_specs__),
          %{^name => spec} <- [module.__leanfran_specs__()],
          do: {module, spec}

    case found do
      [] ->
        nil

      [{_, spec}] ->
        spec

      _ ->
        names = Enum.map_join(found, ", ", &inspect(elem(&1, 0)))
        raise ArgumentError, "the Lean name #{name} is ambiguous: #{names}"
    end
  end

  @spec unknown(String.t()) :: no_return()
  defp unknown(name) do
    raise ArgumentError,
          "no Lean block of the application has #{name}; run 'leanfran --lang elixir sync'"
  end

  defp call({function, nil, _}, args), do: function |> apply(args) |> public()

  defp call({function, params, result}, args) do
    if length(params) != length(args),
      do: raise(ArgumentError, "expected #{length(params)} arguments, got #{length(args)}")

    RT.scope(fn ->
      raw = Enum.zip_with(params, args, &Codec.encode(&1, &2, ["$"]))
      Codec.decode(result, apply(function, raw))
    end)
  end

  defp holds?(spec, args) do
    case call(spec, args) do
      x when is_boolean(x) -> x
      x -> raise ArgumentError, "expected a boolean, got #{text(x)}"
    end
  end

  # The public value of an array is a list.
  defp public(x), do: if(:array.is_array(x), do: :array.to_list(x), else: x)

  # The description of a type of a contract. The one of a definition tells the module of a named type.
  defp description({:named, name}, known) do
    if match?({:named, _}, known),
      do: known,
      else: raise(ArgumentError, "the definitions of the model do not take the type #{name}")
  end

  defp description({kind, t}, known) do
    known = if match?({^kind, _}, known), do: elem(known, 1)
    {kind, description(t, known)}
  end

  defp description({kind, a, b}, known) do
    {c, d} =
      if match?({^kind, _, _}, known), do: {elem(known, 1), elem(known, 2)}, else: {nil, nil}

    {kind, description(a, c), description(b, d)}
  end

  defp description(t, _) when t in @scalars, do: t
  defp description(:isize, _), do: {:sint, 64}
  defp description(:usize, _), do: {:uint, 64}

  defp description(t, _) do
    case to_string(t) do
      "uint" <> width -> {:uint, String.to_integer(width)}
      "int" <> width -> {:sint, String.to_integer(width)}
    end
  end

  # The test of one function

  defp check(module, contract, settings) do
    id = "#{inspect(module)}.#{contract.name}"

    try do
      contract |> resolve(module, settings.specs) |> run(id, settings)
    rescue
      e ->
        IO.puts(:stderr, "#{id} failed: #{reason(:error, e)}")
        false
    end
  end

  defp resolve(contract, module, specs) do
    get = &(&1 && spec(&1, module, specs))
    refines = get.(contract.refines)
    requires = get.(contract.requires)
    ensures = for {label, name} <- contract.ensures, do: {label, name, get.(name)}
    count = length(contract.params)
    ensured = Enum.map(ensures, &elem(&1, 2))
    known = fn list -> Enum.find_value(list, fn {_, params, _} -> params end) || [] end
    all = known.(Enum.reject([refines, requires | ensured], &is_nil/1))

    params =
      for {{_, t}, i} <- Enum.with_index(contract.params), do: description(t, Enum.at(all, i))

    result = (refines && elem(refines, 2)) || Enum.at(known.(ensured), count)

    %{
      names: Keyword.keys(contract.params),
      params: params,
      result: description(contract.returns, result),
      host: &apply(module, contract.name, &1),
      requires: requires,
      refines: refines,
      ensures: ensures
    }
  end

  defp run(test, id, settings), do: run(test, id, settings, settings.seed, 0, 0)

  defp run(_, _, %{runs: runs}, _, runs, _), do: true

  defp run(test, id, %{seed: seed, runs: runs} = settings, random, run, discarded) do
    index = run + discarded

    {args, random} =
      test.params
      |> Enum.with_index(index)
      |> Enum.map_reduce(random, fn {desc, i}, random -> sample(desc, i, random, 0) end)

    case evaluate(test, args) do
      nil ->
        run(test, id, settings, random, run + 1, discarded)

      :discard when discarded + 1 >= @discards * runs ->
        IO.puts(:stderr, "#{id} [requires]: too many discarded inputs (seed #{seed}, run #{run})")
        false

      :discard ->
        run(test, id, settings, random, run, discarded + 1)

      failure ->
        {args, {label, reason, detail}} = shrink(test, args, failure)
        input = Enum.zip_with(test.names, args, &"#{&1}=#{text(&2)}") |> Enum.join(", ")

        IO.puts(:stderr, """
        #{id} [#{label}]: #{reason} (seed #{seed}, run #{run})
          input: #{input}
          #{detail}\
        """)

        false
    end
  end

  # Nothing, `:discard`, or the label, the reason and the detail of a failure.
  defp evaluate(test, args) do
    with {:ok, true} <-
           attempt(:requires, fn -> !test.requires or holds?(test.requires, args) end),
         {:ok, expected} <-
           attempt(:refines, fn -> test.refines && {call(test.refines, args)} end) do
      result = host(test, args)

      if expected && not same?(expected, result),
        do: {:refines, "mismatch", "expected: #{text(elem(expected, 0))}, got: #{got(result)}"},
        else: Enum.find_value(test.ensures, &ensure(&1, args, result))
    else
      {:ok, false} -> :discard
      {:failure, failure} -> failure
    end
  end

  defp ensure({label, name, spec}, args, result) do
    holds = fn -> match?({_}, result) and holds?(spec, args ++ Tuple.to_list(result)) end

    case attempt(label, holds) do
      {:ok, true} -> nil
      {:ok, false} -> {label, "#{name} does not hold", "got: #{got(result)}"}
      {:failure, failure} -> failure
    end
  end

  defp attempt(label, fun) do
    {:ok, fun.()}
  catch
    kind, e -> {:failure, {label, "the spec failed", "error: #{reason(kind, e, __STACKTRACE__)}"}}
  end

  # `{value}`, or the reason why there is no value of the type of the result.
  defp host(test, args) do
    result = test.host.(args)

    try do
      Codec.encode(test.result, result, ["$"])
      {result}
    rescue
      e -> {:failed, "the result #{text(result)} has another type: #{Exception.message(e)}"}
    end
  catch
    kind, e -> {:failed, reason(kind, e, __STACKTRACE__)}
  end

  defp got({value}), do: text(value)
  defp got({:failed, reason}), do: "failed: #{reason}"

  defp reason(kind, e, stack \\ []) do
    text =
      case Exception.normalize(kind, e, stack) do
        # The position of a panic is that of the generated Lean file.
        %PanicError{message: message} ->
          "panic: " <> Regex.replace(~r/\APANIC at .*?:\d+:\d+: /, message, "")

        e when kind == :error ->
          Exception.message(e)

        value ->
          "#{kind}: #{text(value)}"
      end

    text |> String.split(["\r\n", "\n"], trim: true) |> Enum.map_join(" ", &String.trim/1)
  end

  defp text(x), do: inspect(x, limit: :infinity, printable_limit: :infinity)

  # Floats are the same if their bits are.
  defp same?(a, b) when is_float(a) and is_float(b), do: <<a::float>> == <<b::float>>
  defp same?([a | as], [b | bs]), do: same?(a, b) and same?(as, bs)

  defp same?(a, b) when is_tuple(a) and is_tuple(b) and tuple_size(a) == tuple_size(b),
    do: same?(Tuple.to_list(a), Tuple.to_list(b))

  defp same?(a, b) when is_map(a) and is_map(b), do: same?(Map.to_list(a), Map.to_list(b))
  defp same?(a, b), do: a === b

  # Smaller inputs with the same label and reason

  defp shrink(test, args, failure) do
    args
    |> Enum.with_index()
    |> Enum.reduce({args, failure}, fn {x, i}, state ->
      fails = fn value, {args, {label, reason, _}} ->
        args = List.replace_at(args, i, value)
        with {^label, ^reason, _} = failure <- evaluate(test, args), do: {args, failure}
      end

      smaller(x, i, state, fails)
    end)
  end

  # Subtracts the powers of two that keep the failure, from the largest one.
  defp smaller(x, i, state, fails) when is_integer(x) do
    bits = x |> abs() |> Integer.digits(2) |> length()

    Enum.reduce(bits..0//-1, state, fn bit, {args, _} = state ->
      current = Enum.at(args, i)
      step = min(1 <<< bit, abs(current))
      value = if current < 0, do: current + step, else: current - step

      if value == current, do: state, else: failing(fails.(value, state), state)
    end)
  end

  defp smaller(x, _, state, fails) when is_list(x), do: prefix(x, & &1, state, fails)

  defp smaller(x, _, state, fails) when is_binary(x),
    do: x |> String.codepoints() |> prefix(&Enum.join/1, state, fails)

  defp smaller(_, _, state, _), do: state

  defp prefix(items, join, state, fails) do
    Enum.find_value(0..(length(items) - 1)//1, state, fn n ->
      failing(fails.(join.(Enum.take(items, n)), state), nil)
    end)
  end

  defp failing({_, {_, _, _}} = state, _), do: state
  defp failing(_, other), do: other

  # Inputs: the bounds of a type first, then random values

  defp sample(:bool, index, random, _) when index < 2, do: {index == 0, random}

  defp sample(:bool, _, random, _) do
    {n, random} = below(2, random)
    {n == 0, random}
  end

  defp sample(:unit, _, random, _), do: {:unit, random}

  defp sample(:string, index, random, _) when index < 4,
    do: {Enum.at(["", "a", "é", "a\0😀"], index), random}

  defp sample(:string, _, random, depth) do
    {size, random} = below(8, random)
    {chars, random} = repeat(size, random, &sample(:char, &1 + 4, &2, depth))
    {Enum.join(chars), random}
  end

  defp sample(:char, index, random, _) when index < 4,
    do: {Enum.at(["a", "😀", "é", "\0"], index), random}

  defp sample(:char, _, random, _) do
    {small, random} = below(2, random)
    {n, random} = below(if(small == 0, do: 0x80, else: 0x10F800), random)
    {<<if(n < 0xD800, do: n, else: n + 0x800)::utf8>>, random}
  end

  defp sample({kind, item}, index, random, depth) when kind in [:list, :array] do
    {size, random} = if index == 0, do: {0, random}, else: below(5, random)
    repeat(size, random, &sample(item, index + &1, &2, depth + 1))
  end

  defp sample({:prod, a, b}, index, random, depth) do
    {a, random} = sample(a, index, random, depth + 1)
    {b, random} = sample(b, index, random, depth + 1)
    {{a, b}, random}
  end

  defp sample({:option, _}, index, random, _) when rem(index, 2) == 0, do: {:none, random}

  defp sample({:option, item}, index, random, depth),
    do: tagged(:some, item, index, random, depth)

  defp sample({:except, _, ok}, index, random, depth) when rem(index, 2) == 0,
    do: tagged(:ok, ok, index, random, depth)

  defp sample({:except, error, _}, index, random, depth),
    do: tagged(:error, error, index, random, depth)

  # A type can have a condition that Lean decides, so a value is tried until the type accepts it.
  defp sample({:refined, item, _, _} = desc, index, random, depth),
    do: accepted(desc, index, random, &sample(item, &1, &2, depth + 1))

  defp sample({:named, _}, _, _, depth) when depth > @max_depth,
    do: raise(ArgumentError, "the type of an input is recursive")

  defp sample({:named, module} = desc, index, random, depth) do
    {_, variants} = module.__leanfran__()
    # A deep value ends with the smallest variant.
    fields = fn variant -> variant |> elem(5) |> length() end
    variants = if depth > 3, do: [Enum.min_by(variants, fields)], else: variants

    accepted(desc, index, random, fn index, random ->
      {i, random} =
        if index < length(variants), do: {index, random}, else: below(length(variants), random)

      {_, _, host, _, _, fields, _} = Enum.at(variants, i)
      variant(host, fields, index, random, depth)
    end)
  end

  # The other types are integers.
  defp sample(desc, index, random, _) do
    {low, high} = Codec.range(desc)
    {low, high} = {low || -(1 <<< 64), high || 1 <<< 64}
    bounds = for n <- [0, 1, -1, low, high, 2, -2], n >= low and n <= high, do: n

    case Enum.fetch(Enum.uniq(bounds), index) do
      {:ok, n} ->
        {n, random}

      :error ->
        # Half of the numbers are small, so that they meet usual conditions.
        {small, random} = below(2, random)
        {low, high} = if small == 0, do: {max(low, -200), min(high, 200)}, else: {low, high}
        {n, random} = below(high - low + 1, random)
        {low + n, random}
    end
  end

  defp tagged(tag, item, index, random, depth) do
    {x, random} = sample(item, div(index, 2), random, depth + 1)
    {{tag, x}, random}
  end

  defp variant({:atom, atom}, _, _, random, _), do: {atom, random}

  defp variant({:struct, module}, fields, index, random, depth) do
    {values, random} =
      Enum.map_reduce(fields, random, fn {key, _, desc, _, _}, random ->
        {x, random} = sample(desc, index, random, depth + 1)
        {{key, x}, random}
      end)

    {Map.new([{:__struct__, module} | values]), random}
  end

  defp accepted(desc, index, random, fun, tries \\ @discards)

  defp accepted(_, _, _, _, 0),
    do: raise(ArgumentError, "found no input that the type accepts")

  defp accepted(desc, index, random, fun, tries) do
    {x, random} = fun.(index, random)

    if valid?(desc, x),
      do: {x, random},
      else: accepted(desc, index + 1, random, fun, tries - 1)
  end

  defp valid?(desc, x) do
    Codec.encode(desc, x, ["$"])
    true
  rescue
    Leanfran.ValidationError -> false
  end

  defp repeat(count, random, fun), do: Enum.map_reduce(0..(count - 1)//1, random, fun)

  # A number from 0 to `n - 1`. The largest range has 2^65 + 1 numbers.
  defp below(n, random) do
    {a, random} = next(random)
    {b, random} = next(random)
    {rem(a <<< 64 ||| b, n), random}
  end

  # SplitMix64.
  defp next(state) do
    state = state + 0x9E3779B97F4A7C15 &&& @word
    z = bxor(state, state >>> 30) * 0xBF58476D1CE4E5B9 &&& @word
    z = bxor(z, z >>> 27) * 0x94D049BB133111EB &&& @word
    {bxor(z, z >>> 31), state}
  end
end
