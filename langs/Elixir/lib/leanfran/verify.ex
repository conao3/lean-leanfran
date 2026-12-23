defmodule Leanfran.Verify do
  @moduledoc ~S'''
  States that a function of a module has the results of a Lean definition.

      defmodule MyApp.Range do
        use Leanfran
        use Leanfran.Verify

        lean :facts, ~S"""
        def clamp (x lo hi : Int) : Int := max lo (min x hi)
        """

        model :clamp,
          params: [x: :int, lo: :int, hi: :int],
          returns: :int,
          refines: "clamp"

        def clamp(x, lo, hi), do: max(lo, min(x, hi))
      end

  `leanfran --lang elixir check` translates the public function to Lean and checks a proof of each
  statement:

    * `refines: "spec"`: for all arguments, the function returns the value of the Lean function `spec`;
    * `ensures: [label: "post"]`: the function returns a value for which `post`, a Lean function of the
      arguments and the value, is `true`.

  `requires: "pre"` limits both to the arguments for which the Lean function `pre` is `true`. A model needs
  `refines` or `ensures`. `params` and `ensures` are keyword lists, which keep their order.

  The types are `:int`, `:nat`, `:bool`, `:string`, `:char`, `:unit`, `:int8` to `:int64`, `:isize`, `:uint8`
  to `:uint64`, `:usize`, `{:list, t}`, `{:array, t}`, `{:option, t}`, `{:prod, a, b}`, `{:except, e, a}`
  and `{:named, "Lean.Name"}`.

  All arguments are literals: the check reads the source and does not run it.

  A function may call itself on the tail of a list, or on `n - k` for a literal `k` where a condition shows
  that `n` is positive. `Enum.reduce/3`, `Enum.map/2`, `Enum.filter/2` and `Enum.sum/1` take a list or a range
  with a step, as `1..n//1`: a range without one counts down if `n` is 0.

  The module also gets `check_models/1` and `check_model/2`, which run the random tests of `Leanfran.Testing`.
  '''

  @scalars ~w(int nat bool string char unit int8 int16 int32 int64 isize)a ++
             ~w(uint8 uint16 uint32 uint64 usize)a
  @options ~w(params returns refines requires ensures)a

  @type type ::
          atom()
          | {:list | :array | :option, type()}
          | {:prod | :except, type(), type()}
          | {:named, String.t()}
  @type contract :: %{
          name: atom(),
          params: [{atom(), type()}],
          returns: type(),
          refines: String.t() | nil,
          requires: String.t() | nil,
          ensures: [{atom(), String.t()}]
        }

  @doc false
  defmacro __using__(_) do
    quote do
      import Leanfran.Verify, only: [model: 2]
      Module.register_attribute(__MODULE__, :leanfran_models, accumulate: true)
      @before_compile Leanfran.Verify
    end
  end

  @doc "Declares the contract of the public function `name` of this module."
  defmacro model(name, options) do
    case contract(name, options) do
      {:ok, contract} ->
        quote do
          @leanfran_models {unquote(Macro.escape(contract)), unquote(__CALLER__.line)}
        end

      {:error, message} ->
        fail(__CALLER__, __CALLER__.line, message)
    end
  end

  @doc false
  defmacro __before_compile__(env) do
    models = env.module |> Module.get_attribute(:leanfran_models) |> Enum.reverse()

    Enum.reduce(models, [], fn {contract, line}, seen ->
      %{name: name, params: params} = contract
      if name in seen, do: fail(env, line, "duplicate model of #{name}")

      unless Module.defines?(env.module, {name, length(params)}, :def),
        do: fail(env, line, "expected a public function #{name}/#{length(params)}")

      [name | seen]
    end)

    contracts = Enum.map(models, &elem(&1, 0))

    quote do
      @doc false
      def __leanfran_models__, do: unquote(Macro.escape(contracts))

      @doc "Tests the models of this module with `Leanfran.Testing.check_models/2`."
      @spec check_models(Leanfran.Testing.options()) :: boolean()
      def check_models(opts \\ []), do: Leanfran.Testing.check_models(__MODULE__, opts)

      @doc "Tests the model of one function with `Leanfran.Testing.check_model/3`."
      @spec check_model(atom(), Leanfran.Testing.options()) :: boolean()
      def check_model(name, opts \\ []), do: Leanfran.Testing.check_model(__MODULE__, name, opts)
    end
  end

  @spec fail(Macro.Env.t(), non_neg_integer(), String.t()) :: no_return()
  defp fail(env, line, message) do
    raise CompileError, file: env.file, line: line, description: message
  end

  @doc false
  # Reads the syntax of the arguments of `model`, for the macro and for the scan of the source.
  @spec contract(Macro.t(), Macro.t()) :: {:ok, contract()} | {:error, String.t()}
  def contract(name, options) do
    {:ok, read(name, options)}
  catch
    {:invalid, message} -> {:error, message}
  end

  defp read(name, options) do
    unless literal_atom?(name) and Regex.match?(~r/\A[a-z_][A-Za-z0-9_]*[?!]?\z/, "#{name}"),
      do: invalid("expected a literal function name in model")

    options = keyword(options, "the options of model")

    for {key, _} <- options, key not in @options, do: invalid("unsupported model option #{key}")

    contract = %{
      name: name,
      params: for({key, t} <- keyword(required(options, :params), "params"), do: param(key, t)),
      returns: type(required(options, :returns)),
      refines: name(options[:refines], "refines"),
      requires: name(options[:requires], "requires"),
      ensures:
        for({label, post} <- keyword(options[:ensures] || [], "ensures"), do: ensure(label, post))
    }

    if contract.refines == nil and contract.ensures == [],
      do: invalid("expected refines or ensures in model")

    contract
  end

  defp param(key, t) do
    unless Regex.match?(~r/\A[a-z_][A-Za-z0-9_]*[?!]?\z/, "#{key}"),
      do: invalid("expected an ASCII parameter name, got #{key}")

    {key, type(t)}
  end

  defp ensure(:refines, _), do: invalid("an ensures label cannot be refines")

  defp ensure(label, post) do
    unless Regex.match?(~r/\A[a-z][a-z0-9]*(_[a-z0-9]+)*\z/, "#{label}"),
      do: invalid("expected a snake_case ensures label, got #{label}")

    {label, name(post, "ensures") || invalid("expected a Lean name in ensures")}
  end

  defp required(options, key) do
    case Keyword.fetch(options, key) do
      {:ok, value} -> value
      :error -> invalid("missing #{key} in model")
    end
  end

  defp keyword({:%{}, _, _}, what),
    do: invalid("expected a keyword list for #{what}, because a map loses the order")

  defp keyword(list, what) do
    unless is_list(list) and
             Enum.all?(list, &(match?({_, _}, &1) and literal_atom?(elem(&1, 0)))),
           do: invalid("expected a literal keyword list for #{what}")

    keys = Keyword.keys(list)
    repeated = keys -- Enum.uniq(keys)
    if repeated != [], do: invalid("repeated key #{hd(repeated)} in #{what}")
    list
  end

  defp literal_atom?(x), do: is_atom(x) and x not in [nil, true, false]

  defp name(nil, _), do: nil

  defp name(text, what) do
    if is_binary(text) and lean_name?(text),
      do: text,
      else: invalid("expected a literal Lean name for #{what}")
  end

  defp lean_name?(text) do
    Regex.match?(~r/\A[A-Za-z_][A-Za-z0-9_'!?]*(\.[A-Za-z_][A-Za-z0-9_'!?]*)*\z/, text)
  end

  defp type(t) when t in @scalars, do: t
  defp type({kind, t}) when kind in [:list, :array, :option], do: {kind, type(t)}
  defp type({:named, text}), do: {:named, name(text, "a type") || invalid("missing type name")}
  defp type({:{}, _, [kind, a, b]}) when kind in [:prod, :except], do: {kind, type(a), type(b)}
  defp type(t), do: invalid("unknown model type #{Macro.to_string(t)}")

  @spec invalid(String.t()) :: no_return()
  defp invalid(message), do: throw({:invalid, message})
end
