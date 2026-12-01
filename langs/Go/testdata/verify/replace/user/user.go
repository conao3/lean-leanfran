package user

import "github.com/conao3/leanfran-go"

var _ = leanfran.Lean(`
def thrice (n : UInt8) : UInt64 := LeanGoEmbed.B666978747572652e746573742f7265706c6163652f73706563.sumTo n * 3
def total (n : UInt64) : UInt64 := fixtureSum n
where fixtureSum (n : UInt64) : UInt64 := LeanGoEmbed.B666978747572652e746573742f7265706c6163652f73616d65.sumTo n + 1
def swapThrice (p : Pair) : Pair := swap (swap (swap p 1) 2) 3
def first (xs : Array Int64) : Int64 := LeanGoEmbed.B666978747572652e746573742f7265706c6163652f73616d65.firstOr xs 5 + 1
`, leanfran.Uses("fixture.test/replace/spec", "fixture.test/replace/same"))
