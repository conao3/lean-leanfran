package main

import (
	"errors"
	"fmt"
	"math"
	"strings"
)

var edges = []int64{
	math.MinInt64, math.MinInt64 + 1, -1<<31 - 1, -1 << 31, -1<<15 - 1, -1 << 15, -129, -128, -127, -9, -2, -1, 0, 1, 2, 3, 7, 8,
	9, 15, 16, 31, 32, 63, 64, 97, 100, 127, 128, 255, 256, 1<<15 - 1, 1 << 15, 1<<16 - 1, 1 << 16, 1<<31 - 1, 1 << 31,
	1<<32 - 1, 1 << 32, 1<<53 - 1, 1 << 53, 1<<53 + 1, math.MaxInt64 - 1, math.MaxInt64,
}

var numbers = []float64{
	0, math.Copysign(0, -1), 1, -1, 0.1, 3, 10, -2.5, 5e-324, -5e-324, 2.2250738585072014e-308, math.MaxFloat64, -math.MaxFloat64,
	1 << 53, 1<<53 + 2, 1e16, math.Inf(1), math.Inf(-1), math.NaN(), math.Float64frombits(0xfff8000000000001),
}

func singles(f func(int64)) {
	for _, x := range edges {
		f(x)
	}
}

func pairs(f func(x, y int64)) {
	for _, x := range edges {
		for _, y := range edges {
			f(x, y)
		}
	}
}

func text(value any) string {
	switch v := value.(type) {
	case float64:
		if math.IsNaN(v) {
			return "nan"
		}
		return fmt.Sprint(math.Float64bits(v))
	case []float64:
		items := make([]string, len(v))
		for i, x := range v {
			items[i] = text(x)
		}
		return "[" + strings.Join(items, " ") + "]"
	case Measure:
		return text(v.X) + "/" + text(v.N)
	case Kind:
		return map[Kind]string{KindFirst(): "first", KindSecond(): "second", KindThird(): "third"}[v]
	case Money:
		return text(v.Cents) + "/" + text(v.All)
	case Item:
		return text(v.Kind) + "/" + text(v.Measure) + "/" + v.Name + "/" + text(v.Xs)
	}
	return fmt.Sprint(value)
}

func show(values ...any) {
	items := make([]string, len(values))
	for i, v := range values {
		items[i] = text(v)
	}
	fmt.Println(strings.Join(items, " "))
}

func fails(value any, err error) {
	if err != nil {
		show("error:", err)
		return
	}
	show(value)
}

func panics(f func()) {
	defer func() {
		if recover() != nil {
			show("failed")
		}
	}()
	f()
}

func floats() {
	show(FloatConstants())
	for _, a := range numbers {
		show(FloatConstant(a))
		show(FloatSwitch(a))
		for _, b := range numbers {
			show(FloatArith(a, b))
			show(FloatArith(a*b, -float64(a*b)))
			show(FloatSum([]float64{a * b, -a}))
			show(FloatCompare(a, b))
			show(FloatBounds(a, b))
			show(FloatSum([]float64{a, b, 0.1, a}))
		}
	}
	show(FloatSum(nil))
}

func structs() {
	kinds := []Kind{KindFirst(), KindSecond(), KindThird(), {}}
	for _, a := range kinds {
		show(Kinds(a))
	}
	for _, a := range numbers {
		for _, b := range numbers {
			show(AliasEqual(Holding{a, 1}, Holding{b, 1}))
			show(AliasEqual(Holding{a, 1}, Holding{b, 2}))
			p, q := Measure{a, 1}, Measure{b, 1}
			show(MeasureEqual(p, q))
			show(MeasureEqual(p, Measure{b, 2}))
			for _, k := range kinds {
				show(KeyEqual(Key{KindFirst(), p, "n"}, Key{k, q, "n"}))
				show(KeyEqual(Key{KindFirst(), p, ""}, Key{k, q, "n"}))
			}
		}
	}
	var scalars []Scalars
	for _, f := range []uint64{0, 1, 9} {
		for _, c := range []rune{0, 'a', 0x10ffff} {
			for _, u := range []uint64{0, math.MaxUint64} {
				scalars = append(scalars, Scalars{f, c, u, math.MinInt64}, Scalars{f, c, u, -1})
			}
		}
	}
	for _, a := range scalars {
		for _, b := range scalars {
			show(ScalarsEqual(a, b))
			show(ScalarsArith(a, b))
		}
	}
	pairs(func(x, y int64) {
		show(Aliases(Money{x, []int64{y}}, Money{y, []int64{x, y}}))
	})
	show(Zeros(1))
	show(Fields(Item{KindThird(), Measure{0, 4}, "ab", []int64{1, 2}}))
}

func slices() {
	show(NilSlice())
	for _, x := range edges {
		show(Appends(nil, x))
		show(Appends([]int64{x, 4}, x))
	}
	panics(func() { show(Nested(nil)) })
	panics(func() { show(Nested([][]int64{nil, {}})) })
	show(Nested([][]int64{{1, 3, 2, 10, 4}, {5}}))
	for i := -1; i < 4; i++ {
		panics(func() { show(ShortCircuit([]bool{true, false}, i)) })
		panics(func() { show(ShortCircuit(nil, i)) })
		for _, xs := range [][]int64{nil, {0}, {1, 0}, {0, 5, 0}, {1, 1, 5}, {-3, 0, 7}} {
			panics(func() { show(Conditions(xs, i)) })
			for _, d := range []int64{0, 2} {
				panics(func() { show(Order(xs, d)) })
			}
		}
	}
}

func control() {
	for n := -128; n < 128; n++ {
		show(Loops(int8(n)))
	}
	singles(func(x int64) {
		panics(func() { fails(Failure(x)) })
		panics(func() { fails(Forwarded(x)) })
	})
	pairs(func(x, y int64) {
		show(Assignments(x, y))
		show(UntypedShifts(uint8(x), uint16(y)))
		panics(func() { show(Named(x, y)) })
	})
	show(Constants())
	show(Shadowed("a", "b"))
	show(Shadowed("b", "a"))
	if errors.Is(errors.New("negative"), errors.New("negative")) {
		show("errors with the same text are equal")
	}
}
