# The cost of operations in loops: -r helper.exs complexity.exs <directory>
defmodule Complexity do
  alias Leanfran.RT.Buffer

  # The work of the VM, which does not depend on the load of the computer.
  def reductions(function) do
    task =
      Task.async(fn ->
        {:reductions, start} = Process.info(self(), :reductions)
        function.()
        {:reductions, stop} = Process.info(self(), :reductions)
        stop - start
      end)

    Task.await(task, 60_000)
  end

  def within(milliseconds, name, function) do
    task = Task.async(function)

    Task.yield(task, milliseconds) || Task.shutdown(task, :brutal_kill) ||
      raise "#{name} took more than #{milliseconds} ms"
  end

  def update(array, n),
    do: Enum.reduce(0..(n - 1), array, &Buffer.lean_array_fset(&2, &1, &1 + 1))

  def pop(array, n), do: Enum.reduce(1..n, array, fn _, array -> Buffer.lean_array_pop(array) end)
end

run = fn n ->
  array = Native.call(:grow, [n, :array.new()])

  %{
    push: Complexity.reductions(fn -> Native.call(:grow, [n, :array.new()]) end),
    set: Complexity.reductions(fn -> Complexity.update(array, n) end),
    pop: Complexity.reductions(fn -> 0 = :array.size(Complexity.pop(array, n)) end)
  }
end

[small, large] = Enum.map([20_000, 40_000], run)

for {name, cost} <- small do
  ratio = large[name] / cost
  if ratio > 2.5, do: raise("#{name}: twice the size takes #{ratio} times the work")
end

# A copy of the text for each character would move about 240 GB. The first value stays unchanged.
text = String.duplicate("a", 100)

{:ok, long} =
  Complexity.within(20_000, "push of characters", fn ->
    Native.call(:repeatChar, [400_000, text])
  end)

1_200_100 = byte_size(long)
100 = byte_size(text)

{:ok, bytes} =
  Complexity.within(20_000, "push of bytes", fn -> Native.call(:growBytes, [1_000_000, ""]) end)

1_000_000 = byte_size(bytes)
IO.puts("complexity.exs: updates of arrays, strings and byte arrays passed")
