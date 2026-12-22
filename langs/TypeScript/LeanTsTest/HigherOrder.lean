import Std.Data.HashMap

/-! Higher-order / closure / typeclass / exception coverage targets for the
leanfran CLI. Kept in a library module so their IR is persisted in the `.olean`
and visible to `Lean.IR.findEnvDecl` on re-import. These exercise emitter paths
that the first-order Vectors functions never reach: `pap`/`ap`/closure capture
(`lean_apply`), monomorphized higher-order `List`/`Array` combinators, Monad
dictionary passing, the `Except` error channel, and `Std.HashMap`. -/

namespace LeanTsTest.HigherOrder

-- C1 higher-order + lambdas: forces a `pap` closure constant + `ap`/lean_apply.
def applyTwice (f : Nat → Nat) (x : Nat) : Nat := f (f x)
def hofApply : Nat := applyTwice (fun n => n * 2 + 1) 5
def listMapLam (xs : List Nat) : List Nat := xs.map (fun n => n + 10)
def listFilterLam (xs : List Nat) : List Nat := xs.filter (fun n => n % 2 == 0)
def listFoldlLam (xs : List Nat) : Nat := xs.foldl (fun a b => a * 10 + b) 0
def arrMapLam (xs : Array Nat) : Array Nat := xs.map (fun n => n * n)

-- C2 escaping nested closure capturing an outer var: a real captured `pap` that
-- is returned, stored in a list, and applied later through a variable. This is
-- the under/over-application-sensitive path: each `makeAdder n` is a 1-arg
-- closure (arity 2 worker, 1 captured), applied with exactly 1 arg later.
def makeAdder (n : Nat) : Nat → Nat := fun m => m + n
def applyAdders (x : Nat) : Nat :=
  let fs := [makeAdder 1, makeAdder 10, makeAdder 100]
  (fs.map (fun f => f x)).foldl (· + ·) 0

-- Curried application split across calls: `g` is the result of a partial app,
-- applied separately. Forces under-application (build a closure) then a second
-- application (saturate). `add3` is arity 3; `add3 a` under-applies.
def add3 (a b c : Nat) : Nat := a + b + c
def currySplit (x : Nat) : Nat :=
  let g := add3 x          -- under-application: closure capturing x, needs 2 more
  let h := g 100           -- under-application again: closure needs 1 more
  h 7                      -- saturate

-- C3 typeclass / Monad dictionary: one generic fn instantiated at two monads
-- forces a real dictionary ctor + projection + `lean_apply` on the bind field.
def twiceM {m : Type → Type} [Monad m] (act : m Nat) : m Nat := do
  let a ← act; let b ← act; pure (a + b)
def optSeq : Option Nat := twiceM (some 21)
def exSeq : Except String Nat := twiceM (.ok 21)
def fmapList (xs : List Nat) : List Nat := Functor.map (· + 1) xs

-- C5 exceptions / Except: clean ok/error ctors and a closed-term error string.
def safeDiv (a b : Nat) : Except String Nat :=
  if b == 0 then .error "div0" else .ok (a / b)
def safeDivStr (a b : Nat) : String :=
  match safeDiv a b with | .ok v => s!"ok {v}" | .error e => s!"err {e}"

-- C6 closure-boundary tail calls: a worker passed an indirect "step" function it
-- applies in tail position. `runWith` applies its `f` argument in tail position
-- (an `.ap`, not a statically-known `.fap`), and `f` here is a self-recursive
-- closure, so the loop drives a deep tail `.ap` chain. The non-trampolined apply
-- path stacks one JS frame per step and overflows; the apply-thunk flattens it.
partial def cpsLoop (f : Nat → Nat → Nat) (n acc : Nat) : Nat :=
  match n with
  | 0 => acc
  | m+1 => f m acc
partial def runStep (n acc : Nat) : Nat :=
  cpsLoop (fun m a => runStep m (a + 1)) n acc
def cpsCount (n : Nat) : Nat := runStep n 0

-- Continuation-passing accumulator: the tail position is `k v` (a closure
-- application). Each recursion extends the continuation, then the final `k` call
-- unwinds the whole chain — a deep tail `.ap`.
partial def cpsSumK (n acc : Nat) (k : Nat → Nat) : Nat :=
  match n with
  | 0 => k acc
  | m+1 => cpsSumK m (acc + m + 1) k
def cpsSum (n : Nat) : Nat := cpsSumK n 0 (fun v => v)

-- C4 Std.HashMap: insert/find/size pulls in hashing externs and bucket ctors.
def hmDemo : Nat :=
  let m : Std.HashMap Nat Nat := (Std.HashMap.emptyWithCapacity.insert 1 10).insert 2 20
  (m.getD 1 0) + (m.getD 2 0) + m.size

-- C8 partial application of functions with erased (type or proof) parameters. A
-- closure takes an argument for every parameter of the IR, also for the erased ones,
-- wherever they stand.
@[noinline] def ofText {Ev : Type} (f : String → Ev) (p : Option String) : Option Ev := p.map f
def erasedLeading (s : String) : List (Option Nat) :=
  let fs : List (Option String → Option Nat) := [ofText String.length, ofText (fun t => t.length * 10)]
  fs.map (· (some s)) ++ fs.map (· none)

@[noinline] def mid (a : Nat) {α : Type} (b : α) (_h : a < 100) (c : Nat) : Nat :=
  (Function.const α (a * 10) b) + c
