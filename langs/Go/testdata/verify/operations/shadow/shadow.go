package shadow

type int = int8

const true = false

//leanfran:model spec=fixture.test/operations ensures=result:unary
func len(xs []int64) int64 { return 7 }

//leanfran:model spec=fixture.test/operations ensures=result:binary
func min(a, b int64) int64 { return b }

//leanfran:model spec=fixture.test/operations ensures=result:binary
func decide(a, b bool) bool { return a != b }

//leanfran:model spec=fixture.test/operations ensures=result:unary
func id(a string) string { return a + "!" }

//leanfran:model spec=fixture.test/operations ensures=result:unary
func Int64(a int64) int64 { return a + 1 }

//leanfran:model spec=fixture.test/operations ensures=result:unary
func Except(a int) int { return a + 1 }

//leanfran:model spec=fixture.test/operations ensures=result:binary
func Go(a, b int64) int64 { return a / b }

//leanfran:model spec=fixture.test/operations ensures=result:binary
func Shadows(a, b string) (string, bool, bool, int) {
	first := decide(a < b, a > b)
	return max(a, b) + id(a), first, true, Except(127)
}

//leanfran:model spec=fixture.test/operations ensures=result:binary
func Names(a, b int64) (int64, int64) {
	return Go(a, b) / Int64(b), Int64(a)%b + len(nil) - min(a, b)
}
