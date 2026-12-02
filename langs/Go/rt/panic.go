package rt

import (
	"regexp"
	"runtime"
	"sync/atomic"
)

// LeanPanic is a panic of Lean code that RaisingPanics calls.
type LeanPanic struct {
	Message string
}

func (p *LeanPanic) Error() string { return p.Message }

const raisingPanics = "github.com/conao3/leanfran-go/rt.RaisingPanics"

var raising atomic.Int64

var panicPosition = regexp.MustCompile(`(?s)\APANIC at .*?:\d+:\d+: `)

// RaisingPanics calls a function whose Lean panics raise *LeanPanic instead of returning the default value.
//
//go:noinline
func RaisingPanics(call func()) {
	raising.Add(1)
	defer raising.Add(-1)
	call()
}

func raisePanic(message V) {
	if raising.Load() != 0 && calledFrom(raisingPanics) {
		panic(&LeanPanic{panicPosition.ReplaceAllString(cString(message), "")})
	}
}

func calledFrom(function string) bool {
	pcs := make([]uintptr, 64)
	n := runtime.Callers(2, pcs)
	for n == len(pcs) {
		pcs = make([]uintptr, 4*len(pcs))
		n = runtime.Callers(2, pcs)
	}
	frames := runtime.CallersFrames(pcs[:n])
	for {
		frame, more := frames.Next()
		if frame.Function == function {
			return true
		}
		if !more {
			return false
		}
	}
}
