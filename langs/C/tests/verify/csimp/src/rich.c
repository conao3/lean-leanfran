/* leanfran:lean rich
import LeanCLib.C

structure Point where
  x : Int32
  y : Int32 := 7
  deriving Inhabited, BEq

structure Box where
  a : Point
  b : Point

inductive Shape where
  | circle (r : Int32)
  | square (s : Int32)

inductive Level where
  | low
  | mid
  | high

structure Wrap where
  value : UInt8

def table : Array Int32 := #[1, 2, 3]
def greeting : String := "hello, "
def greet (n : UInt32) : String := greeting ++ toString n
def tableSum (k : Int32) : Int32 := table.foldl (· + ·) 0 + k

partial def collatz (n : UInt64) (steps : UInt64) : UInt64 :=
  if n ≤ 1 then steps
  else collatz (if n % 2 == 0 then n / 2 else 3 * n + 1) (steps + 1)

def sumArr (xs : Array Int32) : Int32 := go 0 0
where
  go (i : Nat) (acc : Int32) : Int32 :=
    if h : i < xs.size then go (i + 1) (acc + xs[i]) else acc
  termination_by xs.size - i

def fib (n : Nat) : Nat :=
  let rec loop : Nat → Nat → Nat → Nat
    | 0, a, _ => a
    | k + 1, a, b => loop k b (a + b)
  loop n 0 1

def area (s : Shape) : Int32 := match s with
  | .circle r => 3 * r * r
  | .square s => s * s

def withDefault (x : Int32) : Point := { x }
def origin : Point := default
def samePoint (p q : Point) : Bool := p == q

def sumTo (n : UInt8) : UInt64 :=
  if _h : n = 0 then 0 else sumTo (n - 1) + n.toUInt64
termination_by n.toNat
decreasing_by
  have : n.toNat ≠ 0 := fun e => _h (UInt8.toNat_inj.mp e)
  rw [UInt8.toNat_sub_of_le n 1 (UInt8.le_iff_toNat_le.mpr (by simp; omega))]
  simp
  omega
def twice (n : UInt8) : UInt64 := sumTo n + sumTo n
def sums (ns : Array UInt8) : Array UInt64 := ns.map sumTo

def half (x : UInt64) : UInt64 := if x < 10 then x else x / 2 + x % 7
def quarter (x : UInt64) : UInt64 := half (half x)
def halfSum (xs : Array UInt64) : UInt64 :=
  xs.foldl (fun acc x => acc + half x) 0
def halfIO (x : UInt64) : IO UInt64 := do return half x
def halfOr (x : UInt64) : UInt64 :=
  if x > 1000 then panic! "= lp_leanfran__project_half(" else half x
structure Ops where
  f : UInt64 → UInt64
def ops : Ops := ⟨half⟩
def useOps (x : UInt64) : UInt64 := ops.f x

def firstOr (xs : Array Int32) (d : Int32) : Int32 := xs.getD 0 d
def useFirst (xs : Array Int32) : Int32 := firstOr xs 7 + firstOr #[] 5
def firstOr8 (xs : Array Int32) (d : Int32) : Int32 := xs.getD 0 d
def useFirst8 (xs : Array Int32) : Int32 := firstOr8 xs 7
def lengthOf (xs : Array UInt8) : UInt64 := xs.size.toUInt64

def pointSum (p : Point) : Int64 := p.x.toInt64 + p.y.toInt64
def usePoint (p : Point) : Int64 := pointSum p * 2
def pointSums (ps : Array Point) : Array Int64 := ps.map pointSum

@[noinline] def pick (first : Bool) (p q : Point) : Point :=
  if first then p else q
def usePick (p q : Point) : Box := ⟨pick true p q, pick false p q⟩
def pickAll (ps : Array Point) (q : Point) : Array Point :=
  ps.map (pick true · q)
@[noinline] def same (b : Box) : Box := #[b].getD 0 b
@[noinline] def twiceWith (f : Box → Box) (b : Box) : Box := f (f b)
def useSame (b : Box) : Box := twiceWith same b
def sameOr (c : Bool) : Box → Box := if c then same else fun b => ⟨b.b, b.a⟩
def useSameOr (c : Bool) (b : Box) : Box := sameOr c b

def levelOf (x : UInt32) : Level :=
  if x < 10 then .low else if x < 100 then .mid else .high
def weight (l : Level) : Int32 := match l with
  | .low => 1
  | .mid => 5
  | .high => 9
def levelWeight (x : UInt32) : Int32 := weight (levelOf x)
@[noinline] def pickShape (c : Bool) (a b : Shape) : Shape :=
  if c then a else b
def bigger (a b : Shape) : Shape := if area b > area a then b else a
def wide (s : Shape) : Bool := match s with
  | .circle _ => false
  | .square s => s > 10
def biggest (a b c : Shape) : Shape := bigger (pickShape true a b) c
def anyWide (ss : Array Shape) : Bool := ss.any wide

def decay (x : Int16) : Int16 := if x < 0 then x else -1
def decayTwice (x : Int16) : Int16 := decay (decay x)
def negative (x : Int8) : Bool := x < 0
def anyNegative (xs : Array Int8) : Bool := xs.any negative
def mid (a b : Float) : Float := (a + b) * a
def mid3 (a b c : Float) : Float := mid (mid a b) c
@[noinline] def wrapSame (w : Wrap) : Wrap := w
def wrapValue (x : UInt8) : UInt8 := (wrapSame ⟨x⟩).value
@[noinline] def price (o : order) : Int64 := o.price
def pricePlus (o : order) : Int64 := price o + price o

def statusOf (x : Int32) : C.Status × Option Int32 := (C.Status.ok, some x)
@[noinline] def hiddenSpec (x : UInt32) : UInt32 := x * 3 + 5
def useHidden (x : UInt32) : UInt32 := hiddenSpec x
def ten : UInt32 := 10
def threeMore (x : UInt32) : UInt32 := x + 1 + 2
@[implemented_by threeMore] def plusThree (x : UInt32) : UInt32 := x + 3
@[inline] def plusFive (x : UInt32) : UInt32 := x + 5
def ignores (x _y : UInt32) : UInt32 := x * 3 + 1

instance : Coe UInt32 Nat := ⟨UInt32.toNat⟩
def lowBits (n : Nat) : UInt32 := n.toUInt32
def useLowBits (n : UInt32) : UInt32 := lowBits (n.toNat + 2 ^ 32)
def optOr (o : Option UInt32) : UInt32 := o.getD 3
def useOptOr (n : UInt32) : UInt32 := if n == 0 then optOr none else n
instance : Coe Wrap UInt8 := ⟨(·.value)⟩
@[noinline] def wrapOf (x : UInt8) : Wrap := ⟨x⟩
def useWrapOf (x : UInt8) : UInt8 := (wrapOf x).value
abbrev Small := UInt32
abbrev Spot := Point
@[noinline] def small (x : Small) : Small := x + 3
@[noinline] def spotX (p : Spot) : Int32 := p.x
@[noinline] def sizeUp (n : USize) : USize := n
def Hidden := UInt32
def Hidden.ofUInt32 (x : UInt32) : Hidden := x
@[noinline] def hiddenUp (x : Hidden) : UInt32 := id (α := UInt32) x + 3
def useHiddenUp (x : UInt32) : UInt32 := hiddenUp (.ofUInt32 x)
namespace Own
structure Point where
  px : Int32
  py : Int32
end Own
instance : Coe Point Own.Point := ⟨fun p => ⟨p.x, p.y⟩⟩
@[noinline] def ownX (p : Own.Point) : Int32 := p.px
def useOwnX (p : Point) : Int32 := ownX ⟨p.x, p.y⟩
*/
#include "rich.h"

