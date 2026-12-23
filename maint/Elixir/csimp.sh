# Sourced by maint/test-csimp.sh in a fresh temporary project.
source "$root/maint/block-project.sh"

moved_range='range 1152921504606847978 9007199254741992 1001'
# The translation has no access to the fields of a structure.
structure='structure Point where
  x : Int
  y : Int'
[[ $sums == *"$structure"*'p.x + p.y'* ]] || fail 'the definitions of the blocks changed'
sums=${sums/"$structure"/abbrev Point := Int × Int}
sums=${sums/p.x + p.y/p.1 + p.2}
# It also has no concatenation of strings.
other='def label (name : String) : String := if name == "a" then "<a>" else name

def labels (name : String) : String := label name ++ label name'

# elixir_module <file> <module> <block> <Lean> [functions]
elixir_module() {
    printf 'defmodule %s do\n  use Leanfran\n  use Leanfran.Verify\n\n  lean :%s, ~S"""\n%s\n"""\n%s\nend\n' \
        "$2" "$3" "$4" "${5:-}" >"$1"
}

functions() {
    local d='' sum=0 extra=''
    [[ $1 != offset ]] || d=' + 1000' sum=1000
    [[ $1 != late ]] || extra='  def sum_to(n) when n > 100, do: n + 1 + sum_to(n - 1)'
    # Mix compares the times of files in seconds.
    sleep 1.1
    elixir_module lib/sums.ex App.Sums spec "$sums" "
  model :sum_to, params: [n: :nat], returns: :nat, refines: \"sumTo\"
  def sum_to(0), do: $sum
$extra
  def sum_to(n) when n > 0, do: n + sum_to(n - 1)

  model :first_or, params: [xs: {:list, :int}, d: :int], returns: :int, refines: \"firstOr\"
  def first_or([], d), do: d$d
  def first_or([x | _], _), do: x$d

  model :norm, params: [p: {:prod, :int, :int}], returns: :int, refines: \"norm\"
  def norm({x, y}), do: x + y$d

  model :succ, params: [x: :int], returns: :int, refines: \"succ\"
  def succ(x), do: x + 1$d"
    elixir_module lib/use.ex App.Use use "import LeanElixirEmbed.lib.spec

$uses"
    elixir_module lib/other.ex App.Other other "$other" '
  model :label, params: [name: :string], returns: :string, refines: "label"
  def label(name), do: if(name == "a", do: "<a>", else: name)'
}

calling() {
    sed -i.bak '$d' lib/sums.ex
    rm lib/sums.ex.bak
    cat >>lib/sums.ex <<'EX'

  model :calls, params: [n: :nat], returns: :nat, refines: "calls"
  def calls(n), do: Spec.twice(n) + 1
end
EX
}

proofs() {
    cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanElixirModels

namespace LeanElixirModel.App.Sums

-- For every number, without a limit of steps.
theorem sum_to.proof.refines : sum_to.obligation.refines := by
  intro n
  induction n with
  | zero => unfold sum_to; simp [sumTo]
  | succ n ih =>
    have pos : (n + 1 : Int) > 0 := by omega
    have ne : (n + 1 : Int) ≠ 0 := by omega
    have pred : (n + 1 : Int) - 1 = n := by omega
    have sum : (n + 1 : Int) + sumTo n = (sumTo (n + 1) : Nat) := by simp only [sumTo]; omega
    unfold sum_to
    simp [pos, ne, pred, ih, sum]

theorem first_or.proof.refines : first_or.obligation.refines := by
  intro xs d
  cases xs <;> rfl

theorem norm.proof.refines : norm.obligation.refines := fun _ => rfl

theorem succ.proof.refines : succ.obligation.refines := fun _ => rfl

end LeanElixirModel.App.Sums

theorem LeanElixirModel.App.Other.label.proof.refines : LeanElixirModel.App.Other.label.obligation.refines := by
  intro name
  simp only [LeanElixirModel.App.Other.label, _root_.label]
  split <;> simp_all
LEAN
}

# elixir_run <file>: compiles the project and runs a script.
elixir_run() {
    mix compile --warnings-as-errors >&2 || return
    mix run --no-compile "$1"
}

