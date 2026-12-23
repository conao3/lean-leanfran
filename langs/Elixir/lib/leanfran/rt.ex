defmodule Leanfran.RT do
  @moduledoc false
  # The functions that generated code calls. Its values are:
  #
  # - `Nat`, `Int`, fixed-width integers, `Char` and constructors without fields: integers.
  #   A signed fixed-width integer is its bit pattern, from 0 to 2^width - 1.
  # - `Float` and `Float32`: a float, `:infinity`, `:neg_infinity` or `:nan`.
  # - `String` and `ByteArray`: binaries. `Array` and `FloatArray`: `:array`.
  # - Other constructors: `{tag, objects..., words..., bytes...}`, where a scalar field is at the
  #   position of its first byte.
  # - Functions: `{:closure, function, arity, captured}`.
  import Kernel, except: [apply: 2]
  alias Leanfran.PanicError
  alias Leanfran.RT.Host

  Host.check!(Host.otp_release(), Host.word_size())
  @on_load :check_host

  @max_arity 255
  @scope :leanfran_scope
  @initializing :leanfran_initializing

  @doc false
  def check_host, do: Host.check!(Host.otp_release(), Host.word_size())

  def tag(x) when is_integer(x), do: x
  def tag(x), do: elem(x, 0)

  @spec unreachable() :: no_return()
  def unreachable, do: raise(PanicError, message: "unreachable code has been reached")

  @doc "Applies a closure to one or more arguments. The last call is a tail call."
  def apply({:closure, function, arity, captured}, args) do
    all = captured ++ args

    case length(all) do
      ^arity ->
        call(function, arity, all)

      count when count < arity ->
        {:closure, function, arity, all}

      _ ->
        {now, rest} = Enum.split(all, arity)
        apply(call(function, arity, now), rest)
    end
  end

  # The last argument of a function with more parameters than the BEAM allows is a tuple of the rest.
  defp call(function, arity, args) when arity <= @max_arity, do: :erlang.apply(function, args)

  defp call(function, _, args) do
    {first, rest} = Enum.split(args, @max_arity - 1)
    :erlang.apply(function, first ++ [List.to_tuple(rest)])
  end

  @doc "The value of a constant, which the first use computes. Processes can compute the same value at once."
  def constant(key, init) do
    case :persistent_term.get(key, @scope) do
      @scope ->
        value = initialize(init)
        :persistent_term.put(key, value)
        value

      value ->
        value
    end
  end

  # A constant outlives the call that computes it, and other processes read it, so it can use a cell
  # during the computation but cannot hold one.
  defp initialize(init) do
    outer = Process.put(@initializing, :pure)

    try do
      value = init.()

      if Process.get(@initializing) == :cell and holds_cell?(value) do
        raise PanicError, message: "a constant cannot hold a reference"
      end

      value
    after
      if outer, do: Process.put(@initializing, outer), else: Process.delete(@initializing)
    end
  end

  defp holds_cell?({:cell, id}) when is_reference(id), do: true
  defp holds_cell?([x | rest]), do: holds_cell?(x) or holds_cell?(rest)
  defp holds_cell?(x) when is_tuple(x), do: x |> Tuple.to_list() |> holds_cell?()
  defp holds_cell?(_), do: false

  @doc "Notes that the constant that the process computes, if any, uses a cell."
  def created_cell do
    if Process.get(@initializing), do: Process.put(@initializing, :cell)
    :ok
  end

  @doc """
  Runs a public call, and releases the files and the cells that it leaves open.

  The BEAM does not close a raw file when its handle becomes garbage. A nested call keeps its
  resources until the outermost one ends.
  """
  def scope(function) do
    if Process.get(@scope) do
      function.()
    else
      Process.put(@scope, [])

      try do
        function.()
      after
        Enum.each(Process.delete(@scope), & &1.())
      end
    end
  end

  @doc "Runs `release` when the outermost scope ends."
  def register(release) do
    if resources = Process.get(@scope), do: Process.put(@scope, [release | resources])
    :ok
  end
end
