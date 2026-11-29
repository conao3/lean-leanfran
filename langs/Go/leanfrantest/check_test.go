package leanfrantest

import (
	"reflect"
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
	for _, tt := range []struct {
		model           Model
		message, detail string
	}{
		{Model{Refines: func(n int64) (int64, int64) { return n + 1, n }}, " [refines]: mismatch", "\n  expected: (4, 3), got: (3, 4)"},
		{Model{Ensures: map[string]any{"even": func(n, a, b int64) bool { return false }}}, " [even]: even does not hold", "\n  result: (3, 4)"},
		{Model{Ensures: map[string]any{"even": func(n, a, b int64) bool { return false }}, Names: map[string]string{"even": "isEven"}}, " [even]: isEven does not hold", "\n  result: (3, 4)"},
		{Model{Requires: func(n int64) bool { panic("stop") }}, " [requires]: the spec failed: panic: stop", ""},
	} {
		var labels []string
		for label := range tt.model.Ensures {
			labels = append(labels, label)
		}
		failed, _ := compare(tt.model, reflect.ValueOf(swap), input, labels)
		if failed == nil || failed.message != tt.message || failed.detail != tt.detail {
			t.Fatalf("got %+v, want %q %q", failed, tt.message, tt.detail)
		}
	}
	failed, _ := compare(Model{}, reflect.ValueOf(func(n int64) int64 { panic("stop") }), input, nil)
	if failed == nil || failed.message != ": the function failed: panic: stop" {
		t.Fatalf("got %+v", failed)
	}
}

func TestEnvironment(t *testing.T) {
	for _, tt := range []struct {
		text string
		want uint64
		ok   bool
	}{{"", 200, true}, {"7", 7, true}, {"-1", 0, false}, {"x", 0, false}, {"7 ", 0, false}, {"18446744073709551616", 0, false}} {
		t.Setenv("LEANFRAN_RUNS", tt.text)
		n, err := environment("LEANFRAN_RUNS", 64, 200)
		if n != tt.want || (err == nil) != tt.ok {
			t.Fatalf("%q: %d, %v", tt.text, n, err)
		}
	}
}

func TestOptionOrder(t *testing.T) {
	t.Setenv("LEANFRAN_RUNS", "7")
	t.Setenv("LEANFRAN_SEED", "9")
	calls := 0
	model := Model{Name: "id", Function: func(n int64) int64 { calls++; return n }, Refines: func(n int64) int64 { return n }}
	Check(t, model)
	Check(t, model, Runs(3), Seed(2))
	if calls != 10 {
		t.Fatalf("the function ran %d times, want 10", calls)
	}
}
