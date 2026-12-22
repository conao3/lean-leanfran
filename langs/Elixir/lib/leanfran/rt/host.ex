defmodule Leanfran.RT.Host do
  @moduledoc false

  def otp_release, do: List.to_integer(:erlang.system_info(:otp_release))
  def word_size, do: :erlang.system_info(:wordsize)

  @doc "Stops on a VM whose floats, zeros or integers differ from those that the runtime expects."
  def check!(otp, _) when otp < 27 do
    raise "leanfran needs Erlang/OTP 27 or later, and this is OTP #{otp}"
  end

  def check!(_, word) when word != 8 do
    raise "leanfran needs a 64-bit Erlang VM, and this one has words of #{8 * word} bits"
  end

  def check!(_, _), do: :ok
end
