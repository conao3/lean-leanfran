import LeanDynamo.Analyze

/-! Conditions on the stored item. A condition is a formula of tests that DynamoDB can evaluate and of request nodes,
without negations: a test has its own opposite. -/

namespace LeanDynamo

namespace Build

/-- An operation with other operands, through the function that adds it to the graph. -/
def rebuild (op : Op) (args : List NodeId) : Build NodeId :=
  match op, args with
  | .not _, [a] => not a
  | .and .., [a, b] => conj a b
  | .or .., [a, b] => disj a b
  | .boolEq .., [a, b] => boolEq a b
  | .add .., [a, b] => add a b
  | .sub .., [a, b] => sub a b
  | .mul .., [a, b] => mul a b
  | .neg _, [a] => neg a
  | .intMin .., [a, b] => intMin a b
  | .intMax .., [a, b] => intMax a b
  | .tdiv .., [a, b] => tdiv a b
  | .tmod .., [a, b] => tmod a b
  | .ediv .., [a, b] => ediv a b
  | .emod .., [a, b] => emod a b
  | .wrap w signed _, [a] => wrap w signed a
  | .intEq .., [a, b] => equal a b
  | .intLe .., [a, b] => intLe a b
  | .strEq .., [a, b] => strEq a b
  | .strLe .., [a, b] => strLe a b
  | .strAppend .., [a, b] => strAppend a b
  | .strLength _, [a] => strLength a
  | .strByteSize _, [a] => strByteSize a
  | .startsWith .., [a, b] => startsWith a b
  | .ite .., [c, t, e] => mux c t e
  | _, _ => throw s!"cannot rebuild {repr op}"

end Build

inductive CmpOp where
  | eq
  | ne
  | lt
  | le
  | gt
  | ge
  deriving BEq, Hashable, Inhabited, Repr

namespace CmpOp

def negate : CmpOp → CmpOp
  | .eq => .ne
  | .ne => .eq
  | .lt => .ge
  | .le => .gt
  | .gt => .le
  | .ge => .lt

/-- The comparison with its operands in the other order. -/
def flip : CmpOp → CmpOp
  | .eq => .eq
  | .ne => .ne
  | .lt => .gt
  | .le => .ge
  | .gt => .lt
  | .ge => .le

def text : CmpOp → String
  | .eq => "="
  | .ne => "<>"
  | .lt => "<"
  | .le => "<="
  | .gt => ">"
  | .ge => ">="

/-- The Boolean node of a comparison of two numbers or two strings. -/
def node (op : CmpOp) (sort : IrSort) (a b : NodeId) : Build NodeId :=
  let eq := if sort == .int then Build.equal else Build.strEq
  let le := if sort == .int then Build.intLe else Build.strLe
  match op with
  | .eq => eq a b
  | .ne => do Build.not (← eq a b)
  | .le => le a b
  | .ge => le b a
  | .lt => do Build.not (← le b a)
  | .gt => do Build.not (← le a b)

end CmpOp

/-- An attribute, or the size of its text in bytes. -/
structure Path where
  idx : Nat
  size : Bool := false
  deriving BEq, Hashable, Inhabited, Repr

inductive Operand where
  /-- A value that the client computes. `nonneg` tells that it is not negative where the test decides the result. -/
  | value (node : NodeId) (nonneg : Bool)
  | path (path : Path)
  deriving BEq, Hashable, Inhabited, Repr

/-- A test of the stored item. -/
inductive Atom where
  | absent (idx : Nat)
  /-- The attribute exists, and its value belongs to the type of the parameter. -/
  | typed (idx : Nat)
  | cmp (op : CmpOp) (a : Path) (b : Operand)
  /-- An attribute of an enumeration has one of the names. -/
  | oneOf (idx : Nat) (names : List String)
  /-- The text starts with a value, or it does not if `holds` is false. -/
  | startsWith (idx : Nat) (value : NodeId) (holds : Bool)
  deriving BEq, Hashable, Inhabited, Repr

inductive Cond where
  | const (b : Bool)
  | request (node : NodeId)
  | atom (a : Atom)
  | and (cs : Array Cond)
  | or (cs : Array Cond)
  deriving BEq, Inhabited, Repr

/-- The limit for the tests of a formula while it is built. -/
def maxTests : Nat := 4096

namespace Cond

structure State where
  graph : Graph
  tests : Nat := 0

abbrev LowerM := ReaderT (Array Param) (StateT State (Except String))

def build (x : Build α) : LowerM α := do
  let s ← get
  match x.run s.graph with
  | .ok (a, graph) => set {s with graph}; return a
  | .error reason => throw reason