#ifdef MOVED
#define MOVE(x) ((x) + 1000)
#define NOT(x) (!(x))
#else
#define MOVE(x) (x)
#define NOT(x) (x)
#endif

LF_MODEL("refines=sumTo")
uint64_t sum_to(uint8_t n) {
#ifdef LATE
    if (n > 100)
        return 0;
#endif
    return MOVE((uint64_t)n * ((uint64_t)n + 1) / 2);
}

LF_MODEL("refines=half")
uint64_t half(uint64_t x) {
    if (x < 10)
        return MOVE(x);
    return MOVE(x / 2 + x % 7);
}

LF_MODEL("refines=firstOr")
int32_t first_or(const int32_t *xs LF_ARRAY(n), size_t n, int32_t d) {
    if (n == 0)
        return MOVE(d);
    return MOVE(xs[0]);
}

LF_MODEL("refines=firstOr8")
int32_t first_or8(const int32_t *xs LF_ARRAY(n), int8_t n, int32_t d) {
    if (n == 0)
        return MOVE(d);
    return MOVE(xs[0]);
}

LF_MODEL("refines=lengthOf")
uint64_t length_of(size_t n, const uint8_t *xs LF_ARRAY(n)) { return MOVE(n); }

LF_MODEL("refines=pointSum")
int64_t point_sum(rich_point p) { return MOVE((int64_t)p.x + (int64_t)p.y); }

