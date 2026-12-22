defmodule Leanfran.Sha256Test do
  use ExUnit.Case, async: true
  alias Leanfran.Sha256

  setup_all do
    Mix.ensure_application!(:crypto)
  end

  defp reference(data), do: Base.encode16(:crypto.hash(:sha256, data), case: :lower)

  test "known digest" do
    assert Sha256.hexdigest("abc") ==
             "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
  end

  test "every length around the blocks agrees with :crypto" do
    :rand.seed(:exsss, {1, 2, 3})

    for size <- Enum.concat([0..200, [1000, 4095, 4096, 4097, 65_537]]) do
      data = :rand.bytes(size)
      assert {size, Sha256.hexdigest(data)} == {size, reference(data)}
    end

    text = String.duplicate("猫🍎é", 1000)
    assert Sha256.hexdigest(text) == reference(text)
  end
end