program() {
    cat >program.exs <<'EX'
alias App.Other.Lean.Other
alias App.Sums.Lean.Spec
alias App.Use.Lean.Use
import Bitwise
print = &IO.puts(Enum.join(&1, " "))

print.(["sumTo", Spec.sum_to(10), Spec.twice(10), Use.thrice(10)])
print.(["firstOr", Spec.first_or([7, 8], 3), Spec.first_twice([], 3)])
print.(["norm", Spec.norm({1, 2}), Spec.norm_twice({1, 2})])
print.(["succ", Spec.succ(41), Spec.succ_twice(40)])
print.(["range", Spec.succ((1 <<< 60) + 1), Spec.succ((1 <<< 53) - 1), Spec.first_or([1], (1 <<< 60) + 1)])
print.(["label", Other.label("a"), Other.labels("a")])
EX
    elixir_run program.exs
}

# random_tests <Elixir>: the failures that the script prints.
random_tests() {
    printf '%s\n' "$1" >models.exs
    elixir_run models.exs 2>models.txt || { cat models.txt >&2; return 1; }
    sed -nE 's/^(App\..*) \(seed.*/\1/p' models.txt
}

# The inputs of a random test reach 2^64, and the replaced sum_to cannot have a `requires`, so a loop over small
# numbers compares it with the definition of the random tests.
models() {
    random_tests 'for f <- [:first_or, :norm, :succ], do: App.Sums.check_model(f)
App.Other.check_models()
{spec, [:nat], :nat} = App.Sums.Lean.Spec.__leanfran_specs__()["sumTo"]
if n = Enum.find(0..200, &(spec.(&1) != App.Sums.sum_to(&1))),
  do: IO.puts(:stderr, "App.Sums.sum_to [refines]: mismatch (seed 0, run #{n})")'
}

typed() {
    local d=''
    [[ $1 != offset ]] || d=' + 1000'
    [[ $1 != negative ]] || d=' - 1000'
    sleep 1.1
    elixir_module lib/types.ex App.Types types "$typed" "
  model :whole, params: [x: :nat], returns: :int, refines: \"types.whole\"
  def whole(x), do: x$d

  model :wrapped, params: [x: :int], returns: :int, refines: \"types.wrapped\"
  def wrapped(x), do: x$d

  model :unwrapped, params: [x: :int], returns: :int, refines: \"types.unwrapped\"
  def unwrapped(x), do: x$d

  model :optional, params: [x: :int], returns: {:option, :int}, refines: \"types.optional\"
  def optional(x), do: {:some, x$d}

  model :nested, params: [x: {:option, :int}], returns: :bool, refines: \"types.nested\"
  def nested(:none), do: false
  def nested({:some, _}), do: true

  model :counted, params: [xs: {:list, :int}], returns: :nat, refines: \"types.counted\"
  def counted(xs), do: length(xs)$d

  model :small, params: [x: :int], returns: :int, refines: \"types.small\"
  def small(x), do: x + 1$d"
}

typed_proofs() {
    cat >lean/Proofs/Types.lean <<'LEAN'
import LeanElixirModels

namespace LeanElixirModel.App.Types

theorem whole.proof.refines : whole.obligation.refines := by
  intro x
  have h : ¬ (x : Int) < 0 := by omega
  simp [whole, types.whole, h]

theorem wrapped.proof.refines : wrapped.obligation.refines := fun _ => rfl
theorem unwrapped.proof.refines : unwrapped.obligation.refines := fun _ => rfl
theorem optional.proof.refines : optional.obligation.refines := fun _ => rfl
theorem nested.proof.refines : nested.obligation.refines := by
  intro x
  cases x <;> rfl
theorem counted.proof.refines : counted.obligation.refines := by
  intro xs
  simp [counted, types.counted]
theorem small.proof.refines : small.obligation.refines := fun _ => rfl

end LeanElixirModel.App.Types
LEAN
}

