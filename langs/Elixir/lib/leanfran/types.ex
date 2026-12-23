defmodule Leanfran.Bytes do
  @moduledoc """
  A `ByteArray` of Lean.

  The struct separates bytes from text, which is also a binary. JSON has the bytes in Base64.
  """
  alias Leanfran.ValidationError

  @enforce_keys [:data]
  defstruct [:data]

  @type t :: %__MODULE__{data: binary()}

  @doc "Wraps a binary. Raises `Leanfran.ValidationError` for another value."
  @spec new(binary()) :: t()
  def new(data) when is_binary(data), do: %__MODULE__{data: data}
  def new(_), do: raise(ValidationError, path: "$", reason: "expected a binary")

  @spec to_binary(t()) :: binary()
  def to_binary(%__MODULE__{data: data}), do: data

  @doc "The number of bytes."
  @spec size(t()) :: non_neg_integer()
  def size(%__MODULE__{data: data}), do: byte_size(data)

  @spec to_base64(t()) :: String.t()
  def to_base64(%__MODULE__{data: data}), do: Base.encode64(data)

  @doc """
  Reads Base64 of RFC 4648 with its padding.

  Raises `Leanfran.ValidationError` with the given path for other text, such as white space, the
  alphabet for URLs, a missing padding or unused bits that are not zero.
  """
  @spec from_base64(String.t(), String.t()) :: t()
  def from_base64(text, path \\ "$") do
    with true <- is_binary(text),
         {:ok, data} <- Base.decode64(text),
         ^text <- Base.encode64(data) do
      %__MODULE__{data: data}
    else
      _ -> raise ValidationError, path: path, reason: "invalid Base64"
    end
  end
end
