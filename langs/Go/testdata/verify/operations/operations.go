package main

import (
	"errors"
	"fmt"
	"math"
	"unicode"

	"fixture.test/operations/shadow"
	"github.com/conao3/leanfran-go"
)

var _ = leanfran.Lean(`
def Cents := Int64
instance : Add Cents := ⟨fun a b => Int64.sub a b⟩
instance : BEq Cents := ⟨fun _ _ => true⟩
def Share := Float
instance : BEq Share := ⟨fun _ _ => true⟩
structure Money where
  cents : Cents
  all : Array Cents
structure Holding where
  share : Share
  cents : Cents
structure Scalars where
  f : Fin 10
  c : Char
  u : USize
  i : ISize
structure Measure where
  x : Float
  n : Int64
inductive Kind where
  | first
  | second
  | third
structure Item where
  kind : Kind
  measure : Measure
  name : String
  xs : Array Int64
structure Key where
  kind : Kind
  measure : Measure
  name : String
instance (priority := 10000) : Coe Bool Prop := ⟨fun b => b = false⟩
def nullary (_ : ρ) : Bool := true
def unary (_ : α) (_ : ρ) : Bool := true
def binary (_ : α) (_ : β) (_ : ρ) : Bool := true
def ternary (_ : α) (_ : β) (_ : γ) (_ : ρ) : Bool := true
`)

//leanfran:model ensures=result:binary
func FloatArith(a, b float64) (float64, float64, float64, float64, float64) {
	return float64(a) + float64(b), float64(a) - float64(b), float64(a * b), float64(a / b), -a
}

//leanfran:model ensures=result:binary
func FloatCompare(a, b float64) (bool, bool, bool, bool, bool, bool, bool) {
	return a == b, a != b, a < b, a <= b, a > b, a >= b, a*b < b/a
}

//leanfran:model ensures=result:binary
func FloatBounds(a, b float64) (float64, float64, float64, float64) {
	return min(a, b), max(a, b), min(a, b, 1, -0.0), max(0, a, b)
}

//leanfran:model ensures=result:nullary
func FloatConstants() []float64 {
	const tenth, huge = 0.1, 1e300 * 1e300 / 1e300
	const typed float64 = 0.1
	return []float64{
		0, -0.0, 0.1 + 0.2, tenth * 3, typed * 3, 1.0 / 3, huge, 9007199254740993, 9007199254740995, 1<<62 + 1, 'a', 5e-324,
		2.4703282292062328e-324, 1e-400, 1.7976931348623157e308, 0x1p-1074, 3, 16777217, math.Pi, math.MaxFloat64, -1e-7,
	}
}

//leanfran:model ensures=result:unary
func FloatConstant(a float64) (float64, float64, float64, float64, bool) {
	return float64(a / 3), float64(a * 1e-310), float64(a) + 9007199254740993, 0.1 - float64(a), a == 0
}

//leanfran:model ensures=result:unary
func FloatSum(xs []float64) (float64, float64) {
	var total float64
	least := 1.5
	for _, x := range xs {
		total += float64(x)
		least -= float64(x * total)
		least = min(least, 4)
	}
	return total, least + total
}

//leanfran:model ensures=result:unary
func FloatSwitch(a float64) int {
	switch a {
	case 0:
		return 1
	case 1:
		return 2
	}
	return 3
}

//leanfran:model ensures=result:binary
func MeasureEqual(a, b Measure) (bool, bool) { return a == b, a != b }

//leanfran:model ensures=result:binary
func KeyEqual(a, b Key) (bool, bool, bool) {
	return a == b, a == Key{Kind: b.Kind, Measure: Measure{b.Measure.X, 1}}, a.Measure != b.Measure
}

//leanfran:model ensures=result:binary
func ScalarsEqual(a, b Scalars) (bool, bool, bool, bool, bool) {
	return a == b, a.F == b.F, a.C == b.C, a.U != b.U, a.I == b.I
}

//leanfran:model ensures=result:binary
func ScalarsArith(a, b Scalars) (uint64, rune, uint64, int64, bool, bool) {
	return a.F + b.F, a.C - b.C, a.U * b.U, a.I + b.I, a.C < b.C, a.F-b.F > 0
}

//leanfran:model ensures=result:binary
func Aliases(a, b Money) (bool, int64, Money) {
	var total int64
	for _, x := range b.All {
		total += x
	}
	return a.Cents == b.Cents, a.Cents + b.Cents, Money{total, a.All}
}

//leanfran:model ensures=result:binary
func AliasEqual(a, b Holding) (bool, bool, float64) {
	return a == b, a.Share == b.Share, float64(a.Share) + float64(b.Share)
}

//leanfran:model ensures=result:unary
func Kinds(a Kind) (bool, bool, Kind, int) {
	var zero Kind
	n := 0
	switch a {
	case KindSecond(), KindSecond():
		n = 2
	case Kind{}:
		n = 1
	}
	return a == zero, a != KindThird(), zero, n
}

