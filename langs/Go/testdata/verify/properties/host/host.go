package host

import "fixture.test/properties.v1/limits"

//leanfran:model spec=fixture.test/properties.v1 refines=succ
func Far(x int64) int64 { return x + limits.One }

//leanfran:model spec=fixture.test/properties.v1 refines=succ
func Near(x int64) int64 { return x + near }

//leanfran:model spec=fixture.test/properties.v1 refines=succ
func Calls(x int64) int64 { return Near(x) }
