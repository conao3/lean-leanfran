package leanfrantest

import (
	"fmt"
	"math"
	"math/rand/v2"
	"reflect"
	"slices"
	"strings"
	"testing"

	"github.com/conao3/leanfran-go/rt"
)

type point struct {
	X, Y int8
	Name string
}

func valuesOf(args ...any) []reflect.Value {
	out := make([]reflect.Value, len(args))
	for i, arg := range args {
		out[i] = reflect.ValueOf(arg)
	}
	return out
}

func TestTrialAfterManyDiscards(t *testing.T) {
	s := sampler{rng: rand.New(rand.NewPCG(1, 0)), trial: 100 * maxRuns}
	if got := edge(&s, []int{1, 2, 3, 4, 5, 6}, func() int { return 7 }); got < 1 || got > 7 {
		t.Fatalf("unexpected sample %d", got)
	}
}

func TestSpecCannotChangeTheHostInput(t *testing.T) {
	m := Model{Refines: func(xs []int) int {
		xs[0] = 0
		return 0
	}}
	input := valuesOf([]int{1})
	failed, _ := compare(m, reflect.ValueOf(func(xs []int) int { return xs[0] }), input)
	if failed == nil || failed.what != "mismatch" || input[0].Index(0).Int() != 1 {
		t.Fatalf("spec changed the comparison: %v, %v", failed, input)
	}
}

func TestFailureText(t *testing.T) {
	args := valuesOf(uint8(200), "a\n", []uint8{1, 2}, point{-1, 2, "p"}, true)
	want := `n=200, s="a\n", xs=[1, 2], point{X=-1, Y=2, Name="p"}, ok=true`
	if got := arguments([]string{"n", "s", "xs", "_", "ok"}, args); got != want {
		t.Fatalf("got %s, want %s", got, want)
	}
	input := valuesOf(int64(3))
	id := func(n int64) int64 { return n }
	swap := func(n int64) (int64, int64) { return n, n + 1 }
	panics := func(n int64) int64 { panic("stop") }
	holds := func(n, r int64) bool { return true }
	for _, tt := range []struct {
		function any
		model    Model
		want     failure
	}{
		{swap, Model{Refines: func(n int64) (int64, int64) { return n + 1, n }}, failure{"refines", "mismatch", "expected: (4, 3), got: (3, 4)"}},
		{swap, Model{Ensures: map[string]any{"even": func(n, a, b int64) bool { return false }}}, failure{"even", "even does not hold", "result: (3, 4)"}},
		{swap, Model{Ensures: map[string]any{"even": func(n, a, b int64) bool { return false }}, Names: map[string]string{"even": "isEven"}}, failure{"even", "isEven does not hold", "result: (3, 4)"}},
		{swap, Model{Requires: func(n int64) bool { panic("stop") }}, failure{"requires", "the spec failed", "error: panic: stop"}},
		{panics, Model{Refines: func(n int64) int64 { return n }}, failure{"refines", "mismatch", "expected: 3, got: failed: panic: stop"}},
		{id, Model{Refines: func(n string) int64 { return 0 }}, failure{"refines", "the spec failed", "error: argument 1 has type int64, the spec expects string"}},
		{id, Model{Refines: func(n, m int64) int64 { return 0 }}, failure{"refines", "the spec failed", "error: the spec takes 2 arguments, not 1"}},
		{id, Model{Refines: func() int64 { return 0 }}, failure{"refines", "the spec failed", "error: the spec takes 0 arguments, not 1"}},
		{id, Model{Refines: func(n int64) uint64 { return uint64(n) }}, failure{"refines", "mismatch", "expected: 3 (uint64), got: 3 (int64)"}},
		{id, Model{Requires: func(n string) bool { return true }}, failure{"requires", "the spec failed", "error: argument 1 has type int64, the spec expects string"}},
		{id, Model{Ensures: map[string]any{"holds": func(n int64, r string) bool { return true }}}, failure{"holds", "the spec failed", "error: argument 2 has type int64, the spec expects string"}},
		{id, Model{Ensures: map[string]any{"holds": func(n, r int64) int64 { return n }}}, failure{"holds", "the spec failed", "error: the predicate returns int64, not bool"}},
		{panics, Model{Ensures: map[string]any{"holds": holds}}, failure{"holds", "holds does not hold", "result: failed: panic: stop"}},
	} {
		for label := range tt.model.Ensures {
			tt.model.Order = append(tt.model.Order, label)
		}
		failed, _ := compare(tt.model, reflect.ValueOf(tt.function), input)
		if failed == nil || *failed != tt.want {
			t.Fatalf("got %+v, want %+v", failed, tt.want)
		}
	}
}

