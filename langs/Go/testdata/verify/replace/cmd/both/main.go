package main

import (
	"fmt"

	_ "fixture.test/replace/host"
	"fixture.test/replace/loop"
	"fixture.test/replace/spec"
	"fixture.test/replace/user"
)

func main() {
	fmt.Println(spec.SumTo(10), spec.Twice(10), spec.Ten(), user.Thrice(10))
	fmt.Println(spec.SwapTwice(spec.Pair{X: 1, Y: 2}, 3), user.SwapThrice(spec.Pair{X: 4, Y: 5}))
	fmt.Println(spec.Even(3), loop.SuccTwice(1), loop.Direct(1))
}
