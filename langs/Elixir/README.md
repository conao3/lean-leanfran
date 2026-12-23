# Elixir

Compile a Lean block to an Elixir module and call its functions. [leanfran](https://github.com/conao3/lean-leanfran) does the same for other languages. The generated code uses the `leanfran` package at runtime. Lean and Lake are build tools.

## Install

Use Elixir 1.18 or later on a 64-bit Erlang/OTP 27 or later, Lean 4.35.0 and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Match the package version to `leanfran --version`. For a published version, add the package to the dependencies in `mix.exs`.

```elixir
defp deps do
  [
    {:leanfran, "0.28.0"}
  ]
end
```

To run from a source checkout, build the compiler in the checkout and use a path dependency such as `{:leanfran, path: "../lean-leanfran/langs/Elixir"}`.

```sh
lake build leanfran
export PATH="$PWD/.lake/build/bin:$PATH"
```

## First Lean block

In a project of `mix new my_app`, create the project file `leanfran.toml`.

```toml
[embed.elixir]
```

Save this as `lib/my_app/facts.ex`.

```elixir
defmodule MyApp.Facts do
  use Leanfran

  lean :range_check, ~S"""
  def inside (x lo hi : Int) : Bool := lo ≤ x && x ≤ hi
  theorem lower (lo hi : Int) (h : lo ≤ hi) : inside lo lo hi = true := by
    simp [inside, h]
  """

  def inside?(x), do: RangeCheck.inside(x, 2, 5)
end
```

Compile the package, then run `sync` before you compile the project.

```sh
mix deps.get
mix deps.compile leanfran
leanfran --lang elixir sync
mix run -e 'IO.inspect({MyApp.Facts.inside?(2), MyApp.Facts.inside?(6)})'
leanfran --lang elixir check --require proved
```

`mix run` prints `{true, false}`. The compiler builds a Lake workspace in `.leanfran/elixir/workspace` and writes `lib/my_app/_lean/range_check.ex`. When a block changes, `mix compile` fails until `sync` runs again.

## Next steps

- Follow the [Elixir guide](https://github.com/conao3/lean-leanfran/blob/master/docs/elixir-guide.md) for the types, JSON, the settings of the project file and the [limits](https://github.com/conao3/lean-leanfran/blob/master/docs/elixir-guide.md#limits).
- In [verified-clamp](https://github.com/conao3/lean-leanfran/tree/master/langs/Elixir/samples/verified-clamp), the compiler translates Elixir functions into Lean models. A proof of the refinement obligation lets the generated code call the Elixir function.
- The other [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Elixir/samples) generate Elixir from Lake packages with `leanfran generate`.
- See [Elixir development](https://github.com/conao3/lean-leanfran/blob/master/docs/elixir-development.md) to test the backend.
