defmodule Leanfran.RTTest do
  use ExUnit.Case, async: true
  import ExUnit.CaptureIO
  alias Leanfran.{PanicError, RT}
  alias Leanfran.RT.{Buffer, Host, System, Text}

  def add(x, y, z), do: x + 10 * y + 100 * z
  def curried(x), do: {:closure, &__MODULE__.add/3, 3, [x]}

  test "the versions agree" do
    assert Leanfran.Version.version() == to_string(Application.spec(:leanfran, :vsn))
    assert Leanfran.Version.generator_version() == 1
    assert Leanfran.Version.lean_version() == "4.35.0"
  end

  test "the host needs OTP 27 and 64 bits" do
    assert Host.check!(27, 8) == :ok

    assert_raise RuntimeError, ~r/OTP 27 or later, and this is OTP 26/, fn ->
      Host.check!(26, 8)
    end

    assert_raise RuntimeError, ~r/words of 32 bits/, fn -> Host.check!(27, 4) end
  end

  test "closures take fewer, equal and more arguments" do
    f = {:closure, &__MODULE__.add/3, 3, []}
    assert RT.apply(f, [1, 2, 3]) == 321
    assert {:closure, _, 3, [1, 2]} = g = RT.apply(RT.apply(f, [1]), [2])
    assert RT.apply(g, [3]) == 321
    assert RT.apply({:closure, &__MODULE__.curried/1, 1, []}, [1, 2, 3]) == 321
  end

  test "a constant is computed once for a key" do
    key = {__MODULE__, "hash", 0}

    init = fn ->
      send(self(), :computed)
      :value
    end

    assert {RT.constant(key, init), RT.constant(key, init)} == {:value, :value}
    assert_received :computed
    refute_received :computed
  end

  test "a scope releases cells and files after a value and after an exception" do
    before = Process.get()
    path = Path.join(Elixir.System.tmp_dir!(), "leanfran-#{:erlang.unique_integer([:positive])}")
    on_exit(fn -> File.rm(path) end)

    open = fn ->
      {0, handle} = System.lean_io_prim_handle_mk(path, 1)
      cell = System.lean_st_mk_ref(handle)
      RT.scope(fn -> System.lean_st_mk_ref(1) end)
      # The end of the nested call left these open.
      ^handle = System.lean_st_ref_get(cell)
      {0, 0} = System.lean_io_prim_handle_put_str(handle, "text")
      send(self(), handle)
    end

    RT.scope(open)

    assert_raise PanicError, "panic", fn ->
      RT.scope(fn ->
        open.()
        System.lean_panic_fn(0, "panic")
      end)
    end

    for _ <- 1..2 do
      assert_received {:handle, _} = handle
      assert {1, {12, 0, _, 22, 0, 0, 0}} = System.lean_io_prim_handle_write(handle, "x")
    end

    assert Process.get() == before
  end

  test "cells" do
    x = System.lean_st_mk_ref(1)
    y = System.lean_st_mk_ref(1)
    assert {System.lean_st_ref_ptr_eq(x, x), System.lean_st_ref_ptr_eq(x, y)} == {1, 0}
    assert System.lean_st_ref_take(x) == 1
    assert System.lean_st_ref_put(x, 2) == 0
    assert System.lean_st_ref_swap(x, 3) == 2
    assert System.lean_st_ref_get(x) == 3
  end

  test "errors of files" do
    missing = Path.join(__DIR__, "missing")

    for mode <- [0, 3],
        do:
          assert(
            {1, {11, ^missing, _, 2, 0, 0, 0}} = System.lean_io_prim_handle_mk(missing, mode)
          )

    refute File.exists?(missing)
    assert {1, {0, {1, _}, _, 17, 0, 0, 0}} = System.lean_io_prim_handle_mk(__ENV__.file, 2)
    assert {1, {15, {1, _}, _, 21, 0, 0, 0}} = System.lean_io_prim_handle_mk(__DIR__, 0)
    assert {1, {12, {1, _}, _, 22, 0, 0, 0}} = System.lean_io_prim_handle_mk("a\0b", 0)
  end

  test "streams, the environment and the clock" do
    {0, _, _, write, _, _, _} = System.lean_get_stdout()
    assert capture_io(fn -> assert RT.apply(write, ["猫\n", 0]) == {0, 0} end) == "猫\n"
    assert System.lean_io_getenv("LEANFRAN_NO_SUCH_VARIABLE") == 0
    assert System.lean_io_getenv("a=b") == 0
    assert {1, _} = System.lean_io_getenv("PATH")
    now = System.lean_io_mono_nanos_now()
    assert now >= 0 and System.lean_io_mono_nanos_now() >= now
  end

  test "pop drops its item" do
    item = String.duplicate("x", 10_000)

    array =
      Enum.reduce(1..11, Buffer.lean_mk_empty_array(), fn i, a ->
        Buffer.lean_array_push(a, {i, item})
      end)

    empty = Enum.reduce(1..11, array, fn _, a -> Buffer.lean_array_pop(a) end)
    assert :array.size(array) == 11
    assert :array.size(empty) == 0
    refute inspect(empty, limit: :infinity, structs: false, printable_limit: :infinity) =~ "xxx"
    assert :array.to_list(Buffer.lean_array_push(empty, 1)) == [1]
  end

  test "indices outside an array" do
    array = :array.from_list([1, 2])
    assert_raise PanicError, "index out of bounds", fn -> Buffer.lean_array_get(0, array, 2) end

    assert_raise PanicError, "index out of bounds", fn ->
      Buffer.lean_array_set(array, Integer.pow(2, 70), 0)
    end

    assert Buffer.lean_array_swap(array, 0, 2) == array
  end

  test "positions inside a character" do
    assert Text.lean_string_utf8_next("猫a", 1) == 2
    assert Text.lean_string_utf8_get("猫a", 1) == ?A
    assert Text.lean_string_utf8_set("猫a", 1, ?b) == "猫a"
    assert Text.lean_string_utf8_extract("猫a", 1, 4) == ""
    assert Text.lean_string_utf8_extract("猫a", 0, 1) == "猫a"
  end

  defmodule Generated do
    require Leanfran.Gen

    Leanfran.Gen.body do
      def fail(unused) do
        raise "line"
      end
    end
  end

  test "generated code has no warnings and keeps its lines" do
    line = __ENV__.line - 6
    trace = try(do: Generated.fail(1), rescue: (_ -> __STACKTRACE__))
    assert {Generated, :fail, 1, location} = hd(trace)
    assert location[:line] == line
  end
end