func TestRunsCountAcceptedInputs(t *testing.T) {
	calls, first := 0, 0
	m := Model{
		Name: "late", Params: []string{"n"},
		Requires: func(n int64) bool { return n%2 == 0 }, Refines: func(n int64) int64 { return n },
	}
	m.Function = func(n int64) int64 {
		calls++
		if calls > 20 {
			first = calls
			return n + 1
		}
		return n
	}
	message := m.search(reflect.ValueOf(m.Function), 200, 1)
	if first < 21 || message != "late [refines]: mismatch (seed 1, run 20)\n  input: n=0\n  expected: 0, got: 1" {
		t.Fatalf("call %d: %s", first, message)
	}
	m.Requires = func(n int64) bool { return false }
	if message, want := m.search(reflect.ValueOf(m.Function), 3, 7), "late: only 0 of 3 inputs satisfied requires (seed 7)"; message != want {
		t.Fatalf("got %s, want %s", message, want)
	}
}

func searchMessage(function any, m Model) string {
	m.Name, m.Params = "f", []string{"x"}
	return m.search(reflect.ValueOf(function), 200, 1)
}

func TestShrink(t *testing.T) {
	succ := func(x int64) int64 { return x + 1 }
	late := func(x int64) int64 {
		if x > 100 {
			return x
		}
		return x + 1
	}
	even := func(x int64) bool { return x%2 == 0 }
	never := func(x int64) int64 { panic("too big") }
	for _, tt := range []struct {
		function any
		model    Model
		want     string
	}{
		{late, Model{Refines: succ}, "f [refines]: mismatch (seed 1, run 4)\n  input: x=101\n  expected: 102, got: 101"},
		{late, Model{Requires: even, Refines: succ}, "f [refines]: mismatch (seed 1, run 3)\n  input: x=102\n  expected: 103, got: 102"},
		{never, Model{Refines: succ}, "f [refines]: mismatch (seed 1, run 0)\n  input: x=0\n  expected: 1, got: failed: panic: too big"},
		{func(x int64) int64 { return min(x, -x) }, Model{Refines: func(x int64) int64 { return x }}, "f [refines]: mismatch (seed 1, run 1)\n  input: x=1\n  expected: 1, got: -1"},
		{func(x int8) int8 { return max(x, -7) }, Model{Refines: func(x int8) int8 { return x }}, "f [refines]: mismatch (seed 1, run 3)\n  input: x=-8\n  expected: -8, got: -7"},
		{func(x uint64) uint64 { return x &^ (1 << 40) }, Model{Refines: func(x uint64) uint64 { return x }}, "f [refines]: mismatch (seed 1, run 2)\n  input: x=1099511627776\n  expected: 1099511627776, got: 0"},
		{func(x float64) float64 { return min(x, 2.5) }, Model{Refines: func(x float64) float64 { return x }}, "f [refines]: mismatch (seed 1, run 5)\n  input: x=3\n  expected: 3, got: 2.5"},
		{func(x float64) bool { return x != x }, Model{Refines: func(x float64) bool { return false }}, "f [refines]: mismatch (seed 1, run 24)\n  input: x=NaN\n  expected: false, got: true"},
		{func(x float64) bool { return x > math.MaxFloat64 }, Model{Refines: func(x float64) bool { return false }}, "f [refines]: mismatch (seed 1, run 23)\n  input: x=+Inf\n  expected: false, got: true"},
		{func(x float64) float64 { return x + 0 }, Model{Refines: func(x float64) float64 { return x }}, "f [refines]: mismatch (seed 1, run 1)\n  input: x=-0\n  expected: -0, got: 0"},
		{func(x [2]int64) bool { return false }, Model{Refines: func(x [2]int64) bool { return false }}, "f: argument 1: unsupported type [2]int64"},
		{func(x []string) int { return len(slices.Compact(x)) }, Model{Refines: func(x []string) int { return len(x) }}, "f [refines]: mismatch (seed 1, run 6)\n  input: x=[\"aé1界1A\", \"aé1界1A\"]\n  expected: 2, got: 1"},
		{func(x bool) bool { return !x }, Model{Refines: func(x bool) bool { return x }}, "f [refines]: mismatch (seed 1, run 0)\n  input: x=false\n  expected: false, got: true"},
		{func(x string) int64 { return min(int64(len(x)), 2) }, Model{Refines: func(x string) int64 { return int64(len(x)) }}, "f [refines]: mismatch (seed 1, run 4)\n  input: x=\"界\"\n  expected: 3, got: 2"},
		{func(x []int64) int64 { return int64(len(x)) }, Model{Refines: func(x []int64) int64 { return min(int64(len(x)), 1) }}, "f [refines]: mismatch (seed 1, run 6)\n  input: x=[0, 0]\n  expected: 1, got: 2"},
		{func(x point) int8 { return x.X }, Model{Refines: func(x point) int8 { return min(x.X, 5) }}, "f [refines]: mismatch (seed 1, run 4)\n  input: x=point{X=6, Y=0, Name=\"\"}\n  expected: 5, got: 6"},
		{func(x []int64) int64 {
			for i := range x {
				x[i] = 9
			}
			return 0
		}, Model{Refines: func(x []int64) int64 { return int64(len(x)) }}, "f [refines]: mismatch (seed 1, run 1)\n  input: x=[0]\n  expected: 1, got: 0"},
	} {
		if got := searchMessage(tt.function, tt.model); got != tt.want {
			t.Errorf("got %s, want %s", got, tt.want)
		}
	}
}

