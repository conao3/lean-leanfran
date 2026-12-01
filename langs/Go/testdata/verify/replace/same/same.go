package same

import "github.com/conao3/leanfran-go"

type Name string

var _ = leanfran.Lean(`
def sumTo (n : UInt64) : UInt64 := UInt64.ofNat (n.toNat * (n.toNat + 1) / 2)
def twice (n : UInt64) : UInt64 := sumTo n + sumTo n
def ten : UInt64 := twice 4
def sums (ns : Array UInt64) : Array UInt64 := ns.map sumTo

@[noinline] def firstOr (xs : Array Int64) (d : Int64) : Int64 := xs.getD 0 d
def firstTwice (xs : Array Int64) (d : Int64) : Int64 := firstOr xs d + firstOr xs d

structure Point where
  x : Int64
  y : Int64

@[noinline] def manhattan (p : Point) : Int64 := p.x + p.y
def manhattanTwice (p : Point) : Int64 := manhattan p + manhattan p

@[noinline] def flip (p : Point) : Point := ⟨p.y, p.x⟩
def flipTwice (p : Point) : Point := flip (flip p)
def flipBoth (p : Point) : Int64 := (flip p).x - p.x

@[noinline] def greet (s : String) : String := "hi, " ++ s
def greetTwice (s : String) : String := greet (greet s)

@[noinline] def pick (c : Bool) (a b : String) : String := if c then a else b
def pickTwice (a b : String) : String := pick true a b ++ pick false a b

@[noinline] def halves (a b : Int64) : Int64 × Int64 := (b, a)
def halvesTwice (a b : Int64) : Int64 := (halves a b).1 + (halves b a).2

@[noinline] def checked (n : Int64) : Int64 := n + 1
def checkedTwice (n : Int64) : Int64 := checked (checked n)

@[noinline] def firstInt (xs : Array Int64) (i : Int64) : Int64 := xs.getD 0 i
def firstIntTwice (xs : Array Int64) (i : Int64) : Int64 := firstInt xs i + firstInt xs i

@[noinline] def rename (s : String) : String := s
def renameTwice (s : String) : String := rename (rename s)

@[noinline] def isSmall (n : Int64) : Bool := n < 10
structure Small where
  n : Int64
  ok : isSmall n = true
def smallValue (s : Small) : Int64 := s.n

@[noinline] def limit : UInt64 := 7
def limitTwice : UInt64 := limit + limit
@[noinline] def motto : String := "go"
def mottoTwice : String := motto ++ motto

instance : Coe Int64 Int := ⟨Int64.toInt⟩
instance : Coe Int64 (Option Int64) := ⟨some⟩
@[noinline] def wide (x : Int) : Bool := x == 2 ^ 70
def wideTwice (x : Int) : Bool := wide (x + x)
@[noinline] def optional (x : Option Int64) : Int64 := x.getD 5
def optionalNone : Int64 := optional none

@[noinline] def same (x : α) : α := x
def sameBoth (x : UInt64) (s : String) : String := same s ++ toString (same x)
@[noinline] def scaled (x : UInt64) (k : UInt64 := 1) : UInt64 := x * k
def scaledTwice (x : UInt64) : UInt64 := scaled x 2
`)

//leanfran:model refines=sumTo
func SumToHost(n uint64) uint64 {
	if n%2 == 0 {
		return n / 2 * (n + 1)
	}
	return n * (n/2 + 1)
}

//leanfran:model refines=firstOr
func firstOrHost(xs []int64, d int64) int64 {
	for _, x := range xs {
		return x
	}
	return d
}

//leanfran:model refines=manhattan
func ManhattanHost(p Point) int64 {
	return p.X + p.Y
}

//leanfran:model refines=flip
func FlipHost(p Point) Point {
	return Point{X: p.Y, Y: p.X}
}

//leanfran:model refines=greet
func GreetHost(s string) string {
	return "hi, " + s
}

//leanfran:model refines=pick
func PickHost(c bool, a, b string) string {
	if c {
		return a
	}
	return b
}

//leanfran:model refines=halves
func HalvesHost(a, b int64) (int64, int64) {
	return b, a
}

//leanfran:model refines=checked
func CheckedHost(n int64) (int64, error) {
	return n + 1, nil
}

//leanfran:model refines=firstInt
func FirstIntHost(xs []int, i int) int {
	for _, x := range xs {
		return x
	}
	return i
}

//leanfran:model refines=rename
func RenameHost(s Name) Name {
	return s
}

//leanfran:model refines=isSmall
func IsSmallHost(n int64) bool {
	return n < 10
}

//leanfran:model refines=limit
func LimitHost() uint64 {
	return 7
}

//leanfran:model refines=motto
func MottoHost() string {
	return "go"
}

//leanfran:model refines=same
func SameHost(x uint64) uint64 {
	return x
}

//leanfran:model refines=scaled
func ScaledHost(x uint64) uint64 {
	return x * 1
}

//leanfran:model refines=wide
func WideHost(x int64) bool {
	return false
}

//leanfran:model refines=optional
func OptionalHost(x int64) int64 {
	return x
}
