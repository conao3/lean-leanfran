defmodule Leanfran.Sha256 do
  @moduledoc false
  # Written in Elixir, so that the package needs no `:crypto` application.
  import Bitwise

  @mask 0xFFFFFFFF
  @initial {0x6A09E667, 0xBB67AE85, 0x3C6EF372, 0xA54FF53A, 0x510E527F, 0x9B05688C, 0x1F83D9AB,
            0x5BE0CD19}
  @constants ~w(
    428a2f98 71374491 b5c0fbcf e9b5dba5 3956c25b 59f111f1 923f82a4 ab1c5ed5
    d807aa98 12835b01 243185be 550c7dc3 72be5d74 80deb1fe 9bdc06a7 c19bf174
    e49b69c1 efbe4786 0fc19dc6 240ca1cc 2de92c6f 4a7484aa 5cb0a9dc 76f988da
    983e5152 a831c66d b00327c8 bf597fc7 c6e00bf3 d5a79147 06ca6351 14292967
    27b70a85 2e1b2138 4d2c6dfc 53380d13 650a7354 766a0abb 81c2c92e 92722c85
    a2bfe8a1 a81a664b c24b8b70 c76c51a3 d192e819 d6990624 f40e3585 106aa070
    19a4c116 1e376c08 2748774c 34b0bcb5 391c0cb3 4ed8aa4a 5b9cca4f 682e6ff3
    748f82ee 78a5636f 84c87814 8cc70208 90befffa a4506ceb bef9a3f7 c67178f2
  ) |> Enum.map(&String.to_integer(&1, 16))

  @doc "The digest of the bytes in lowercase hexadecimal."
  @spec hexdigest(binary()) :: String.t()
  def hexdigest(data) when is_binary(data) do
    size = byte_size(data)
    zeros = Integer.mod(55 - size, 64)

    <<data::binary, 0x80, 0::size(zeros)-unit(8), size * 8::64>>
    |> blocks(@initial)
    |> Tuple.to_list()
    |> Enum.map(&<<&1::32>>)
    |> IO.iodata_to_binary()
    |> Base.encode16(case: :lower)
  end

  defp blocks(<<>>, state), do: state

  defp blocks(<<block::binary-64, rest::binary>>, {a, b, c, d, e, f, g, h} = state) do
    words = schedule(Enum.reverse(for <<word::32 <- block>>, do: word), 16)
    {a1, b1, c1, d1, e1, f1, g1, h1} = rounds(words, @constants, state)

    blocks(
      rest,
      {a + a1 &&& @mask, b + b1 &&& @mask, c + c1 &&& @mask, d + d1 &&& @mask, e + e1 &&& @mask,
       f + f1 &&& @mask, g + g1 &&& @mask, h + h1 &&& @mask}
    )
  end

  # The latest word is the head of the list.
  defp schedule(words, 64), do: Enum.reverse(words)

  defp schedule([_, w2, _, _, _, _, w7, _, _, _, _, _, _, _, w15, w16 | _] = words, n) do
    s0 = w15 |> rotate(7) |> bxor(rotate(w15, 18)) |> bxor(w15 >>> 3)
    s1 = w2 |> rotate(17) |> bxor(rotate(w2, 19)) |> bxor(w2 >>> 10)
    schedule([w16 + s0 + w7 + s1 &&& @mask | words], n + 1)
  end

  defp rounds([], [], state), do: state

  defp rounds([word | words], [constant | constants], {a, b, c, d, e, f, g, h}) do
    s1 = e |> rotate(6) |> bxor(rotate(e, 11)) |> bxor(rotate(e, 25))
    choice = bxor(e &&& f, bxor(e, @mask) &&& g)
    t1 = h + s1 + choice + constant + word
    s0 = a |> rotate(2) |> bxor(rotate(a, 13)) |> bxor(rotate(a, 22))
    majority = (a &&& b) |> bxor(a &&& c) |> bxor(b &&& c)
    state = {t1 + s0 + majority &&& @mask, a, b, c, d + t1 &&& @mask, e, f, g}
    rounds(words, constants, state)
  end

  defp rotate(x, n), do: (x >>> n ||| x <<< (32 - n)) &&& @mask
end