def param (idx : Nat) : LowerM Param := do
  let some p := (← read)[idx]? | throw s!"the parameter {idx} does not exist"
  return p

def ofNode (node : NodeId) : LowerM Cond := do
  match ← build (Build.constBool? node) with
  | some b => return .const b
  | none => return .request node

def ofAtom (a : Atom) : LowerM Cond := do
  modify fun s => {s with tests := s.tests + 1}
  if (← get).tests > maxTests then throw s!"needs more than {maxTests} tests of the item"
  if let .oneOf idx names := a then
    let .enumeration _ all := (← param idx).scalar | throw "internal error: an attribute is not an enumeration"
    -- Every value of the type has a name of the enumeration, and `typed` tests for the others.
    if names.isEmpty then return .const false
    if names.length == all.length then return .const true
  return .atom a

mutual
/-- Joins conditions. The request nodes become one node in the first place, then come the tests of types, because
DynamoDB evaluates the size of an attribute only if it exists. -/
private partial def join (conjunction : Bool) (cs : Array Cond) : LowerM Cond := do
  let flat := cs.flatMap fun c => match conjunction, c with
    | true, .and cs | false, .or cs => cs
    | _, c => #[c]
  let mut node? : Option NodeId := none
  let mut out : Array Cond := #[]
  for c in flat do
    match c with
    | .const b => if b != conjunction then return .const b
    | .request n =>
      node? := some (← match node? with
        | none => pure n
        | some m => build (if conjunction then Build.conj m n else Build.disj m n))
    | .atom (.oneOf idx names) =>
      let same? := out.findIdx? fun c => c matches .atom (.oneOf ..) && (match c with
        | .atom (.oneOf other _) => other == idx
        | _ => false)
      match same? with
      | none => out := out.push c
      | some i =>
        let .atom (.oneOf _ others) := out[i]! | continue
        let .enumeration _ all := (← param idx).scalar | continue
        let merged := all.filter fun name =>
          if conjunction then names.contains name && others.contains name
          else names.contains name || others.contains name
        match ← ofAtom (.oneOf idx merged) with
        | .const b =>
          if b != conjunction then return .const b
          out := out.eraseIdx! i
        | c => out := out.set! i c
    | c => unless out.contains c do out := out.push c
  if conjunction then
    let isTyped (c : Cond) : Bool := c matches .atom (.typed _)
    if out.any fun c => match c with
        | .atom (.absent idx) => out.contains (.atom (.typed idx))
        | _ => false then return .const false
    out := out.filter isTyped ++ out.filter fun c => !isTyped c
  else
    let isAbsent (c : Cond) : Bool := c matches .atom (.absent _)
    out := out.filter isAbsent ++ out.filter fun c => !isAbsent c
  -- The other parts of a conjunction matter only if its tests hold, and those of a disjunction if they do not.
  let known := out.filterMap fun c => match c with
    | .atom a => some a
    | _ => none
  let isCompound (c : Cond) : Bool := c matches .and _ | .or _
  if !known.isEmpty && out.any isCompound then
    let simpler ← out.mapM fun c => if isCompound c then simplify known conjunction c else pure c
    if simpler != out then
      return ← join conjunction ((node?.map Cond.request).toArray ++ simpler)
  if let some node := node? then
    match ← ofNode node with
    | .const b => if b != conjunction then return .const b
    | c => out := #[c] ++ out
  return match out with
    | #[] => .const conjunction
    | #[c] => c
    | _ => if conjunction then .and out else .or out

/-- The formula where the tests of `known` have the value `value`. -/
partial def simplify (known : Array Atom) (value : Bool) (c : Cond) : LowerM Cond := do
  match c with
  | .atom a =>
    if known.contains a then return .const value
    -- An attribute that has a value of its type exists.
    let opposite : Atom → Bool := fun k => match k, a with
      | .typed i, .absent j | .absent i, .typed j => i == j
      | _, _ => false
    return if value && known.any opposite then .const false else c
  | .and cs => join true (← cs.mapM (simplify known value))
  | .or cs => join false (← cs.mapM (simplify known value))
  | _ => return c
end

def all (cs : Array Cond) : LowerM Cond := join true cs
def any (cs : Array Cond) : LowerM Cond := join false cs

/-- `op` applied to the two sides of a conditional inside an operand, as (condition, then, else). -/
private partial def conditional? (node : NodeId) : Build (Option (NodeId × NodeId × NodeId)) := do
  unless ← Build.isItem node do return none
  match ← Build.op node with
  | .ite c t e => return some (c, t, e)
  | op =>
    let args := op.operands.toArray
    for arg in args, i in [0:args.size] do
      if let some (c, t, e) ← conditional? arg then
        return some (c, ← Build.rebuild op (args.set! i t).toList, ← Build.rebuild op (args.set! i e).toList)
    return none