func TestShrinkCalls(t *testing.T) {
	calls := 0
	message := searchMessage(func(x int64) int64 { calls++; return x }, Model{Refines: func(x int64) int64 {
		if x > 1_000_000 && x%1_000_003 == 0 {
			return x
		}
		return x + 1
	}})
	if !strings.HasPrefix(message, "f [refines]: mismatch (seed 1, run 0)") || calls > 1+shrinkCalls {
		t.Fatalf("%d calls: %s", calls, message)
	}
}

func TestShrinkKeepsTheFailure(t *testing.T) {
	got := searchMessage(func(x int64) int64 { return x }, Model{Order: []string{"later", "early"}, Ensures: map[string]any{
		"early": func(x, _ int64) bool { return x < 1 },
		"later": func(x, _ int64) bool { return x < 100 },
	}, Names: map[string]string{"later": "isLater", "early": "isEarly"}})
	if want := "f [early]: isEarly does not hold (seed 1, run 1)\n  input: x=1\n  result: 1"; got != want {
		t.Errorf("got %s, want %s", got, want)
	}
}

func TestOrder(t *testing.T) {
	no := func(x, _ int64) bool { return false }
	m := Model{Name: "f", Order: []string{"zero", "any"}, Ensures: map[string]any{"any": no, "zero": no}}
	if err := m.checkOrder(); err != nil {
		t.Fatal(err)
	}
	if got := searchMessage(func(x int64) int64 { return x }, m); !strings.HasPrefix(got, "f [zero]: zero does not hold (seed 1, run 0)") {
		t.Error(got)
	}
	for _, order := range [][]string{nil, {"zero"}, {"zero", "zero"}, {"zero", "any", "any"}} {
		m.Order = order
		if err := m.checkOrder(); err == nil || err.Error() != "f: Order must list each label of Ensures once" {
			t.Errorf("%v: %v", order, err)
		}
	}
}