@[noinline] def midShow {α : Type} (a : Nat) [ToString α] (b : α) (_h : a < 100) (c : Nat) : String :=
  s!"{a}/{b}/{c}"

-- `pap` with [a, α], then `ap` with b, with the proof and with c.
def erasedSteps (xs : List String) (c : Nat) : List Nat :=
  let gs : List (3 < 100 → Nat → Nat) := xs.map (mid 3)
  let hs : List (Nat → Nat) := gs.map (fun g => g (by decide))
  hs.map (· c)
def erasedStepsShow (xs : List String) (c : Nat) : List String :=
  let gs : List (7 < 100 → Nat → String) := xs.map (midShow 7)
  let hs : List (Nat → String) := gs.map (fun g => g (by decide))
  hs.map (· c)
-- The result owns every value, so the closure is over the function itself and not over
-- its `_boxed` version, whose parameters are all objects.
@[noinline] def midTriple (a : Nat) {α : Type} (b : α) (_h : a < 100) (c : Nat) : Nat × α × Nat := (a, b, c)
def erasedInner (xs : List String) (c : Nat) : List (Nat × String × Nat) :=
  let gs : List (5 < 100 → Nat → Nat × String × Nat) := xs.map (midTriple 5)
  let hs : List (Nat → Nat × String × Nat) := gs.map (fun g => g (by decide))
  hs.map (· c) ++ gs.map (fun g => g (by decide) (c + 1))
-- One `ap` with a proof and a value.
def erasedMiddle (xs : List Nat) : List Nat :=
  let g : List (3 < 100 → Nat → Nat) := [mid 3 "b", mid 3 ()]
  g.flatMap fun f => xs.map fun x => f (by decide) x

@[noinline] def trailing (f : Nat → Nat) (a : Nat) (_α : Type) (_h : 0 < 1) : Nat := f a + 1
def erasedTrailing (x : Nat) : List Nat :=
  let gs : List (Type → 0 < 1 → Nat) := [trailing (· * 2) x, trailing (· + 5) x]
  gs.map (fun g => g Nat (by decide))

-- The `__tc` core of a tail-recursive function with an erased parameter.
@[noinline] def lastOr {α : Type} (d : α) : List α → α
  | [] => d
  | x :: xs => lastOr x xs
@[noinline] def iter {α : Type} (f : α → α) : Nat → α → α
  | 0, x => x
  | n + 1, x => iter f n (f x)
def erasedCore (n : Nat) : List Nat :=
  let fs : List (List Nat → Nat) := [lastOr 7, lastOr 8]
  let gs : List (Nat → Nat → Nat) := [iter (· + 2), iter (· * 1)]
  let hs : List (Nat → Nat) := gs.map (· n)
  fs.map (· (List.range n)) ++ fs.map (· []) ++ hs.map (· 1)

-- Externs, with and without erased parameters.
def externClosures (xs : Array Nat) : List (Array Nat) × List Nat :=
  let ps : List (Array Nat → Nat → Array Nat) := [Array.push, Array.push]
  let ops : List (Nat → Nat → Nat) := [Nat.add, Nat.mul, Nat.sub]
  (ps.map (fun p => p xs 9), ops.map (fun op => op 7 3))

-- C9 definitions without parameters are evaluated once. Their value is persistent:
-- an update copies it, and the values it holds.
@[noinline] def grid : Array (Array Nat) := ((List.range 3).map fun i => #[i, i + 1]).toArray
def gridUpdate (v : Nat) : List (Array (Array Nat)) :=
  let a := grid.modify 1 (·.push v)
  let b := (grid.modify 1 (·.push (v + 1))).push #[v]
  [a, b, grid]
@[noinline] def pushTo (v : Nat) (row : Array Nat) : Array Nat := row.push v
def gridRows (v : Nat) : List (Array Nat) :=
  let r := pushTo v grid[1]!
  let s := pushTo (v + 1) grid[1]!
  [r, s, grid[1]!]

structure Cell where
  n : Nat
  rows : Array Nat
  next : Option (Array Nat)
@[noinline] def cell : Cell := { n := (List.range 4).length, rows := (List.range 2).toArray, next := some (List.range 1).toArray }
@[noinline] def Cell.step (c : Cell) (v : Nat) : Cell :=
  { c with n := c.n + v, rows := c.rows.push v, next := c.next.map (·.push v) }
def Cell.show (c : Cell) : String := s!"{c.n} {c.rows} {c.next.getD #[]}"
def cellUpdate (v : Nat) : List String :=
  [(cell.step v).show, ((cell.step v).step v).show, cell.show]

-- Scalar constants, a constant in tail position and one computed by a tail call.
@[noinline] def limit8 : UInt8 := (List.range 300).length.toUInt8
@[noinline] def limit64 : UInt64 := (List.range 300).length.toUInt64 * 0xFFFFFFFFFFFF
@[noinline] def ratio : Float := (List.range 3).length.toFloat / 2
@[noinline] def lastConst : Nat := lastOr 0 (List.range 20)
@[noinline] def pickConst (b : Bool) : Array (Array Nat) := if b then grid else #[]
def constants (v : Nat) : String :=
  s!"{limit8 + 1} {limit64 + 1} {ratio} {lastConst + v} {(pickConst true).push #[v]} {(pickConst false).push #[v]} {pickConst true}"

end LeanTsTest.HigherOrder
