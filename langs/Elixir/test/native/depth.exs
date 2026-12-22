# Tail calls keep the memory of a process constant: -r helper.exs depth.exs <directory>
defmodule Depth do
  # The stack and the heap of a process share this limit, in words. The VM kills a process beyond it.
  @limit 60_000

  def run(name, n) do
    limit = %{size: @limit, kill: true, error_logger: false}
    parent = self()

    {pid, monitor} =
      :erlang.spawn_opt(
        fn -> send(parent, {self(), Native.call(name, [n])}) end,
        [:monitor, max_heap_size: limit]
      )

    receive do
      {^pid, value} -> value
      {:DOWN, ^monitor, :process, ^pid, reason} -> reason
    end
  end
end

# Self recursion, mutual recursion, a chain of three functions and calls of closures.
for n <- [100_000, 1_000_000],
    {name, expected} <- [self: n, mutualCount: div(n * 5, 2), chain: 3 * n, cps: n] do
  ^expected = Depth.run(name, n)
end

# A call outside a tail position needs a frame, so the limit detects it.
:killed = Depth.run(:nested, 100_000)
5_000_050_000 = Native.call(:nested, [100_000])
IO.puts("depth.exs: four kinds of tail calls ran 1000000 steps in constant memory")