private def attribute? (node : NodeId) : Build (Option Path) := do
  match ← Build.op node with
  | .param idx _ true => return some {idx}
  | .strByteSize a =>
    let .param idx _ true := ← Build.op a | return none
    return some {idx, size := true}
  | _ => return none

private def description (op : Op) : String :=
  match op with
  | .add .. | .sub .. => "a sum or a difference of two item attributes"
  | .mul .. => "a product of an item attribute"
  | .tdiv .. | .ediv .. => "a quotient of an item attribute"
  | .tmod .. | .emod .. => "a remainder of an item attribute"
  | .wrap w signed _ => s!"arithmetic on an item attribute that may wrap around in {if signed then "Int" else "UInt"}{w}"
  | .strAppend .. => "a text that contains an item attribute"
  | .strLength _ => "the number of characters of an item attribute"
  | _ => "a value computed from item attributes"

private def noTranslation (node : NodeId) : LowerM α := do
  let op ← build (Build.op node)
  let hint := if op matches .strLength _ then "; use `utf8ByteSize`" else ""
  throw s!"uses {description op}, which a condition of DynamoDB cannot compute{hint}"

mutual
  /-- The condition of a Boolean node, or its opposite if `holds` is false. -/
  partial def lower (node : NodeId) (holds : Bool := true) : LowerM Cond := do
    unless ← build (Build.isItem node) do
      return ← ofNode (← if holds then pure node else build (Build.not node))
    let pair (conjunction : Bool) (a b : Cond) := if conjunction then all #[a, b] else any #[a, b]
    match ← build (Build.op node) with
    | .param idx .. => ofAtom (.cmp .eq {idx} (.value (← build (Build.constBool holds)) true))
    | .present idx _ => ofAtom (if holds then .typed idx else .absent idx)
    | .not a => lower a !holds
    | .and a b => do pair holds (← lower a holds) (← lower b holds)
    | .or a b => do pair (!holds) (← lower a holds) (← lower b holds)
    | .ite c t e => choose c (lower t holds) (lower e holds)
    | .boolEq a b => booleans a b holds
    | .intEq a b => numbers (if holds then .eq else .ne) a b
    | .intLe a b => numbers (if holds then .le else .gt) a b
    | .strEq a b => texts (if holds then .eq else .ne) a b
    | .strLe a b => texts (if holds then .le else .gt) a b
    | .startsWith a b => startsWith a b holds
    | _ => noTranslation node

  partial def choose (c : NodeId) (yes no : LowerM Cond) : LowerM Cond := do
    let yes ← yes
    let no ← no
    if yes == no then return yes
    any #[← all #[← lower c, yes], ← all #[← lower c false, no]]

  partial def booleans (a b : NodeId) (holds : Bool) : LowerM Cond := do
    let equality := if holds then CmpOp.eq else .ne
    match ← build (attribute? a), ← build (attribute? b) with
    | some x, some y => ofAtom (.cmp equality x (.path y))
    | some x, none =>
      if ← build (Build.isItem b) then general
      else ofAtom (.cmp .eq x (.value (← if holds then pure b else build (Build.not b)) true))
    | none, some _ => if ← build (Build.isItem a) then general else booleans b a holds
    | none, none => general
  where
    general : LowerM Cond := do
      any #[← all #[← lower a, ← lower b holds], ← all #[← lower a false, ← lower b !holds]]

  /-- `a op b` on numbers. The terms of the request move to the side of `b`. -/
  partial def numbers (op : CmpOp) (a b : NodeId) : LowerM Cond := do
    let itemA ← build (Build.isItem a)
    let itemB ← build (Build.isItem b)
    if !itemA && !itemB then return ← ofNode (← build (op.node .int a b))
    if !itemA then return ← numbers op.flip b a
    if let some path ← build (attribute? a) then
      if !itemB then return ← number op path b
      if let some other ← build (attribute? b) then return ← ofAtom (.cmp op path (.path other))
    let isRequest (node : NodeId) : LowerM Bool := return !(← build (Build.isItem node))
    let operation ← build (Build.op a)
    match operation with
    | .ite c t e => return ← choose c (numbers op t b) (numbers op e b)
    | .add x y =>
      if ← isRequest y then return ← numbers op x (← build (Build.sub b y))
      if ← isRequest x then return ← numbers op y (← build (Build.sub b x))
    | .sub x y =>
      if ← isRequest y then return ← numbers op x (← build (Build.add b y))
      if ← isRequest x then return ← numbers op.flip y (← build (Build.sub x b))
      if (← build (Build.constInt? b)) == some 0 then return ← numbers op x y
    | .neg x => return ← numbers op.flip x (← build (Build.neg b))
    | .intMax x y => return ← extreme op x y b (op matches .lt | .le) .le
    | .intMin x y => return ← extreme op x y b (op matches .gt | .ge) .ge
    | _ => pure ()
    if let some (c, t, e) ← build (conditional? a) then return ← choose c (numbers op t b) (numbers op e b)
    if (← build (attribute? a)).isNone then noTranslation a
    -- `a` is an attribute and `b` a computation on another one, whose conditionals and extremes can still go away.
    match ← build (Build.op b) with
    | .intMax .. | .intMin .. | .neg _ => numbers op.flip b a
    | _ =>
      if let some (c, t, e) ← build (conditional? b) then choose c (numbers op a t) (numbers op a e)
      else throw "compares an item attribute with a value computed from another one, which a condition of DynamoDB \
        cannot compute"

  /-- A comparison of a maximum or a minimum of `x` and `y`. `both` tells whether the two must hold, and `side` is the
  order in which the operand that is not selected stands to the result. -/
  partial def extreme (op : CmpOp) (x y b : NodeId) (both : Bool) (side : CmpOp) : LowerM Cond := do
    match op with
    | .eq =>
      any #[← all #[← numbers .eq x b, ← numbers side y b], ← all #[← numbers .eq y b, ← numbers side x b]]
    | .ne =>
      all #[← any #[← numbers .ne x b, ← numbers side.negate y b], ← any #[← numbers .ne y b, ← numbers side.negate x b]]
    | _ =>
      let cs := #[← numbers op x b, ← numbers op y b]
      if both then all cs else any cs

  /-- A comparison of an attribute with a number of the request. An attribute without negative values needs no
  comparison with a negative number, whose result the client knows. -/
  partial def number (op : CmpOp) (path : Path) (b : NodeId) : LowerM Cond := do
    let p ← param path.idx
    let domain := if path.size then Range.natural else p.scalar.range
    let atom (nonneg : Bool) := ofAtom (.cmp op path (.value b nonneg))
    if (← build (Build.info b)).range.nonneg then return ← atom true
    unless domain.nonneg do return ← atom false
    let origin ← build (Build.constInt 0)
    let request (op : CmpOp) (a b : NodeId) : LowerM Cond := do ofNode (← build (op.node .int a b))
    match op with
    | .eq | .le => all #[← request .le origin b, ← atom true]
    | .lt => all #[← request .lt origin b, ← atom true]
    | .ne => any #[← request .lt b origin, ← atom true]
    | .gt => any #[← request .lt b origin, ← atom true]
    | .ge => any #[← request .le b origin, ← atom true]

  partial def texts (op : CmpOp) (a b : NodeId) : LowerM Cond := do
    let itemA ← build (Build.isItem a)
    let itemB ← build (Build.isItem b)
    if !itemA && !itemB then return ← ofNode (← build (op.node .string a b))
    if !itemA then return ← texts op.flip b a
    if let some (c, t, e) ← build (conditional? a) then return ← choose c (texts op t b) (texts op e b)
    if let some (c, t, e) ← build (conditional? b) then return ← choose c (texts op a t) (texts op a e)
    let some path ← build (attribute? a) | noTranslation a
    if itemB then
      let some other ← build (attribute? b) | noTranslation b
      return ← ofAtom (.cmp op path (.path other))
    if let (.enumeration _ names, some (.str s)) := ((← param path.idx).scalar, ← build (Build.const? b)) then
      return ← ofAtom (.oneOf path.idx (names.filter fun name => (name == s) == (op == .eq)))
    ofAtom (.cmp op path (.value b true))

  partial def startsWith (a b : NodeId) (holds : Bool) : LowerM Cond := do
    if let some (c, t, e) ← build (conditional? a) then
      return ← choose c (startsWithSide t b holds) (startsWithSide e b holds)
    if let some (c, t, e) ← build (conditional? b) then
      return ← choose c (startsWithSide a t holds) (startsWithSide a e holds)
    if ← build (Build.isItem b) then throw "uses `startsWith` with an item attribute as the prefix"
    let some path ← build (attribute? a) | noTranslation a
    ofAtom (.startsWith path.idx b holds)

  partial def startsWithSide (a b : NodeId) (holds : Bool) : LowerM Cond := do
    lower (← build (Build.startsWith a b)) holds
