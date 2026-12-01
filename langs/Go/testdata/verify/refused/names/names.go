package names

import "runtime"

const (
	Fixed = "fixed"
	Arch  = runtime.GOARCH + "/"
)

//leanfran:model spec=fixture.test/refused ensures=result:unary
func Size(xs []int64) int64 {
	n := len(xs)
	return int64(n)
}

//leanfran:model spec=fixture.test/refused ensures=result:unary
func Total(xs []int64) (total int64) {
	for _, x := range xs {
		total += x
	}
	return total
}