//leanfran:model ensures=result:unary
func Zeros(a int64) (Item, Measure, []string, bool, string) {
	var item Item
	var measure Measure
	var names []string
	var flag bool
	var text string
	return item, measure, names, flag, text
}

//leanfran:model ensures=result:unary
func Fields(a Item) (int, string, int64) {
	copied := a
	a = Item{Name: copied.Name + "x", Xs: copied.Xs}
	n := copied.Measure.N
	for _, x := range a.Xs {
		n += x
	}
	return len(copied.Xs), a.Name, n
}

//leanfran:model ensures=result:nullary
func NilSlice() []int64 { return nil }

//leanfran:model ensures=result:binary
func Appends(xs []int64, n int64) ([]int64, int) {
	out := []int64{n}
	out = append(out, n+1, n+2)
	out = append(out, xs...)
	out[1] = out[2] - out[0]
	out = append(out, out[1])
	out = append(out)
	return out, len(out)
}

//leanfran:model ensures=result:unary
func Nested(xss [][]int64) (int64, []int64) {
	var total int64
	for i, xs := range xss {
		for _, x := range xs {
			if x == 3 {
				continue
			}
			if x > 9 {
				break
			}
			total += x * (int64(i) + 1)
		}
		xss = [][]int64{{100}}
	}
	return total, xss[0]
}

//leanfran:model ensures=result:binary
func ShortCircuit(xs []bool, i int) (bool, bool, bool) {
	return i < len(xs) && xs[i], i >= len(xs) || xs[i], i > 5 && (xs[99] || 1/(i-i) == 1) || i < 3
}

//leanfran:model ensures=result:binary
func Conditions(xs []int64, i int) int64 {
	if i < 0 {
		return -1
	} else if n := len(xs); i >= n {
		return int64(n)
	} else if x := xs[i]; x > 1 {
		return x
	}
	for j := i; j < len(xs) && xs[j] != 7; j++ {
		switch {
		case j == 1:
			continue
		case xs[j] == 5:
			return int64(j)
		}
	}
	return 10 / xs[i]
}

//leanfran:model ensures=result:unary
func Loops(n int8) (int, int8, int) {
	var count int
	var i int8
	for i = n; i < 100; i++ {
		count++
		if count > 40 {
			break
		}
		switch i {
		case 3:
			if count > 2 {
				break
			}
			count += 2
		case 5:
			count += 3
		}
	}
	var k int
	for k = range 4 {
	}
	for range 3 {
		k++
	}
	for j := 0; j < 20; j++ {
		j += k
		k++
	}
	return count, i, k
}

//leanfran:model ensures=result:binary
func Assignments(a, b int64) (x, y int64, text string) {
	a, b = b, a
	x, c := a, b
	{
		x := c + 1
		y = x
	}
	d, e := y, x
	var f, g int64 = 5, -5
	_ = d
	_, e = e, f
	const local = iota + 4
	x, y = swap(x, e+g+local)
	return x, y, text + "t"
}

//leanfran:model ensures=result:binary
func swap(a, b int64) (int64, int64) { return b, a }

//leanfran:model ensures=result:unary
func Failure(n int64) (int64, error) {
	switch {
	case n < 0:
		return 10 / (n + 1), errors.New("negative")
	case n == 0:
		return n, fmt.Errorf("%w %d 100%%")
	case n > 100:
		panic("large")
	}
	return n, nil
}

//leanfran:model ensures=result:unary
func Forwarded(n int64) (int64, error) { return Failure(n - 1) }

//leanfran:model ensures=result:binary
func Order(xs []int64, d int64) int64 {
	ys := []int64{1}
	ys[xs[0]] = 1 / d
	return ys[0] + xs[1]/d
}

//leanfran:model ensures=result:nullary
func Constants() (uint64, int64, uint8, rune, string, bool, int32, int) {
	const big = 1 << 100
	const (
		a = iota
		b
	)
	return math.MaxUint64, math.MinInt64, big >> 93, unicode.MaxRune, "a" + string('b'), b == 1 && len("é") == 2, -1 << 31, -7 / 2 % 2
}

//leanfran:model ensures=result:binary
func UntypedShifts(a uint8, count uint16) (uint16, bool, uint8, uint8, uint64) {
	wide := uint64(1<<count) + 1
	return 1<<count - uint16(a), a == 1<<count, a << count >> count, a & ^(1<<count) | 3, wide &^ 1 << count
}

//leanfran:model ensures=result:binary
func Shadowed(a, b string) (string, bool, bool, int8) { return shadow.Shadows(a, b) }

//leanfran:model ensures=result:binary
func Named(a, b int64) (int64, int64) { return shadow.Names(a, b) }

func main() {
	floats()
	structs()
	slices()
	control()
	integers()
}
