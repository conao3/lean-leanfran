/-! The meaning of the Python operations the translated functions use (`leanfran check`).

Failing operations (indexing, `//`, `%`, `raise`, `while`) return `Py.M α = Except Py.Exc α`.
Python's `int` is `Int`; `//` and `%` round towards negative infinity (`Int.fdiv`, `Int.fmod`). -/

namespace Py

/-- How a translated function fails: an exception, or a `while` loop that does not end. -/
inductive Exc where
  | indexError
  | zeroDivisionError
  | assertionError
  | valueError (msg : String)
  | other (name : String)
  | nonTermination
  deriving Repr, DecidableEq

abbrev M := Except Exc

/-- `xs[i]`, with Python's negative indices. -/
def getItem (xs : List α) (i : Int) : M α :=
  let j := if i < 0 then i + xs.length else i
  if 0 ≤ j then
    match xs[j.toNat]? with
    | some v => pure v
    | none => throw .indexError
  else throw .indexError

/-- `a // b`. -/
def floordiv (a b : Int) : M Int := if b = 0 then throw .zeroDivisionError else pure (Int.fdiv a b)

/-- `a % b`. -/
def mod (a b : Int) : M Int := if b = 0 then throw .zeroDivisionError else pure (Int.fmod a b)

/-- `range(a, b)`. -/
def range (a b : Int) : List Int := (List.range (b - a).toNat).map fun (k : Nat) => a + (k : Int)

def abs (a : Int) : Int := if a < 0 then -a else a

/-- `min(a, b)` of `float`: the first argument unless the second one is smaller. -/
def minFloat (a b : Float) : Float := if b < a then b else a

/-- `max(a, b)` of `float`: the first argument unless the second one is larger. -/
def maxFloat (a b : Float) : Float := if b > a then b else a

def len (xs : List α) : Int := xs.length

def strLen (s : String) : Int := s.length

/-- `a in xs`. -/
def isIn [BEq α] (a : α) (xs : List α) : Bool := xs.contains a

/-- `s in t`. -/
def strIn (s t : String) : Bool := t.contains s

def sum (xs : List Int) : Int := xs.foldl (· + ·) 0

/-- The loop `while True`: `for _ in Py.loop do`. -/
structure Loop where

def loop : Loop := {}

/-- `n` rounds of a loop, `none` when it goes on after them. -/
def Loop.rounds (f : Unit → β → M (ForInStep β)) : Nat → β → M (Option β)
  | 0, _ => pure none
  | n + 1, b =>
    match f () b with
    | .ok (.done b) => pure (some b)
    | .ok (.yield b) => rounds f n b
    | .error e => throw e

/-- The loop fails with `nonTermination` when it does not end. -/
partial def Loop.run (f : Unit → β → M (ForInStep β)) (b : β) : M β :=
  match f () b with
  | .ok (.done b) => pure b
  | .ok (.yield b) => run f b
  | .error e => throw e

open Classical in
@[implemented_by Loop.run]
def Loop.iterate (f : Unit → β → M (ForInStep β)) (b : β) : M β :=
  if h : ∃ n, Loop.rounds f n b ≠ pure none then
    match Loop.rounds f h.choose b with
    | .ok (some b) => pure b
    | .ok none => throw .nonTermination
    | .error e => throw e
  else throw .nonTermination

instance : ForIn M Loop Unit where
  forIn _ b f := Loop.iterate f b

theorem Loop.iterate_of_rounds {f : Unit → β → M (ForInStep β)} {n : Nat} {b : β} {r : M (Option β)}
    (h : Loop.rounds f n b = r) (hr : r ≠ pure none) :
    Loop.iterate f b = r.bind fun | some b => pure b | none => throw .nonTermination := by
  have step : ∀ (m k : Nat) (b : β), Loop.rounds f m b ≠ pure none → Loop.rounds f (m + k) b = Loop.rounds f m b := by
    intro m
    induction m with
    | zero => intro k b h; exact absurd rfl h
    | succ m ih =>
      intro k b h
      rw [Nat.add_right_comm]
      simp only [Loop.rounds] at h ⊢
      split <;> simp_all
  have ex : ∃ n, Loop.rounds f n b ≠ pure none := ⟨n, h ▸ hr⟩
  have same : Loop.rounds f ex.choose b = r := by
    rw [← h]
    rcases Nat.le_total ex.choose n with le | le
    · rw [← step _ (n - ex.choose) b ex.choose_spec, Nat.add_sub_cancel' le]
    · rw [← step n (ex.choose - n) b (h ▸ hr), Nat.add_sub_cancel' le]
  simp only [Loop.iterate, dite_eq_left ex, same]
  match r with
  | .ok (some _) => rfl
  | .ok none => rfl
  | .error _ => rfl

/-- One round of a loop. -/
theorem Loop.forIn_eq (f : Unit → β → M (ForInStep β)) (b : β) :
    forIn loop b f = f () b >>= fun
      | .done b => pure b
      | .yield b => forIn loop b f := by
  show Loop.iterate f b = f () b >>= fun
    | .done b => pure b
    | .yield b => Loop.iterate f b
  rw [show (f () b >>= _) = Except.bind (f () b) _ from rfl]
  cases hf : f () b with
  | error e => exact Loop.iterate_of_rounds (n := 1) (r := .error e) (by simp [Loop.rounds, hf]; rfl) nofun
  | ok s =>
    cases s with
    | done c => exact Loop.iterate_of_rounds (n := 1) (r := .ok (some c)) (by simp [Loop.rounds, hf]; rfl) nofun
    | yield c =>
      by_cases ex : ∃ n, Loop.rounds f n c ≠ pure none
      · have hr := ex.choose_spec
        have h : Loop.rounds f (ex.choose + 1) b = Loop.rounds f ex.choose c := by simp only [Loop.rounds, hf]
        show Loop.iterate f b = Loop.iterate f c
        rw [Loop.iterate_of_rounds h hr, Loop.iterate_of_rounds rfl hr]
      · have more : ∀ n, Loop.rounds f n b = pure none := by
          intro n
          cases n with
          | zero => rfl
          | succ n =>
            simp only [Loop.rounds, hf]
            exact Classical.byContradiction fun h => ex ⟨n, h⟩
        have diverges : ¬∃ n, Loop.rounds f n b ≠ pure none := fun ⟨n, h⟩ => h (more n)
        show Loop.iterate f b = Loop.iterate f c
        simp only [Loop.iterate, dite_eq_right ex, dite_eq_right diverges]

@[simp] theorem range_mem (a b i : Int) : i ∈ range a b ↔ a ≤ i ∧ i < b := by
  simp only [range, List.mem_map, List.mem_range]
  constructor
  · rintro ⟨k, hk, rfl⟩; omega
  · intro h; exact ⟨(i - a).toNat, by omega, by omega⟩

end Py