LF_MODEL("refines=pick")
rich_point pick(bool first, rich_point p, rich_point q) {
    if (NOT(first))
        return p;
    return q;
}

LF_MODEL("refines=same")
rich_box same(rich_box b) {
#ifdef MOVED
    b.a.x += 1000;
#endif
    return b;
}

LF_MODEL("refines=levelOf")
rich_level level_of(uint32_t x) {
    if (NOT(x < 10))
        return rich_level_low;
    if (x < 100)
        return rich_level_mid;
    return rich_level_high;
}

LF_MODEL("refines=weight")
int32_t weight(rich_level l) {
    switch (l) {
    case rich_level_low:
        return MOVE(1);
    case rich_level_mid:
        return MOVE(5);
    default:
        return MOVE(9);
    }
}

LF_MODEL("refines=wide")
bool wide(rich_shape s) {
    if (s.tag == rich_shape_square)
        return NOT(s.as.square.s > 10);
    return NOT(false);
}

LF_MODEL("refines=pickShape")
rich_shape pick_shape(bool c, rich_shape a, rich_shape b) {
    if (NOT(c))
        return a;
    return b;
}

LF_MODEL("refines=decay")
int16_t decay(int16_t x) {
    if (x < 0)
        return MOVE(x);
    return MOVE(-1);
}

LF_MODEL("refines=negative")
bool negative(int8_t x) { return NOT(x < 0); }

LF_MODEL("refines=mid")
double mid(double a, double b) { return MOVE((a + b) * a); }

LF_MODEL("refines=wrapSame")
rich_wrap wrap_same(rich_wrap w) {
#ifdef MOVED
    w.value++;
#endif
    return w;
}

LF_MODEL("refines=statusOf")
lf_status status_of(int32_t x, int32_t *out) {
    *out = x;
    return LF_OK;
}

LF_MODEL("refines=hiddenSpec")
static uint32_t hidden(uint32_t x) { return MOVE(x * 3 + 5); }
uint32_t use_hidden(uint32_t x) { return hidden(x); }

LF_MODEL("refines=ten")
uint32_t ten(void) { return MOVE(10); }

LF_MODEL("refines=plusThree")
uint32_t plus_three(uint32_t x) { return MOVE(x + 3); }

LF_MODEL("refines=plusFive")
uint32_t plus_five(uint32_t x) { return MOVE(x + 5); }

LF_MODEL("refines=ignores")
uint32_t ignores(uint32_t x, uint32_t y) { return MOVE(x * 3 + 1); }

LF_MODEL("refines=lowBits")
uint32_t low_bits(uint32_t n) { return MOVE(n); }

LF_MODEL("refines=optOr")
uint32_t opt_or(uint32_t n) { return MOVE(n); }

LF_MODEL("refines=wrapOf")
uint8_t wrap_of(uint8_t x) { return MOVE(x); }

typedef uint32_t small_t;

LF_MODEL("refines=small")
uint32_t small(small_t x) { return MOVE(x + 3); }

typedef rich_point spot;

LF_MODEL("refines=spotX")
int32_t spot_x(spot p) { return MOVE(p.x); }

LF_MODEL("refines=sizeUp")
size_t size_up(size_t n) { return MOVE(n); }

LF_MODEL("refines=hiddenUp")
uint32_t hidden_up(uint32_t x) { return MOVE(x + 3); }

LF_MODEL("refines=ownX")
int32_t own_x(rich_point p) { return MOVE(p.x); }
