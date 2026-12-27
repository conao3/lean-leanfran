# Prints what LeanElixirTest/OracleMain.lean prints: -r helper.exs diff.exs <directory>
import Native

for n <- [0, 1, 17, 100] do
  print(
    for name <- ~w(self mutualCount cps chain joined nested nestedClosure), do: call(name, [n])
  )

  print(call("base", [n]))
  {tag, value} = call("effect", [n])
  print("#{if tag == 0, do: "ok", else: "error"} #{value}")
end

for x <- [-18_446_744_073_709_551_619, -7, 0, 7, 18_446_744_073_709_551_619] do
  for y <- [-3, 0, 3], do: print(for name <- ~w(trunc rem euclid modulus), do: call(name, [x, y]))
  print(call("big", [abs(x)]))
end

print({:pair, call("signed", [0x7FFFFFFFFFFFFFFF]), call("unsigned", [0xFFFFFFFFFFFFFFFF])})
print({:pair, call("rounded", [16_777_216.0, 1.0]), call("doubles", [16_777_216.0, 1.0])})
print(call("triple", [0xFFFFFFFF]))
print(call("mix", [123, 0xFFFFFFFFFFFFFFFF]))
print(call("atByte", ["猫🍎", 3]))
literal = call("literal")
for text <- ["", "猫🍎", "abcdefgh", literal], do: print(call("stringHash", [text]))
print({:array, :binary.bin_to_list(literal)})
print(call("aConstant"))
print(call("grow", [5, array([])]))
print({:array, :binary.bin_to_list(call("growBytes", [5, ""]))})
print(call("repeatChar", [5, "a"]))
print(items(call("reverse", [call("buildList", [5, 0]), 0])))

for name <- ~w(int8Words int16Words int32Words int64Words isizeWords uint8Words uint16Words
      uint32Words uint64Words usizeWords natBits arrays strings positions slices arrayOps floats casts
      fields shapes effects names numbers signedNumbers bounded floatBits singleRounding manyCalls
      applications recent) do
  print(scope(fn -> call(name, [0]) end))
end

print(for n <- [0, 1, 2_147_483_648, 4_294_967_295], do: call("double", [n]))

alias Leanfran.RT.Integer, as: Int
integers = items(call("integers"))

for x <- integers do
  IO.puts(
    Enum.map_join(integers, " ", fn y ->
      "#{Int.lean_int_land(x, y)} #{Int.lean_int_lor(x, y)} #{Int.lean_int_xor(x, y)}"
    end)
  )

  IO.puts(Enum.map_join([0, 1, 2, 3, 63, 64, 65], " ", &show(Int.lean_int_pow(x, &1))))
end

print([3, 5, 6, signed(0xFFFFFFFFFFFFFFFF)])
{0, text} = scope(fn -> call("fileRoundTrip", ["test-out/file.txt", "hello 🌱"]) end)
print(text)
{0, count} = scope(fn -> call("refRoundTrip", [41]) end)
print(count)
{0, reason} = call("missing", ["test-out/missing/file"])
print(reason)
{0, 0} = call("hello", [literal])
