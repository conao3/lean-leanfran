defmodule Leanfran.Gen do
  @moduledoc false

  @doc """
  Marks every node of generated definitions as `generated: true`.

  Lean code has unused variables and branches that never run, about which the compiler would warn.
  The nodes keep their lines, so stack traces refer to the generated file.
  """
  defmacro body(do: block), do: Macro.prewalk(block, &mark/1)

  defp mark({form, meta, args}) when is_list(meta) do
    {form, Keyword.put(meta, :generated, true), args}
  end

  defp mark(node), do: node
end
