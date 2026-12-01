package refused

import (
	"net/http"
	"os"
	"runtime"

	"fixture.test/ext"
	"fixture.test/refused/names"
	"github.com/conao3/leanfran-go"
)

type Color string

const Red Color = "red"

type Order struct {
	Color Color
	Count int64
}

var _ = leanfran.Lean(`
structure Digit where
  n : Fin 10
  xs : List Int64
inductive Kind where
  | low
  | high
def nullary (_ : ρ) : Bool := true
def unary (_ : α) (_ : ρ) : Bool := true
def binary (_ : α) (_ : β) (_ : ρ) : Bool := true
def ternary (_ : α) (_ : β) (_ : γ) (_ : ρ) : Bool := true
`, leanfran.Models(Order{}))

type tricky string

func (t tricky) KindHigh() Kind { return KindLow() }

//leanfran:model ensures=result:binary
func Product(a, b float64) float64 { return a * b }

//leanfran:model ensures=result:binary
func Quotient(a, b float64) float64 { return (a / b) }

//leanfran:model ensures=result:binary
func NegativeProduct(a, b float64) float64 { return float64(-(a * b)) }

//leanfran:model ensures=result:ternary
func ProductSum(a, b, c float64) float64 { return a*b + float64(c) }

//leanfran:model ensures=result:ternary
func RoundedLate(a, b, c float64) float64 { return float64(a*b - float64(c)) }

//leanfran:model ensures=result:binary
func Sum(a, b float64) float64 { return a + 1 }

//leanfran:model ensures=result:unary
func SumOfField(m []float64) float64 { return float64(m[0]) - m[1] }

//leanfran:model ensures=result:binary
func SumOfLocal(a, b float64) float64 {
	local := 1.5
	for local < 9 {
		local = -a
	}
	return local + 2
}

//leanfran:model ensures=result:binary
func Accumulate(a, b float64) float64 {
	a += float64(b)
	return a
}

//leanfran:model ensures=result:binary
func ProductAssign(a, b float64) float64 {
	a *= b
	return a
}

//leanfran:model ensures=result:binary
func BoundSum(a, b float64) float64 { return min(a, 1) + float64(b) }

//leanfran:model ensures=result:unary
func Target(n int64) int64 {
	if runtime.GOARCH == "amd64" {
		return n
	}
	return 0
}

//leanfran:model ensures=result:unary
func TargetOfProject(n int64) string { return names.Fixed + names.Arch }

//leanfran:model ensures=result:unary
func Separator(n int64) rune { return os.PathSeparator }

//leanfran:model ensures=result:unary
func Outside(n int64) int64 { return n + ext.One }

//leanfran:model ensures=result:unary
func OutsideType(n ext.Number) int64 { return n }

//leanfran:model ensures=result:unary
func Standard(n int64) (int64, string) { return n + http.StatusOK, names.Fixed }

//leanfran:model ensures=result:unary
func FinValue(n uint64) Digit { return Digit{N: n} }

//leanfran:model ensures=result:unary
func OtherField(a Digit) uint64 { return a.N }

//leanfran:model ensures=result:unary
func ListField(a Digit) []int64 { return a.Xs }

//leanfran:model ensures=result:unary
func EnumField(a Order) bool { return a.Color == Red }

//leanfran:model ensures=result:unary
func Method(n int64) Kind { return tricky("").KindHigh() }

//leanfran:model ensures=result:binary
func Interfaces(a, b int64) bool { return any(a) == any(b) }

//leanfran:model ensures=result:binary
func Errors(a, b int64) bool { return os.ErrExist == os.ErrNotExist }

//leanfran:model ensures=result:binary
func Arrays(a, b [2]int64) bool { return a == b }

//leanfran:model ensures=result:unary
func NilCompare(xs []int64) bool { return xs == nil }

//leanfran:model ensures=result:binary
func SignedBits(a, b int64) int64 { return a & b }

//leanfran:model ensures=result:binary
func SignedShift(a int64, b uint8) int64 { return a >> b }

//leanfran:model ensures=result:unary
func SignedNot(a int64) int64 { return ^a }

//leanfran:model ensures=result:unary
func FloatToInt(a float64) int64 { return int64(a) }

//leanfran:model ensures=result:unary
func IntToFloat(a int64) float64 { return float64(a) }

//leanfran:model ensures=result:unary
func Single(a float32) float32 { return a }

//leanfran:model ensures=result:unary
func RangeWrite(n int64) int64 {
	xs := []int64{1, 2, n}
	for i, x := range xs {
		xs[2] = x + int64(i)
	}
	return xs[2]
}

//leanfran:model ensures=result:unary
func AppendAlias(n int64) int64 {
	xs := []int64{1, 2}
	xs = append(xs, n)
	ys := xs
	ys = append(ys, 4)
	xs = append(xs, 5)
	return ys[3]
}

//leanfran:model ensures=result:unary
func AppendOther(xs []int64) []int64 {
	ys := []int64{1}
	ys = append(xs, 1)
	return ys
}

//leanfran:model ensures=result:unary
func AppendInput(xs []int64) []int64 {
	xs = append(xs, 1)
	return xs
}

//leanfran:model ensures=result:unary
func SwapElements(n int64) []int64 {
	xs := []int64{1, n}
	xs[0], xs[1] = xs[1], xs[0]
	return xs
}

//leanfran:model ensures=result:unary
func ElementIncrement(n int64) []int64 {
	xs := []int64{1, n}
	xs[0]++
	return xs
}

//leanfran:model ensures=result:unary
func Copied(xs []int64) []int64 {
	ys := []int64{0, 0}
	copy(ys, xs)
	return ys
}

//leanfran:model ensures=result:unary
func Cleared(n int64) []int64 {
	ys := []int64{n}
	clear(ys)
	return ys
}

//leanfran:model ensures=result:unary
func Capacity(xs []int64) int { return cap(xs) }

//leanfran:model ensures=result:unary
func Sliced(xs []int64) []int64 { return xs[:1] }

//leanfran:model ensures=result:unary
func Keyed(n int64) []int64 { return []int64{2: n} }

//leanfran:model ensures=result:unary
func Variadic(xs ...int64) int { return len(xs) }

//leanfran:model ensures=result:unary
func Recursive(n int64) int64 { return Recursive(n - 1) }

//leanfran:model ensures=result:unary
func NamedError(n int64) (m int64, err error) { return n, err }

//leanfran:model ensures=result:unary
func WrappedError(n int64) (int64, error) { return n, os.ErrExist }

//leanfran:model ensures=result:unary
func TypeSwitch(x any) int64 {
	switch x.(type) {
	case int64:
		return 1
	}
	return 0
}

//leanfran:model ensures=result:unary
func MixedBreak(n int64) int64 {
	for i := range n {
		switch i {
		case 2:
			if n > 5 {
				break
			}
			continue
		}
	}
	return n
}

//leanfran:model ensures=result:unary
func ShiftAssign(n uint8) uint8 {
	n <<= 1
	return n
}

//leanfran:model ensures=result:unary
func DivideAssign(n int64) int64 {
	n /= 2
	return n
}

type Count int64

//leanfran:model ensures=result:unary
func NamedInt(n Count) Count { return n + 1 }

//leanfran:model ensures=result:unary
func FloatIncrement(x float64) float64 {
	x++
	return x
}
