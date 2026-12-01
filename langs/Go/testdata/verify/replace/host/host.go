package host

import "fixture.test/replace/spec"

//leanfran:model spec=fixture.test/replace/spec refines=sumTo
func sumTo(n uint8) uint64 {
	return uint64(n) * (uint64(n) + 1) / 2
}

//leanfran:model spec=fixture.test/replace/spec refines=swap
func Swap(p spec.Pair, k int) (spec.Pair, error) {
	return spec.Pair{X: p.Y, Y: int64(k)}, nil
}
