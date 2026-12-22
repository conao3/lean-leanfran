defmodule Leanfran do
  @moduledoc ~S'''
  Lean 4 in Elixir modules.

      defmodule MyApp.Facts do
        use Leanfran

        lean :twice, ~S"""
        def twice (n : UInt32) : UInt32 := n + n
        """

        def six, do: Twice.twice(3)
      end

  `leanfran --lang elixir sync` checks the block and writes the module `MyApp.Facts.Lean.Twice` to
  `_lean/twice.ex` in the directory of the source. The module that has the block refers to it as `Twice`, or as
  the alias of the option `:as`.

  The compiler of leanfran reads the sources without running them. A block is therefore a literal in the body of
  a `defmodule` in a `.ex` file: its name is an atom such as `:sum_to`, and its text is `~S"""` or, on one
  line, `~S"`. A block refers to another one with `import LeanElixirEmbed.<id>`, where the id has the directories
  below the project and the name, such as `lib.my_app.twice`.
  '''

  @doc "Lets the module use `lean/2` and `lean/3` without the name of this module."
  defmacro __using__(_options) do
    quote do: import(Leanfran, only: [lean: 2, lean: 3])
  end

  @doc """
  Checks that the generated code of a Lean block is up to date, and defines its alias.

  The option `:as` names the alias.
  """
  defmacro lean(name, source), do: Leanfran.Embed.expand([name, source], __CALLER__)

  @doc "See `lean/2`."
  defmacro lean(name, source, options) do
    Leanfran.Embed.expand([name, source, options], __CALLER__)
  end
end