typed_program() {
    cat >typed.exs <<'EX'
alias App.Types.Lean.Types
IO.puts("whole #{Types.types_whole_of(5)}")
IO.puts("wrapped #{Types.types_wrapped_of(5)}")
IO.puts("unwrapped #{Types.types_unwrapped_of(5)}")
IO.puts("optional #{Types.types_optional(5)}")
IO.puts("nested #{Types.types_nested_of(false)}")
IO.puts("counted #{Types.types_counted([7, 8])}")
IO.puts("small #{Types.types_small(5)}")
EX
    elixir_run typed.exs
}
# Lean has another `optional`.
typed="namespace types
${typed/def whole/@[noinline] def whole}

def wholeOf (x : Int) : Int := whole x
end types"

wrong_functions() {
    sleep 1.1
    elixir_module lib/wrong.ex App.Wrong wrong "$wrong" '
  model :text, params: [x: :int], returns: :bool, refines: "text"
  def text(x), do: x == 0

  model :words, params: [x: :int], returns: :int, refines: "words"
  def words(x), do: x

  model :two, params: [x: :int], returns: :int, refines: "two"
  def two(x), do: x

  model :held, params: [x: :int], returns: :int, ensures: [holds: "holds"]
  def held(x), do: x

  model :asked, params: [x: :int], returns: :int, refines: "fine", requires: "allowed"
  def asked(x), do: x

  model :fine, params: [x: :int], returns: :int, refines: "fine"
  def fine(x), do: x'
}

wrong_rows() { printf 'App.Wrong.%s\n' "$@"; }
typed_models() { random_tests "for m <- [App.Types, App.Wrong], do: m.check_models()"; }
typed_failures='App.Types.wrapped [refines]: mismatch
App.Types.unwrapped [refines]: the spec failed
App.Types.optional [refines]: mismatch
App.Types.nested [refines]: the spec failed'
rows() { printf 'lib.%s' "$1"; }
function_rows() {
    local file=${1^} name=${2/sumTo/sum_to}
    printf 'App.%s.%s' "$file" "${name/firstOr/first_or}"
}

