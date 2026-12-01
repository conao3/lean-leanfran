package leanfrantest

import (
	"bytes"
	"encoding/json"
	"math"
	"reflect"
	"slices"

	"github.com/conao3/leanfran-go/schema"
)

const (
	shrinkCalls  = 1_000
	shrinkInputs = 10_000
)

func cloneAll(args []reflect.Value) []reflect.Value {
	out := make([]reflect.Value, len(args))
	for i, arg := range args {
		out[i] = clone(arg)
	}
	return out
}

func clone(v reflect.Value) reflect.Value {
	out := reflect.New(v.Type()).Elem()
	out.Set(v)
	switch {
	case v.Kind() == reflect.Slice && !v.IsNil():
		out.Set(reflect.MakeSlice(v.Type(), v.Len(), v.Len()))
		for i := range v.Len() {
			out.Index(i).Set(clone(v.Index(i)))
		}
	case v.Kind() == reflect.Struct:
		for i := range v.NumField() {
			if out.Field(i).CanSet() {
				out.Field(i).Set(clone(v.Field(i)))
			}
		}
	}
	return out
}

// shrink replaces the input of a failure by a simpler input with the same failure.
func (m Model) shrink(fn reflect.Value, input []reflect.Value, found *failure) ([]reflect.Value, *failure) {
	calls, inputs := 0, 0
	counted := reflect.MakeFunc(fn.Type(), func(args []reflect.Value) []reflect.Value {
		calls++
		return fn.Call(args)
	})
	for changed := true; changed; {
		changed = false
		for i := range input {
			shrinkValue(input[i], func(v reflect.Value) bool {
				if calls >= shrinkCalls || inputs >= shrinkInputs {
					return false
				}
				inputs++
				candidate := slices.Clone(input)
				candidate[i] = v
				failure, _ := compare(m, counted, candidate)
				if failure == nil || failure.label != found.label || failure.what != found.what {
					return false
				}
				input, found, changed = candidate, failure, true
				return true
			})
		}
	}
	return input, found
}

type keeps func(reflect.Value) bool

func set[T any](typ reflect.Type, keep keeps, put func(reflect.Value, T)) func(T) bool {
	return func(x T) bool {
		v := reflect.New(typ).Elem()
		put(v, x)
		return keep(v)
	}
}

// shrinkValue offers simpler values to keep and returns the last one that it kept.
func shrinkValue(v reflect.Value, keep keeps) reflect.Value {
	current := v
	accept := func(x reflect.Value) bool {
		ok := keep(x)
		if ok {
			current = x
		}
		return ok
	}
	if named, ok := v.Interface().(interface{ LeanfranDesc() *schema.Desc }); ok {
		if cases := named.LeanfranDesc().Cases; len(cases) > 0 {
			shrinkCase(v, cases, accept)
			return current
		}
	}
	typ := v.Type()
	switch v.Kind() {
	case reflect.Bool:
		if v.Bool() {
			accept(reflect.Zero(typ))
		}
	case reflect.Int, reflect.Int8, reflect.Int16, reflect.Int32, reflect.Int64:
		keepInt := set(typ, accept, reflect.Value.SetInt)
		shrinkSigned(v.Int(), func(n int64) bool { return !v.OverflowInt(n) && keepInt(n) })
	case reflect.Uint, reflect.Uint8, reflect.Uint16, reflect.Uint32, reflect.Uint64:
		shrinkInteger(v.Uint(), set(typ, accept, reflect.Value.SetUint))
	case reflect.Float64:
		shrinkFloat(v.Float(), set(typ, accept, reflect.Value.SetFloat))
	case reflect.String:
		shrinkString([]rune(v.String()), set(typ, accept, func(x reflect.Value, chars []rune) { x.SetString(string(chars)) }))
	case reflect.Slice:
		removeItems(v, accept)
		for i := range current.Len() {
			shrinkValue(current.Index(i), func(item reflect.Value) bool {
				out := clone(current)
				out.Index(i).Set(item)
				return accept(out)
			})
		}
	case reflect.Struct:
		for i := range v.NumField() {
			shrinkValue(current.Field(i), func(field reflect.Value) bool {
				out := clone(current)
				out.Field(i).Set(field)
				return accept(out)
			})
		}
	}
	return current
}

func shrinkCase(v reflect.Value, cases []string, keep keeps) {
	current, err := json.Marshal(v.Interface())
	if err != nil {
		return
	}
	for _, name := range cases {
		data, err := json.Marshal(name)
		if err != nil || bytes.Equal(data, current) {
			return
		}
		out := reflect.New(v.Type())
		if json.Unmarshal(data, out.Interface()) != nil || keep(out.Elem()) {
			return
		}
	}
}

func shrinkInteger(n uint64, keep func(uint64) bool) uint64 {
	if n == 0 || keep(0) {
		return 0
	}
	for before := uint64(0); before != n; {
		before = n
		for step := n / 2; step > 0; step /= 2 {
			for n > step && keep(n-step) {
				n -= step
			}
		}
		for step := uint64(2); step <= 16 && step < n; step++ {
			if keep(n - step) {
				n -= step
				break
			}
		}
	}
	return n
}

func shrinkSigned(n int64, keep func(int64) bool) int64 {
	if n >= 0 {
		return int64(shrinkInteger(uint64(n), func(x uint64) bool { return keep(int64(x)) }))
	}
	n = int64(-shrinkInteger(-uint64(n), func(x uint64) bool { return keep(int64(-x)) }))
	if n < 0 && n != math.MinInt64 && keep(-n) {
		return -n
	}
	return n
}

func shrinkFloat(f float64, keep func(float64) bool) {
	switch whole := math.Trunc(f) + 0; {
	case f == 0:
		if math.Signbit(f) {
			keep(0)
		}
	case math.IsNaN(f):
		_ = keep(0) || keep(1)
	case math.Abs(whole) >= 1<<53:
		if keep(0) || keep(1<<52) || keep(-1<<52) {
			return
		}
		if math.IsInf(f, 0) {
			f = math.Copysign(math.MaxFloat64, f)
			if !keep(f) {
				return
			}
		}
		for keep(f / 2) {
			f /= 2
		}
	case whole == f || keep(whole):
		shrinkSigned(int64(whole), func(n int64) bool { return keep(float64(n)) })
	}
}

func removeItems(v reflect.Value, keep keeps) {
	for size := v.Len(); size > 0; size /= 2 {
		for at := 0; at+size <= v.Len(); {
			rest := reflect.AppendSlice(clone(v.Slice(0, at)), v.Slice(at+size, v.Len()))
			if keep(rest) {
				v = rest
			} else {
				at += size
			}
		}
	}
}

func shrinkString(chars []rune, keep func([]rune) bool) {
	removeItems(reflect.ValueOf(chars), func(v reflect.Value) bool {
		rest := v.Interface().([]rune)
		ok := keep(rest)
		if ok {
			chars = rest
		}
		return ok
	})
	for i, char := range chars {
		next := slices.Clone(chars)
		next[i] = 'a'
		if char != 'a' && keep(next) {
			chars = next
		}
	}
}
