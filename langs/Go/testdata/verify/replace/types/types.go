package types

import "github.com/conao3/leanfran-go"

type Amount struct {
	Value int `leanfran:"ge=0"`
	Notes []string
}

var _ = leanfran.Lean(`
@[noinline] def double (a : GoValues.Amount) : GoValues.Amount := {a with Value := a.Value + a.Value}
def quadruple (a : GoValues.Amount) : GoValues.Amount := double (double a)

inductive Color where
  | red
  | green
@[noinline] def next (c : Color) : Color := match c with | .red => .green | .green => .red
def again (c : Color) : Color := next (next (next c))

@[noinline] def half (x : Float) : Float := x / 2
def quarter (x : Float) : Float := half (half x)

@[noinline] def firstText (xs : Array String) (s : String) : String := xs.getD 0 s
def firstTexts (xs : Array String) (s : String) : String := firstText xs s ++ firstText #[] s
`, leanfran.Models(Amount{}))

//leanfran:model refines=double
func DoubleHost(a Amount) Amount {
	return Amount{Value: a.Value + a.Value, Notes: a.Notes}
}

//leanfran:model refines=next
func NextHost(c Color) Color {
	if c == ColorRed() {
		return ColorGreen()
	}
	return ColorRed()
}

//leanfran:model refines=half
func HalfHost(x float64) float64 {
	return float64(x / 2)
}

//leanfran:model refines=firstText
func FirstTextHost(xs []string, s string) string {
	for _, x := range xs {
		return x
	}
	return s
}
