package loop

import (
	"fixture.test/replace/loop/impl"
	"github.com/conao3/leanfran-go"
)

var _ = leanfran.Lean(`
@[noinline] def succ (x : Int64) : Int64 := x + 1
def succTwice (x : Int64) : Int64 := succ (succ x)
`)

func Direct(x int64) int64 {
	return impl.Succ(x)
}
