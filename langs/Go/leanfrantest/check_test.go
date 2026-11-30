package leanfrantest

import (
	"fmt"
	"math"
	"reflect"
	"strings"
	"testing"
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

func TestFailureText(t *testing.T) {
	args := valuesOf(uint8(200), "a\n", []uint8{1, 2}, point{-1, 2, "p"}, true)
	want := `n=200, s="a\n", xs=[1, 2], point{X=-1, Y=2, Name="p"}, ok=true`
	if got := arguments([]string{"n", "s", "xs", "_", "ok"}, args); got != want {
		t.Fatalf("got %s, want %s", got, want)
	}
	input := valuesOf(int64(3))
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
		{panics, Model{Ensures: map[string]any{"holds": holds}}, failure{"holds", "holds does not hold", "result: failed: panic: stop"}},
	} {
		var labels []string
		for label := range tt.model.Ensures {
			labels = append(labels, label)
		}
		failed, _ := compare(tt.model, reflect.ValueOf(tt.function), input, labels)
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
	message := m.search(reflect.ValueOf(m.Function), nil, 200, 1)
	if first != 21 || !strings.HasPrefix(message, "late [refines]: mismatch (seed 1, run 20)\n  input: n=") {
		t.Fatalf("call %d: %s", first, message)
	}
	m.Requires = func(n int64) bool { return false }
	if message, want := m.search(reflect.ValueOf(m.Function), nil, 3, 7), "late: only 0 of 3 inputs satisfied requires (seed 7)"; message != want {
		t.Fatalf("got %s, want %s", message, want)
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