func leanPanic(message string) {
	rt.Lean_dec(rt.Lean_panic_fn(rt.Lean_box(0), rt.Lean_mk_string(message)))
}

func TestSpecificationPanics(t *testing.T) {
	spec := func(x int64) int64 {
		leanPanic("PANIC at B61.spec B61:11:51: spec too big")
		return 0
	}
	function := func(x int64) int64 {
		if x == 2 {
			leanPanic("the function continues")
		}
		return x
	}
	want := "f [refines]: the spec failed (seed 1, run 0)\n  input: x=0\n  error: panic: spec too big"
	if got := searchMessage(function, Model{Refines: spec}); got != want {
		t.Errorf("got %s, want %s", got, want)
	}
	done := make(chan any)
	rt.RaisingPanics(func() {
		go func() {
			defer func() { done <- recover() }()
			leanPanic("another goroutine continues")
		}()
		if caught := <-done; caught != nil {
			t.Errorf("another goroutine raised %v", caught)
		}
	})
	if got := searchMessage(function, Model{Refines: func(x int64) int64 { return x }}); got != "" {
		t.Error(got)
	}
}

func TestSettings(t *testing.T) {
	const runs, seed = "LEANFRAN_RUNS", "LEANFRAN_SEED"
	for _, tt := range []struct {
		name, text string
		want       uint64
	}{{runs, "", 200}, {runs, "007", 7}, {runs, "2147483647", 2147483647}, {seed, "", 1}, {seed, "0", 0}, {seed, "9223372036854775807", math.MaxInt64}} {
		t.Setenv(tt.name, tt.text)
		gotRuns, gotSeed, err := settings{}.values()
		if got := map[string]uint64{runs: uint64(gotRuns), seed: gotSeed}[tt.name]; got != tt.want || err != nil {
			t.Fatalf("%s=%q: %d, %v", tt.name, tt.text, got, err)
		}
		t.Setenv(tt.name, "")
	}
	for name, texts := range map[string][]string{
		runs: {"-1", "+5", " 5", "x", "0", "2147483648"},
		seed: {"-1", "x", "1.5", "9223372036854775808", "99999999999999999999"},
	} {
		for _, text := range texts {
			t.Setenv(name, text)
			ends := map[string]string{runs: "1 and 2147483647", seed: "0 and 9223372036854775807"}[name]
			want := fmt.Sprintf("leanfran: %s must be a decimal number between %s (got %q)", name, ends, text)
			if _, _, err := (settings{}).values(); err == nil || err.Error() != want {
				t.Fatalf("got %v, want %s", err, want)
			}
		}
		t.Setenv(name, "")
	}
	for _, tt := range []struct {
		option Option
		want   string
	}{
		{Runs(0), "leanfran: Runs must be a decimal number between 1 and 2147483647 (got 0)"},
		{Seed(1 << 63), "leanfran: Seed must be a decimal number between 0 and 9223372036854775807 (got 9223372036854775808)"},
	} {
		var s settings
		tt.option(&s)
		if _, _, err := s.values(); err == nil || err.Error() != tt.want {
			t.Fatalf("got %v, want %s", err, tt.want)
		}
	}
}

func TestOptionOrder(t *testing.T) {
	t.Setenv("LEANFRAN_RUNS", "7")
	t.Setenv("LEANFRAN_SEED", "9")
	calls := 0
	model := Model{Name: "id", Function: func(n int64) int64 { calls++; return n }, Refines: func(n int64) int64 { return n }}
	Check(t, model)
	t.Setenv("LEANFRAN_RUNS", "x")
	t.Setenv("LEANFRAN_SEED", "x")
	Check(t, model, Runs(3), Seed(2))
	if calls != 10 {
		t.Fatalf("the function ran %d times, want 10", calls)
	}
}
