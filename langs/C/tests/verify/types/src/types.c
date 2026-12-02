/* leanfran:lean types
structure Point where
  x : Int32
  y : Int32

structure Meters where
  value : Int32

inductive Level where
  | low
  | high

instance : Coe Int32 Int := ⟨Int32.toInt⟩

instance : Coe Meters Int32 := ⟨(·.value)⟩

instance : Coe Int32 Meters := ⟨fun x => ⟨x⟩⟩

@[noinline] def plain (x : UInt32) : UInt32 := x + 1
@[noinline] def again (x : UInt32) : UInt32 := x + 2
@[noinline] def count (n : USize) : USize := n
@[noinline] def counted (n : USize) : USize := n
@[noinline] def twice (x : Float) : Float := x + x
@[noinline] def negate (b : Bool) : Bool := !b
@[noinline] def same (p : Point) : Point := p
@[noinline] def next (l : Level) : Level := l
@[noinline] def firstOr (xs : Array UInt32) (d : UInt32) : UInt32 := xs.getD 0 d
@[noinline] def lengthOf (xs : Array UInt32) : USize := xs.usize

@[noinline] def whole (x : Int) : Bool := x == 0
@[noinline] def nested (x : Option (Option UInt32)) : Bool := x.isSome
@[noinline] def toMeters (x : Int32) : Meters := ⟨x⟩
@[noinline] def ofMeters (w : Meters) : Int32 := w.value
def text (s : String) : Bool := s.isEmpty
def words (x : Int32) : String := toString x
def wide (x : Int32) : Int64 := x.toInt64
def two (x _y : Int32) : Int32 := x
def holds (x : Int32) (r : String) : Bool := toString x == r
def allowed (s : String) : Bool := s.isEmpty
def fine (x : Int32) : Int32 := x
def natural (n : Nat) : Nat := n
def truth (x : Int32) (_r : Int32) : Int32 := x

def typed (x : UInt32) (n : USize) (f : Float) (b : Bool) : String :=
  s!"{plain x} {again x} {count n} {counted n} {twice f} {negate b}"

def named (p : Point) (l : Level) (x : UInt32) : String :=
  let level := match next l with
    | .low => "low"
    | .high => "high"
  s!"{(same p).x} {level} {firstOr #[x] 0}"

def others (x : Int32) : String :=
  s!"{whole x.toInt} {nested none} {(toMeters x).value} {ofMeters ⟨x⟩}"
*/
#include "types.h"
#include "leanfran.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef MOVES
#define MOVED true
#define MOVE(x) ((x) + 1000)
#else
#define MOVED false
#define MOVE(x) (x)
#endif

typedef uint32_t id;
typedef id user_id;
typedef size_t length;
typedef length total;
typedef double real;
typedef bool flag;
typedef types_point spot;
typedef types_level grade;
typedef const id *ids;
typedef int32_t small;

LF_MODEL("refines=plain")
id plain(id x) { return MOVE(x + 1); }

LF_MODEL("refines=again")
user_id again(user_id x) { return MOVE(x + 2); }

LF_MODEL("refines=count")
length count(length n) { return MOVE(n); }

LF_MODEL("refines=counted")
total counted(total n) { return MOVE(n); }

LF_MODEL("refines=twice")
real twice(real x) { return MOVE(x + x); }

LF_MODEL("refines=negate")
flag negate(flag b) { return MOVED != !b; }

LF_MODEL("refines=same")
spot same(spot p) {
#ifdef MOVES
    p.x += 1000;
#endif
    return p;
}

LF_MODEL("refines=next")
grade next(grade l) {
    if (MOVED)
        return types_level_high;
    return l;
}

LF_MODEL("refines=firstOr")
id first_or(const id *xs LF_ARRAY(n), length n, id d) {
    return MOVE(n > 0 ? xs[0] : d);
}

LF_MODEL("refines=lengthOf")
length length_of(ids xs LF_ARRAY(n), length n) { return n; }

LF_MODEL("refines=plain")
ids pointer(id x) { return 0; }

LF_MODEL("refines=whole")
flag whole(small x) { return MOVED || x == 0; }

LF_MODEL("refines=nested")
bool nested(uint32_t x) { return !MOVED; }

LF_MODEL("refines=toMeters")
int32_t wrapped(int32_t x) { return MOVE(x); }

LF_MODEL("refines=ofMeters")
int32_t unwrapped(int32_t x) { return MOVE(x); }

LF_MODEL("refines=text")
bool text(int32_t x) { return x == 0; }

LF_MODEL("refines=words")
int32_t words(int32_t x) { return x; }

LF_MODEL("refines=wide")
int32_t wide(int32_t x) { return x; }

LF_MODEL("refines=two")
int32_t two(int32_t x) { return x; }

LF_MODEL("ensures=holds:holds")
int32_t held(int32_t x) { return x; }

LF_MODEL("refines=fine", "requires=allowed")
int32_t asked(int32_t x) { return x; }

LF_MODEL("refines=natural")
uint64_t natural(uint64_t n) { return n; }

LF_MODEL("ensures=truth:truth")
int32_t truth(int32_t x) { return x; }
