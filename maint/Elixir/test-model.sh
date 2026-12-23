#!/usr/bin/env bash
# Compare the translation of functions with Elixir: both evaluate the same functions for the same arguments.
set -euo pipefail
source "$(dirname "$0")/env.sh"
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
mkdir -p "$work/project/lib" "$work/lean/LeanElixirLib" "$work/lean/LeanElixirEmbed"
cp lib/leanfran/lean/LeanElixirLib/Elixir.lean "$work/lean/LeanElixirLib/"

cat > "$work/project/lib/ops.ex" <<'ELIXIR'
defmodule Test.Ops do
  @moduledoc "The operations that the translation supports."
  use Leanfran.Verify
  import Bitwise

  @limit 10
  @pair {3, [-1, 2]}

  model :add, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def add(x, y), do: x + y * 3 - -x

  model :quotient, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def quotient(x, y), do: div(x, y)
  model :remainder, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def remainder(x, y), do: x |> rem(y)
  model :floor_div, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def floor_div(x, y), do: Integer.floor_div(x, y)
  model :modulo, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def modulo(x, y), do: x |> Integer.mod(y)

  model :sizes, params: [x: :int, y: :int], returns: {:list, :int}, ensures: [ok: "Facts.any2"]
  def sizes(x, y), do: [abs(x), min(x, y), max(x, y), Kernel.abs(y)]

  model :bits, params: [x: :int, y: :int], returns: {:list, :int}, ensures: [ok: "Facts.any2"]
  def bits(x, y), do: [band(x, y), bor(x, y), bxor(x, y), bnot(x), Bitwise.band(x, -y)]
  model :left, params: [x: :int, n: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def left(x, n), do: bsl(x, n)
  model :right, params: [x: :int, n: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def right(x, n), do: x |> bsr(n)

  model :compare, params: [x: :int, y: :int], returns: {:list, :bool}, ensures: [ok: "Facts.any2"]

  def compare(x, y),
    do: [x < y, x <= y, x > y, x >= y, x == y, x != y, x === y, x !== y, not (x < y)]

  model :texts, params: [a: :string, b: :string], returns: {:list, :bool}, ensures: [ok: "Facts.any2"]
  def texts(a, b), do: [a < b, a == b, a >= b, a == "é\"\\\n😀", "" != b]

  model :truths, params: [a: :bool, b: :bool], returns: {:list, :bool}, ensures: [ok: "Facts.any2"]
  def truths(a, b), do: [a and b, a or b, not a, a == b, a < b, a and (b or not a)]

  # The right operand and the other alternative must not raise.
  model :lazy, params: [x: :int, y: :int], returns: :bool, ensures: [ok: "Facts.any2"]
  def lazy(x, y), do: (y != 0 and div(x, y) > 1) or (y != 3 and rem(x, y - 3) == 0)

  model :order, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def order(x, y), do: hd(positive(x)) + div(x, y)

  defp positive(x) when x > 0, do: [x]
  defp positive(_), do: []

  model :choice, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]

  def choice(x, y) do
    if y == 0 do
      x
    else
      cond do
        x > @limit -> div(x, y)
        x < -@limit or y > 3 -> -x
        true -> elem({x, y, x + y}, 2)
      end
    end
  end

  model :partial, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]

  def partial(x, y) do
    case x do
      0 -> 100
      -7 -> div(100, y)
      n when n > y and is_integer(n) -> n - y
      ^y -> 7
      n when n == 1 when n == 2 -> -n
    end
  end

  model :clauses, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def clauses(x, x), do: 1
  def clauses(0, _), do: 2
  def clauses(x, y) when x > 0 and not (y > 0), do: x * y
  def clauses(3 = x, y), do: x + y
  def clauses(_, 7), do: 5

  # A new binding in an alternative does not change the variable after it.
  model :rebind, params: [x: :int, y: :int], returns: {:prod, :int, :int}, ensures: [ok: "Facts.any2"]

  def rebind(x, y) do
    x = x + 1
    {x, y} = {y, x}

    z =
      if x > y do
        x = x * 2
        y = div(x, y)
        x + y
      else
        x
      end

    x = x - 1
    _ = div(1, z)
    {x + z, y}
  end

  model :pinned, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]

  def pinned(x, y) do
    {^x, z} = {y, x * y}
    {a, [b | _]} = @pair
    z + a * b
  end

  model :lists, params: [xs: {:list, :int}, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def lists([], y), do: y
  def lists([x], y), do: x - y
  def lists([x, y | _], y), do: x
  def lists([3, _ | rest], _), do: length(rest)
  def lists([x | [_ | rest]] = xs, _) when length(xs) < 4, do: x + length(rest)

  model :ends, params: [xs: {:array, :int}], returns: {:prod, :int, {:array, :int}}, ensures: [ok: "Facts.any1"]
  def ends(xs), do: {hd(xs), tl(xs)}

  model :build, params: [xs: {:list, :int}, y: :int], returns: {:list, :int}, ensures: [ok: "Facts.any2"]
  def build(xs, y), do: if(xs == [], do: [y, 1 | xs], else: [y | tl(xs)])

  model :option, params: [x: {:option, :int}, y: :int], returns: {:option, :int}, ensures: [ok: "Facts.any2"]

  def option(x, y) do
    case {x, y} do
      {:none, 0} -> {:some, 0}
      {{:some, a}, b} when a > b -> {:some, a - b}
      {{:some, a}, a} -> :none
      {:none, n} when n > 0 -> :none
    end
  end

  model :except,
    params: [x: {:except, :string, :int}],
    returns: {:except, :string, :int},
    ensures: [ok: "Facts.any1"]

  def except({:ok, x}) when x < 0, do: {:error, "negative"}
  def except({:ok, x}), do: {:ok, x + 1}
  def except({:error, ""}), do: {:ok, 0}
  def except(e), do: e

  model :sign, params: [x: :int], returns: :string, ensures: [ok: "Facts.any1"]

  def sign(x) do
    case order_of(x, 0) do
      :lt -> "less"
      :eq -> "equal"
      :gt -> "greater"
    end
  end

  defp order_of(x, y) when x < y, do: :lt
  defp order_of(x, x), do: :eq
  defp order_of(_, _), do: :gt

  model :flags, params: [a: :bool, x: {:prod, :bool, :int}], returns: :int, ensures: [ok: "Facts.any2"]
  def flags(true, {true, x}), do: x
  def flags(false, {_, 1}), do: 1
  def flags(a, {a, _}), do: 2

  # One helper with two types.
  model :first, params: [xs: {:list, :int}, ts: {:list, :string}], returns: {:prod, :int, :string}, ensures: [ok: "Facts.any2"]
  def first(xs, ts), do: {first_of(xs), first_of(ts)}
  defp first_of([x | _]), do: x

  model :narrow, params: [x: :int8, y: :uint8], returns: :int8, ensures: [ok: "Facts.any2"]
  def narrow(x, y), do: x * 2 - x + y
  model :count, params: [x: :nat], returns: :nat, ensures: [ok: "Facts.any1"]
  def count(x), do: x - 3
  model :counts, params: [xs: {:list, :nat}, y: :int], returns: {:array, :uint8}, ensures: [ok: "Facts.any2"]
  def counts(xs, y), do: [y | xs]
  model :calls, params: [x: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]
  def calls(x, y), do: count(x) + narrow(3, y)
  model :words, params: [x: :uint64, y: :int64], returns: {:prod, :usize, :isize}, ensures: [ok: "Facts.any2"]
  def words(x, y), do: {x + 1, y - 1}
  model :letter, params: [c: :char, s: :string], returns: :char, ensures: [ok: "Facts.any2"]
  def letter(c, s), do: if(c == "é", do: s, else: c)
  model :nothing, params: [u: :unit, x: :int], returns: :unit, ensures: [ok: "Facts.any2"]
  def nothing(:unit = u, x), do: if(x > 0, do: u, else: :unit)
  model :open, params: [], returns: :int, ensures: [ok: "Facts.any0"]
  def open, do: @limit

  model :clamp, params: [x: :int, lo: :int, hi: :int], returns: :int, refines: "Facts.clamp"

  def clamp(x, lo, hi) do
    cond do
      x < lo -> lo
      x > hi -> hi
      true -> x
    end
  end

  model :half, params: [x: :int], returns: :int, refines: "Facts.half", ensures: [small: "Facts.small"]
  def half(x), do: div(x, 2)
  model :next, params: [x: :nat], returns: :nat, refines: "Facts.next"
  def next(x), do: x + 1
  model :wide, params: [x: :uint8], returns: :uint8, refines: "Facts.wide", requires: "Facts.low"
  def wide(x), do: x * 2
  model :size, params: [xs: {:list, :int}], returns: :nat, refines: "Facts.size"
  def size([]), do: 0
  def size([_ | rest]), do: 1 + length(rest)

  # Recursion on a natural number, an integer and a list.
  model :sum_to, params: [n: :nat], returns: :nat, refines: "Facts.sumTo"
  def sum_to(0), do: 0
  def sum_to(n) when n > 0, do: n + sum_to(n - 1)

  model :sum_list, params: [xs: {:list, :int}], returns: :int, refines: "Facts.sumList"
  def sum_list([]), do: 0
  def sum_list([x | rest]), do: x + sum_list(rest)

  model :steps, params: [n: :int, y: :int], returns: :int, ensures: [ok: "Facts.any2"]

  def steps(n, y) do
    if n >= 1 do
      y = y - n
      steps(n - 3, y) * 2
    else
      n + y
    end
  end

  model :count_down, params: [n: :int], returns: {:list, :int}, ensures: [ok: "Facts.any1"]
  def count_down(n), do: count_down(n, [n])
  defp count_down(n, acc) when n > 0 and n != 13, do: count_down(n - 1, [n | acc])
  defp count_down(0, acc), do: acc

  # The type of the result comes from a later clause.
  model :find, params: [xs: {:list, :nat}, y: :int], returns: {:option, :nat}, ensures: [ok: "Facts.any2"]
  def find(xs, y), do: search(xs, y)
  defp search([x | rest], y), do: if(x > y, do: found(rest, x, y), else: search(rest, y))
  defp search([], _), do: :none
  defp found(rest, x, y), do: if(rest == [y], do: :none, else: {:some, x})

  model :pairs, params: [xs: {:list, :int}], returns: {:list, {:prod, :int, :int}}, ensures: [ok: "Facts.any1"]
  def pairs([x, y | rest]), do: [{x, y} | pairs(rest)]
  def pairs([x]), do: [{x, 0}]
  def pairs([]), do: []

  model :take, params: [xs: {:list, :int}, n: :int], returns: {:list, :int}, ensures: [ok: "Facts.any2"]
  def take([x | rest], n) when n > 0, do: [x | take(rest, n - 1)]
  def take(_, n) when n < 60, do: []

  # Loops over ranges and lists.
  model :reduce_to, params: [n: :nat], returns: :nat, refines: "Facts.sumTo"
  def reduce_to(n), do: Enum.reduce(1..n//1, 0, fn x, acc -> acc + x end)

  model :double, params: [xs: {:list, :nat}], returns: {:list, :nat}, refines: "Facts.double"
  def double(xs), do: Enum.map(xs, &(&1 * 2))

  model :ranges, params: [n: :int, s: :int], returns: {:list, :int}, ensures: [ok: "Facts.any2"]

  def ranges(n, s) do
    list = Enum.reduce(n..5//s, [], &[&1 | &2])
    empty = Enum.sum(1..0//1)
    one = 0..0//1 |> Enum.map(fn x -> x + 7 end) |> Enum.sum()
    [Enum.sum(n..-9//-2), Enum.sum(-4..n//3), empty, one | Enum.filter(list, &(rem(&1, 2) == 0))]
  end

  model :loops, params: [xs: {:list, :int}, y: :int], returns: {:list, :int}, ensures: [ok: "Facts.any2"]

  def loops(xs, y) do
    {small, count} =
      Enum.reduce(xs, {[], 0}, fn
        x, {small, count} when x < y -> {[x | small], count}
        _, {small, count} -> {small, count + 1}
      end)

    [count, Enum.reduce(xs, y, &+/2), Enum.reduce(small, 0, &min/2) | Enum.map(small, &next_of/1)]
  end

  defp next_of(x), do: x + 1

  model :failures, params: [xs: {:list, :int}, y: :int], returns: {:list, :int}, ensures: [ok: "Facts.any2"]

  def failures(xs, y) do
    quotients = Enum.map(xs, fn x -> div(y, x) end)
    kept = Enum.filter(quotients, fn 7 -> hd(tl(xs)) == 1; q -> rem(q, y) != 1 end)
    Enum.reduce(kept, [], fn x, acc when x != 3 -> [Integer.mod(x, y - 1) | acc] end)
  end

  model :nested, params: [xs: {:list, :int}, n: :int], returns: {:list, {:list, :int}}, ensures: [ok: "Facts.any2"]
  def nested(xs, n), do: Enum.map(xs, fn x -> Enum.map(0..n//30, fn i -> i * x + sum_list(xs) end) end)
end
ELIXIR

# Lean rejects a recursion that does not terminate, and the translation of the others stays.
cat > "$work/project/lib/endless.ex" <<'ELIXIR'
defmodule Test.Endless do
  use Leanfran.Verify

  model :forever, params: [x: :int], returns: :int, refines: "Facts.half"
  def forever(x), do: forever(x)
  model :below, params: [x: :int], returns: :int, refines: "Facts.half"
  def below(0), do: 0
  def below(x), do: below(x - 1)
  model :up, params: [x: :int], returns: :int, refines: "Facts.half"
  def up(x) when x > 0, do: up(x + 1)
  def up(x), do: x
  model :same_list, params: [xs: {:list, :int}], returns: :int, refines: "Facts.sumList"
  def same_list([]), do: 0
  def same_list([x | rest]), do: same_list([x | rest])
  model :fine, params: [x: :int], returns: :int, refines: "Facts.half"
  def fine(x) when x > 1, do: 1 + fine(x - 2)
  def fine(x), do: div(x, 2)
  model :implicit, params: [x: :nat], returns: :nat, refines: "Facts.sumTo"
  def implicit(x), do: Enum.reduce(1..x, 0, &+/2)
  model :even, params: [x: :int], returns: :bool, ensures: [ok: "Facts.any1"]
  def even(x), do: if(x > 0, do: odd(x - 1), else: true)
  defp odd(x), do: if(x > 0, do: even(x - 1), else: false)
end
ELIXIR

cat > "$work/lean/LeanElixirEmbed/Facts.lean" <<'LEAN'
namespace Facts
def any0 (_ : α) : Bool := true
def any1 (_ : α) (_ : β) : Bool := true
def any2 (_ : α) (_ : β) (_ : γ) : Bool := true
def clamp (x lo hi : Int) : Int := if x < lo then lo else if x > hi then hi else x
def half (x : Int) : Int := x.tdiv 2
def small (x y : Int) : Bool := y.natAbs ≤ x.natAbs
def next (x : Nat) : Nat := x + 1
def low (x : UInt8) : Bool := x < 128
def wide (x : UInt8) : UInt8 := x * 2
def size (xs : List Int) : Nat := xs.length
def sumTo : Nat → Nat
  | 0 => 0
  | n + 1 => sumTo n + (n + 1)
def sumList : List Int → Int
  | [] => 0
  | x :: xs => x + sumList xs
def double (xs : List Nat) : List Nat := xs.map fun x => x * 2
end Facts
LEAN

# The proofs of a user, so that a change of the translation does not break simple ones.
cat > "$work/lean/Proofs.lean" <<'LEAN'
import LeanElixirModels
open LeanElixirModel.Test

theorem clamp : Ops.clamp.obligation.refines := by
  intro x lo hi
  rfl

theorem half : Ops.half.obligation.refines := by
  intro x
  simp [Ops.half, Facts.half]

theorem half_small : Ops.half.obligation.small := by
  intro x
  have h : (x.tdiv 2).natAbs ≤ x.natAbs := by rw [Int.natAbs_tdiv]; exact Nat.div_le_self _ _
  simpa [Ops.half, Facts.small] using h

theorem next : Ops.next.obligation.refines := by
  intro x
  simp only [Ops.next, Facts.next]
  exact Elixir.nat_natCast (x + 1)

theorem wide : Ops.wide.obligation.refines := by
  intro x h
  have h : x.toNat < 128 := by simpa [Facts.low, UInt8.lt_iff_toNat_lt] using h
  simp only [Ops.wide]
  rw [Elixir.uint8_of_range (by omega) (by omega)]
  simp [Facts.wide, ← UInt8.toNat_inj]
  omega

theorem size : Ops.size.obligation.refines := by
  intro xs
  cases xs with
  | nil => rfl
  | cons x rest =>
    simp only [Ops.size]
    rw [Elixir.nat_of_nonneg (by omega)]
    simp only [Facts.size, List.length_cons, Except.ok.injEq]
    omega

-- For every number, without a limit of steps.
theorem sum_to (n : Nat) : Ops.sum_to n = .ok (Facts.sumTo n) := by
  induction n with
  | zero => unfold Ops.sum_to; simp [Facts.sumTo]
  | succ n ih =>
    have pos : (n + 1 : Int) > 0 := by omega
    have ne : (n + 1 : Int) ≠ 0 := by omega
    have pred : (n + 1 : Int) - 1 = n := by omega
    have sum : (n + 1 : Int) + Facts.sumTo n = (Facts.sumTo (n + 1) : Nat) := by simp only [Facts.sumTo]; omega
    unfold Ops.sum_to
    simp [pos, ne, pred, ih, sum]

theorem sum_to_refines : Ops.sum_to.obligation.refines := sum_to

theorem sum_list : Ops.sum_list.obligation.refines := by
  intro xs
  induction xs with
  | nil => rfl
  | cons x rest ih => simp [Ops.sum_list, Facts.sumList, ih]

theorem reduce_to : Ops.reduce_to.obligation.refines := by
  intro n
  have sum (n : Nat) : (List.range n).foldl (fun (acc : Int) (i : Nat) => acc + (1 + (i : Int))) 0 = Facts.sumTo n := by
    induction n with
    | zero => rfl
    | succ n ih => rw [List.range_succ, List.foldl_append, ih]; simp only [List.foldl, Facts.sumTo]; omega
  simp [Ops.reduce_to, List.foldl_map, sum]

theorem double : Ops.double.obligation.refines := by
  intro xs
  have cast : (xs.map fun (x : Nat) => (x : Int) * 2) = xs.map fun x => ((x * 2 : Nat) : Int) := by simp
  simp only [Ops.double, List.map_map, Function.comp_def, cast, Elixir.mapM_natCast, Facts.double]

/-- info: 'sum_to_refines' depends on axioms: [propext, Classical.choice, Quot.sound] -/
#guard_msgs in #print axioms sum_to_refines
LEAN

cat > "$work/driver.exs" <<'ELIXIR'
[work] = System.argv()
alias Leanfran.CLI.{Models, Translate}
file = "lib/ops.ex"
root = Path.join(work, "project")
source = File.read!(Path.join(root, file))
[{ops, _}] = Code.compile_string(source, file)

# The module that Lean rejects in part has files of its own, one for each part.
defmodule Endless do
  def write(work, root, file) do
    source = File.read!(Path.join(root, file))
    functions = Leanfran.CLI.Models.scan_module(%{module: "Test.Endless", line: 1}, nil, source, file)
    scan = %{"functions" => functions}
    blocks = %{"facts" => %{"module" => "LeanElixirEmbed.Facts"}}
    output = Leanfran.CLI.Translate.run(%{"root" => root, "scan" => scan, "blocks" => blocks})

    [{"Test.Endless.implicit", "implicit range step" <> _}, {"Test.Endless.even", even}] =
      for e <- output["errors"], do: {e["id"], e["message"]}

    true = even =~ "mutual recursion is not supported"
    [%{"text" => header, "parts" => parts}] = output["modules"]
    File.mkdir_p!(Path.join(work, "endless"))

    for %{"text" => text, "functions" => [id]} <- parts do
      name = id |> String.split(".") |> List.last()
      File.write!(Path.join([work, "endless", name <> ".lean"]), [header, text])
    end
  end
end

Endless.write(work, root, "lib/endless.ex")

ast = Code.string_to_quoted!(source, columns: true)
functions = Models.scan_module(%{module: "Test.Ops", line: 1, column: 1}, ast, source, file)

# The input and the output pass through JSON, as in the CLI.
payload = %{
  "format" => 1,
  "root" => root,
  "scan" => %{"functions" => functions},
  "blocks" => %{"facts" => %{"module" => "LeanElixirEmbed.Facts"}}
}

json = payload |> Leanfran.Json.encode() |> Leanfran.Json.parse() |> Translate.run() |> Leanfran.Json.encode()
output = Leanfran.Json.parse(json)

for %{"error" => e} = f <- output["functions"], do: IO.puts(:stderr, "#{f["id"]}: #{inspect(e)}")
[] = output["errors"]

for m <- output["modules"] ++ output["aggregates"] do
  path = Path.join([work, "lean", m["path"]])
  File.mkdir_p!(Path.dirname(path))
  File.write!(path, [m["text"], for(p <- m["parts"] || [], do: p["text"])])
end

defmodule Cases do
  import Bitwise
  @ints [-(1 <<< 64) - 1, -(1 <<< 63), -8, -7, -3, -2, -1, 0, 1, 2, 3, 4, 7, 11, 255, 256, 1 <<< 64, (1 <<< 80) + 5]
  @strings ["", "a", "ab", "é", "é\"\\\n😀", "\u{10FFFF}", "\u{FFFF}", "z\0\x7F"]

  # A count of a shift, for which the result is not too large.
  def parameter({:n, :int}), do: Enum.to_list(-70..70//7) ++ [1, 63, 64, -64]
  def parameter({:n, :nat}), do: Enum.to_list(0..40) ++ [300]
  def parameter({:s, :int}), do: Enum.to_list(-3..3)
  def parameter({_, t}), do: values(t)

  def values(:int), do: @ints ++ for(_ <- 1..6, do: random(1 <<< 70)) ++ for(_ <- 1..6, do: random(12))
  def values(:nat), do: Enum.filter(@ints, &(&1 >= 0))
  def values(:bool), do: [true, false]
  def values(:unit), do: [:unit]
  def values(:string), do: @strings
  def values(:char), do: ["a", "é", "\u{10FFFF}", "\n"]
  def values({k, t}) when k in [:list, :array] do
    some = values(t)
    [[] | for(n <- [1, 1, 2, 2, 2, 3, 3, 3, 4, 5], do: for(_ <- 1..n, do: Enum.random(some)))] ++
      if(t == :int, do: [[3, 1], [3, 1, 2], [3, 3, 3, 3], [1, 2], [2, 0, 5], [5, 0, 1, 2]], else: [])
  end
  def values({:option, t}), do: [:none | Enum.map(values(t), &{:some, &1})]
  def values({:prod, a, b}), do: for(x <- values(a), y <- values(b), do: {x, y})
  def values({:except, e, a}), do: Enum.map(values(e), &{:error, &1}) ++ Enum.map(values(a), &{:ok, &1})
  def values(t) do
    {low, high} = range(t)
    Enum.uniq(for(x <- [low, low + 1, high - 1, high, -1, 0, 1, 5], x in low..high, do: x))
  end

  defp random(n), do: :rand.uniform(2 * n) - n

  def range(:nat), do: {0, :infinity}
  def range(t) do
    [_, sign, bits] = Regex.run(~r/\A(u?)(?:int|isize|size)(\d*)\z/, "#{t}")
    bits = if bits == "", do: 64, else: String.to_integer(bits)
    if sign == "u", do: {0, (1 <<< bits) - 1}, else: {-(1 <<< (bits - 1)), (1 <<< (bits - 1)) - 1}
  end

  def arguments(params) do
    all = Enum.reduce(params, [[]], fn p, rows -> for(row <- rows, x <- parameter(p), do: row ++ [x]) end)
    if length(all) > 2000, do: Enum.take_random(all, 2000), else: all
  end

  # The words of an argument, which the oracle reads.
  def words(:unit, _), do: []
  def words(:bool, x), do: [if(x, do: 1, else: 0)]
  def words(t, s) when t in [:string, :char] do
    list = String.to_charlist(s)
    if t == :char, do: list, else: [length(list) | list]
  end
  def words({k, t}, xs) when k in [:list, :array], do: [length(xs) | Enum.flat_map(xs, &words(t, &1))]
  def words({:option, _}, :none), do: [0]
  def words({:option, t}, {:some, x}), do: [1 | words(t, x)]
  def words({:prod, a, b}, {x, y}), do: words(a, x) ++ words(b, y)
  def words({:except, e, _}, {:error, x}), do: [0 | words(e, x)]
  def words({:except, _, a}, {:ok, x}), do: [1 | words(a, x)]
  def words(_, x), do: [x]

  # The text of a result, or :range for a value outside its type.
  def show(:int, x), do: "#{x}"
  def show(:bool, x), do: "#{x}"
  def show(:unit, :unit), do: "unit"
  def show(:string, s), do: "s[#{s |> String.to_charlist() |> Enum.map_join(", ", &Integer.to_string/1)}]"
  def show(:char, s), do: if(length(String.to_charlist(s)) == 1, do: show(:string, s), else: throw(:range))
  def show({k, t}, xs) when k in [:list, :array], do: "[#{Enum.map_join(xs, ", ", &show(t, &1))}]"
  def show({:option, _}, :none), do: "none"
  def show({:option, t}, {:some, x}), do: "some #{show(t, x)}"
  def show({:prod, a, b}, {x, y}), do: "(#{show(a, x)}, #{show(b, y)})"
  def show({:except, e, _}, {:error, x}), do: "error #{show(e, x)}"
  def show({:except, _, a}, {:ok, x}), do: "ok #{show(a, x)}"
  def show(t, x) do
    {low, high} = range(t)
    if x >= low and x <= high, do: "#{x}", else: throw(:range)
  end

  def run(type, fun) do
    show(type, fun.())
  rescue
    ArithmeticError -> "badarith"
    MatchError -> "noMatch"
    ArgumentError -> "badarg"
    FunctionClauseError -> "functionClause"
    CaseClauseError -> "caseClause"
  catch
    :range -> "range"
  end
end

:rand.seed(:exsss, {17, 6, 91})
ranges = for a <- [-3, 0, 1, 5], b <- [-4, 0, 1, 6], s <- [-3, -1, 0, 1, 2], do: {a, b, s}

rows =
  for %{name: name, params: params, returns: returns} <- ops.__leanfran_models__() do
    arguments = Cases.arguments(params)
    # A value outside the types of a callee has no result in Lean.
    arguments = if name == :calls, do: Enum.filter(arguments, fn [x, y] -> x >= 3 and y in 0..124 end), else: arguments
    expected = for a <- arguments, do: "#{name} #{Cases.run(returns, fn -> apply(ops, name, a) end)}\n"
    input = for a <- arguments, do: [name | Enum.zip_with(params, a, fn {_, t}, x -> Cases.words(t, x) end)]
    reads = Enum.map_join(params, "", fn {n, _} -> "let #{n} ← read; " end)
    call = Enum.map_join(params, "", fn {n, _} -> " #{n}" end)
    lean = "| \"#{name}\" => do #{reads}return show_ (LeanElixirModel.Test.Ops.#{name}#{call})"
    {expected, input, lean}
  end

expected = for {a, b, s} <- ranges, do: "range #{Cases.run({:list, :int}, fn -> Enum.to_list(Range.new(a, b, s)) end)}\n"
File.write!(Path.join(work, "expected"), [Enum.map(rows, &elem(&1, 0)), expected])

ranges = for {a, b, s} <- ranges, do: ["range", a, b, s]
input = Enum.flat_map(rows, &elem(&1, 1)) ++ ranges
File.write!(Path.join(work, "input"), Enum.map(input, &[&1 |> List.flatten() |> Enum.join(" "), "\n"]))

File.write!(Path.join(work, "lean/Oracle.lean"), """
import LeanElixirModels

class Show (α : Type) where
  text : α → String
export Show (text)
def items [Show α] (xs : List α) : String := "[" ++ ", ".intercalate (xs.map text) ++ "]"
instance : Show Int := ⟨toString⟩
instance : Show Nat := ⟨toString⟩
instance : Show Bool := ⟨toString⟩
instance : Show Unit := ⟨fun _ => "unit"⟩
instance : Show String := ⟨fun s => "s" ++ items (s.toList.map Char.toNat)⟩
instance : Show Char := ⟨fun c => text (String.singleton c)⟩
instance : Show Int8 := ⟨toString⟩
instance : Show UInt8 := ⟨toString⟩
instance : Show ISize := ⟨toString⟩
instance : Show USize := ⟨toString⟩
instance [Show α] : Show (List α) := ⟨items⟩
instance [Show α] : Show (Array α) := ⟨fun xs => items xs.toList⟩
instance [Show α] : Show (Option α) := ⟨fun | none => "none" | some x => "some " ++ text x⟩
instance [Show α] [Show β] : Show (α × β) := ⟨fun (a, b) => "(" ++ text a ++ ", " ++ text b ++ ")"⟩
instance [Show ε] [Show α] : Show (Except ε α) := ⟨fun | .error e => "error " ++ text e | .ok x => "ok " ++ text x⟩

def failure : Elixir.Exc → String
  | .badarith => "badarith" | .noMatch => "noMatch" | .range => "range" | .badarg => "badarg"
  | .functionClause => "functionClause" | .caseClause => "caseClause"

def show_ [Show α] : Elixir.M α → String
  | .ok x => text x
  | .error e => failure e

/-- The arguments of a function, as a list of integers. -/
abbrev Input := StateM (List Int)
def word : Input Int := modifyGet fun | [] => (0, []) | x :: rest => (x, rest)
class Read (α : Type) where
  read : Input α
export Read (read)
def many [Read α] : Input (List α) := do (List.replicate (← word).toNat ()).mapM fun _ => read
def character : Input Char := (fun x => Char.ofNat x.toNat) <$> word
instance : Read Int := ⟨word⟩
instance : Read Nat := ⟨Int.toNat <$> word⟩
instance : Read Bool := ⟨(fun x => x == 1) <$> word⟩
instance : Read Unit := ⟨pure ()⟩
instance : Read Char := ⟨character⟩
instance : Read String := ⟨do String.ofList <$> (List.replicate (← word).toNat ()).mapM fun _ => character⟩
instance : Read Int8 := ⟨Int8.ofInt <$> word⟩
instance : Read Int64 := ⟨Int64.ofInt <$> word⟩
instance : Read UInt8 := ⟨(fun x => UInt8.ofNat x.toNat) <$> word⟩
instance : Read UInt64 := ⟨(fun x => UInt64.ofNat x.toNat) <$> word⟩
instance [Read α] : Read (List α) := ⟨many⟩
instance [Read α] : Read (Array α) := ⟨List.toArray <$> many⟩
instance [Read α] : Read (Option α) := ⟨do if (← word) == 0 then return none else some <$> read⟩
instance [Read α] [Read β] : Read (α × β) := ⟨do return (← read, ← read)⟩
instance [Read ε] [Read α] : Read (Except ε α) := ⟨do if (← word) == 0 then .error <$> read else .ok <$> read⟩

def evaluate : String → Input String
  #{Enum.map_join(rows, "\n  ", &elem(&1, 2))}
  | "range" => do return show_ (Elixir.rangeStep (← word) (← word) (← word))
  | name => return s!"unknown function {name}"

def main (args : List String) : IO Unit := do
  for line in ← IO.FS.lines args.head! do
    let words := line.splitOn " "
    IO.println s!"{words.head!} {(evaluate words.head!).run' (words.tail.map String.toInt!)}"
""")
ELIXIR

elixir -pa "$ebin" "$work/driver.exs" "$work"
export LEAN_PATH="$work/lean"
cd "$work/lean"
for module in LeanElixirLib/Elixir LeanElixirEmbed/Facts LeanElixirModel/Project LeanElixirModels Proofs; do
    # A proof with `sorry` or a warning of the generated module is an error, too.
    lean -DwarningAsError=true -o "$module.olean" "$module.lean"
done
# Each part is independent of the others.
pids=()
for name in forever below up same_list fine; do
    lean "$work/endless/$name.lean" > "$work/endless/$name.out" 2>&1 & pids+=($!)
done
accepted=()
for i in "${!pids[@]}"; do
    names=(forever below up same_list fine)
    if wait "${pids[i]}"; then accepted+=("${names[i]}"); fi
done
if [[ ${accepted[*]} != fine ]]; then
    echo "test-model.sh: Lean accepts ${accepted[*]:-nothing}, expected only fine" >&2
    cat "$work"/endless/*.out >&2
    exit 1
fi
for name in forever below up same_list; do
    grep -Eq 'error.*(fail to show termination|omega|structural recursion|termination)' "$work/endless/$name.out" ||
        { cat "$work/endless/$name.out" >&2; exit 1; }
done
lean --run Oracle.lean "$work/input" > "$work/actual" || { head -20 "$work/actual"; exit 1; }
cmp "$work/expected" "$work/actual" || { diff -u "$work/expected" "$work/actual" | cut -c1-300 | head -40; exit 1; }
echo "test-model.sh: $(wc -l < "$work/expected") results equal those of Elixir"
