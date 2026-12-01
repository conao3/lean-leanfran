package properties

import "github.com/conao3/leanfran-go"

type Amount struct {
	Value int64 `leanfran:"ge=0"`
	Note  string
}

var _ = leanfran.Lean(`
def succ (x : Int64) : Int64 := x + 1
def even (x : Int64) : Bool := x % 2 == 0
def negated (x r : Int64) : Bool := r == -x
def atLeast (x r : Int64) : Bool := r ≥ x
def flipSpec (b : Bool) : Bool := !b
def panicSpec (x : Int64) : Int64 := if x > 100 then panic! "spec too big" else x
def panicEnsures (x _r : Int64) : Bool := if x > 100 then panic! "ensures too big" else true
def noteSpec (a : GoValues.Amount) : Int64 := Int64.ofNat a.Note.utf8ByteSize
def basicBytes (s : String) : Int64 :=
  s.toList.foldl (fun n c => n + if c.toNat < 0x80 then 1 else if c.toNat < 0x800 then 2 else 3) 0
`, leanfran.Models(Amount{}))

//leanfran:model refines=succ requires=even
func Wrong(x int64) int64 {
	if x > 100 {
		return x
	}
	return x + 1
}

//leanfran:model refines=succ
func Panics(x int64) int64 {
	if x > 100 {
		panic("too big")
	}
	return x + 1
}

//leanfran:model ensures=negated:negated,at_least:atLeast
func Two(x int64) int64 { return x - 1 }

//leanfran:model refines=flipSpec
func Flip(b bool) bool { return !b }

//leanfran:model refines=panicSpec
func BadSpec(x int64) int64 { return x }

//leanfran:model ensures=small:panicEnsures
func BadEnsures(x int64) int64 { return x }

//leanfran:model refines=noteSpec
func NoteSize(a Amount) int64 { return int64(min(len(a.Note), 3)) }

//leanfran:model refines=basicBytes
func Bytes(s string) int64 { return int64(len(s)) }