# What a bridge does when the function changes after the generation, in a project of its own.
bridges() {
    mkdir -p bridges/lib bridges/lean/Proofs
    cp leanfran.toml mix.exs bridges/
    cd bridges
    # Lean compiles the callers of keep, which does not use its first argument, to calls of a function without that
    # argument. Only the public function is replaced then, so the callers of pick show the replacement of a call.
    # host <contract of next> <body of next> <body of keep>
    host() {
        sleep 1.1
        elixir_module lib/calc.ex App.Calc facts '@[noinline] def Calc.next (x : Int) : Int := x + 1
def Calc.nextTwice (x : Int) : Int := Calc.next (Calc.next x)
def Calc.nextAll (xs : List Int) : List Int := xs.map Calc.next
structure Point where
  x : Int
  y : UInt8
@[noinline] def Calc.keep (_ : Unit) (p : Option Point) : Option Point := p
@[noinline] def Calc.pick (b : Bool) (p : Option Point) : Option Point := if b then p else none
def Calc.pickTwice (p : Option Point) : Option Point := Calc.pick true (Calc.pick true p)
structure Positive where
  value : Nat
  positive : value > 0
@[noinline] def Calc.positive (p : Positive) : Positive := p
@[noinline] def Calc.read (x : Int) : IO Int := pure x' "
$1
$2

  model :keep, params: [u: :unit, p: {:option, {:named, \"Point\"}}], returns: {:option, {:named, \"Point\"}}, refines: \"Calc.keep\"
  def keep(_, p), do: $3

  model :pick, params: [b: :bool, p: {:option, {:named, \"Point\"}}], returns: {:option, {:named, \"Point\"}}, refines: \"Calc.pick\"
  def pick(b, p), do: if(b, do: $3, else: :none)

  model :positive, params: [p: {:named, \"Positive\"}], returns: {:named, \"Positive\"}, refines: \"Calc.positive\"
  def positive(p), do: p"
    }
    model='  model :next, params: [x: :int], returns: :int, refines: "Calc.next"'
    host "$model" '  def next(x), do: x + 1' p
    cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanElixirModels
namespace LeanElixirModel.App.Calc
theorem next.proof.refines : next.obligation.refines := fun _ => rfl
theorem keep.proof.refines : keep.obligation.refines := fun _ _ => rfl
theorem pick.proof.refines : pick.obligation.refines := by intro b p; cases b <;> rfl
theorem positive.proof.refines : positive.obligation.refines := fun _ => rfl
end LeanElixirModel.App.Calc
LEAN
    expect 0 sync
    if grep -q 'RT.Bridge' lib/_lean/facts.ex; then fail 'an unproved replacement'; fi
    expect 0 check --require proved
    [[ $(grep -c 'RT.Bridge.call' lib/_lean/facts.ex) == 3 ]] || fail 'the replacements of next, keep and pick'
    if grep -q '"spec": "Calc.positive"' leanfran.lock; then fail 'a replacement of a type with a condition'; fi

    # script <what> <Elixir>: asserts that the script passes.
    script() {
        { printf 'import ExUnit.Assertions\nalias App.Calc.Lean.Facts\nalias Facts.Point\n'; cat; } >script.exs
        elixir_run script.exs >out 2>err || fail "$1"
    }
    script 'the replaced functions' <<'EX'
assert Facts.calc_next_twice(5) == 7
assert Facts.calc_next_all([1, 2]) == [2, 3]
point = {:some, Point.new(x: 1, y: 2)}
assert Facts.calc_keep(:unit, point) == point
assert Facts.calc_keep(:unit, :none) == :none
assert Facts.calc_pick_twice(point) == point
specs = Facts.__leanfran_specs__()
assert %{"Calc.next" => {next, [:int], :int}, "Calc.keep" => {keep, [:unit, {:option, _}], {:option, _}}} = specs
assert next.(1) == 2 and is_function(keep, 2)
refute Map.has_key?(specs, "Calc.read")
assert App.Calc.check_models()
EX

    host "${model/:int/:int8}" '  def next(x), do: x + 1000' '{:some, %{elem(p, 1) | x: 7}}'
    script 'a function that changed, with a smaller type' <<'EX'
assert Facts.calc_next_twice(5) == 1006
assert Facts.calc_next_twice(127) == 1128
assert Facts.calc_next_twice(128) == 130
assert Facts.calc_next_all([-129, -128]) == [-128, 872]
assert {:some, %Point{x: 7, y: 2}} = Facts.calc_keep(:unit, {:some, Point.new(x: 1, y: 2)})
assert {:some, %Point{x: 7, y: 2}} = Facts.calc_pick_twice({:some, Point.new(x: 1, y: 2)})
# The random tests still compare with the Lean bodies.
{next, _, _} = Facts.__leanfran_specs__()["Calc.nextTwice"]
assert next.(5) == 7
refute App.Calc.check_model(:next)
EX
    grep -Fq 'App.Calc.next [refines]: mismatch (seed 1, run 0)' err || fail 'the random test of a replaced definition'

    host "$model" '  def next(x), do: if(x > 5, do: raise("host exception"), else: "text")' '{:some, %{elem(p, 1) | y: 256}}'
    script 'the errors of a function' <<'EX'
assert_raise RuntimeError, "host exception", fn -> Facts.calc_next_twice(6) end
error = assert_raise Leanfran.ValidationError, fn -> Facts.calc_next_twice(5) end
assert error.path == "$result"
error = assert_raise Leanfran.ValidationError, fn -> Facts.calc_keep(:unit, {:some, Point.new(x: 1, y: 2)}) end
assert error.path == "$result.value.y"
EX

    host '' '' p
    script 'a missing function' <<'EX'
assert_raise UndefinedFunctionError, fn -> Facts.calc_next_twice(5) end
EX
    expect 1 status
    grep -Fxq 'lib.facts: stale' out || fail 'the block without a function'
    expect 0 sync
    if grep -q ':next,' lib/_lean/facts.ex; then fail 'a replacement by a missing function'; fi
    script 'the program without the replacement' <<'EX'
assert Facts.calc_next_twice(5) == 7
EX
}
bridges &
bridges=$!
finish() { wait "$bridges" || exit 1; }