end

/-! The types of the attributes. -/

/-- Whether the formula is false for every item whose attribute has a value outside its type. -/
private partial def covers (idx : Nat) : Cond → Bool
  | .const b => !b
  | .request _ => false
  | .atom a => a == .typed idx || a == .absent idx
  | .and cs => cs.any (covers idx)
  | .or cs => cs.all (covers idx)

/-- Adds the test of the type of an attribute. In a disjunction with the case of a missing attribute, the test goes into
the other cases. -/
private partial def strengthen (idx : Nat) (optional : Bool) (c : Cond) : LowerM Cond := do
  let typed := Cond.atom (.typed idx)
  let absent := Cond.atom (.absent idx)
  match c with
  | .const false => return c
  | .or cs =>
    if cs.any (covers idx) then
      return ← any (← cs.mapM fun c => if covers idx c then strengthen idx optional c else do
        if cs.contains absent then all #[typed, c] else strengthen idx optional c)
  | .and cs =>
    let isCase (c : Cond) : Bool := match c with
      | .or cs => cs.any (covers idx)
      | _ => false
    if cs.contains typed || cs.contains absent then return c
    if let some i := cs.findIdx? isCase then return ← all (#[← strengthen idx optional cs[i]!] ++ cs.eraseIdx! i)
  | _ => if covers idx c then return c
  all #[← if optional then any #[absent, typed] else pure typed, c]

/-- The formula that is also false for an item outside the types of the parameters. -/
def closed (c : Cond) : LowerM Cond := do
  let params ← read
  let mut c := c
  for i in [0:params.size] do
    let idx := params.size - 1 - i
    if params[idx]!.item then c ← strengthen idx params[idx]!.optional c
  return c

/-! The cases of the request. -/

private abbrev Facts := Std.HashMap NodeId Bool

/-- Records the value of a request node with those that it implies. -/
private partial def assume (node : NodeId) (value : Bool) (facts : Facts) : Build Facts := do
  let facts := facts.insert node value
  match ← Build.op node, value with
  | .not a, _ => assume a (!value) facts
  | .and a b, true | .or a b, false => assume a value (← assume b value facts)
  | _, _ => return facts

private partial def rewrite (facts : Facts) (node : NodeId) : StateT (Std.HashMap NodeId NodeId) Build NodeId := do
  if let some value := facts[node]? then return ← Build.constBool value
  if let some done := (← get)[node]? then return done
  let op ← Build.op node
  let args := op.operands
  let new ← args.mapM (rewrite facts)
  let out ← if new == args then pure node else Build.rebuild op new
  modify fun memo => memo.insert node out
  return out

private partial def specialize (facts : Facts) (c : Cond) : LowerM Cond := do
  let node (n : NodeId) : LowerM NodeId := build (return (← (rewrite facts n).run {}).1)
  match c with
  | .const _ => return c
  | .request n => ofNode (← node n)
  | .atom (.cmp op a (.value n nonneg)) => return .atom (.cmp op a (.value (← node n) nonneg))
  | .atom (.startsWith idx n holds) => return .atom (.startsWith idx (← node n) holds)
  | .atom _ => return c
  | .and cs => all (← cs.mapM (specialize facts))
  | .or cs => any (← cs.mapM (specialize facts))

private partial def firstRequest? : Cond → Option NodeId
  | .request n => some n
  | .and cs | .or cs => cs.findSome? firstRequest?
  | _ => none

/-- The limit for the cases of the request, before equal ones are joined. -/
def maxCases : Nat := 256

/-- The cases of the request with the formula for each. The conditions exclude each other, and one of them holds. -/
partial def cases (c : Cond) (facts : Facts := {}) (budget : Nat := maxCases) : LowerM (Array (NodeId × Cond)) := do
  let some node := firstRequest? c | return #[(← build (Build.constBool true), c)]
  if budget < 2 then throw s!"needs more than {maxCases} cases of the request"
  let node := match ← build (Build.op node) with
    | .not a => a
    | _ => node
  let side (value : Bool) (budget : Nat) : LowerM (Array (NodeId × Cond)) := do
    let facts ← build (assume node value facts)
    cases (← specialize facts c) facts budget
  let yes ← side true (budget - 1)
  let no ← side false (budget - yes.size)
  let never ← build (Build.constBool false)
  let whenOf (cases : Array (NodeId × Cond)) (c : Cond) : NodeId := ((cases.find? fun x => x.2 == c).map Prod.fst).getD never
  let mut out := #[]
  for (_, c) in yes ++ no do
    unless out.any fun x => x.2 == c do
      out := out.push (← build (Build.mux node (whenOf yes c) (whenOf no c)), c)
  return out

end Cond

end LeanDynamo
