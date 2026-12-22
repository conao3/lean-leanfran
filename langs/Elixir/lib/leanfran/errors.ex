defmodule Leanfran.ValidationError do
  @moduledoc "A value that its Lean type does not accept. `path` locates it, starting with `$`."
  @enforce_keys [:path, :reason]
  defexception [:path, :reason]

  @type t :: %__MODULE__{path: String.t(), reason: String.t()}

  @impl true
  def message(%{path: path, reason: reason}), do: "#{path}: #{reason}"
end

defmodule Leanfran.PanicError do
  @moduledoc "Lean code reached a panic, a `sorry` or an unreachable branch."
  @enforce_keys [:message]
  defexception [:message]

  @type t :: %__MODULE__{message: String.t()}
end

defmodule Leanfran.IOError do
  @moduledoc "An `IO` function ended with an error of Lean, whose text is `message`."
  @enforce_keys [:message]
  defexception [:message]

  @type t :: %__MODULE__{message: String.t()}
end
