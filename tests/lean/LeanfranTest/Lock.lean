import Leanfran.Embed

open Lean Leanfran.Embed

namespace LeanfranTest.Lock

#guard Status.all.all fun status => (fromJson? (toJson status)).toOption == some status
#guard Status.all.map toString == #["proved", "sorry", "axioms", "missing", "mismatch", "failed", "unextracted", "stale", "removed"]
#guard (fromJson? (α := Status) (toJson "unchecked")).toOption.isNone
#guard Status.all.filter Status.unmet == #[.failed, .unextracted]

def full : LockObligation := {
  label := "refines", status := .failed, detail := "d", axioms := #["propext"], file := "Proofs/A.lean", line := 3}

def bare : LockObligation := {label := "ge.u32", status := .missing}

def lock : LockSection := {
  inputs := {compiler := "1/4", library := "l", host := "h", proofs := "p"}
  functions := #[{id := "a.f", source := "a", hash := "x", model := "M.f", dependencies := #["a.g"]
                  obligations := #[full, bare], data := Json.mkObj [("k", 1)]}]}

#guard (toJson full).compress ==
  "{\"axioms\":[\"propext\"],\"detail\":\"d\",\"file\":\"Proofs/A.lean\",\"label\":\"refines\",\"line\":3,\"status\":\"failed\"}"
#guard (toJson bare).compress == "{\"label\":\"ge.u32\",\"status\":\"missing\"}"
#guard #[full, bare].all fun o => (fromJson? (toJson o)).toOption == some o
#guard lock.doc.render == "{
  \"inputs\": {
    \"compiler\": \"1/4\",
    \"library\": \"l\",
    \"host\": \"h\",
    \"proofs\": \"p\"
  },
  \"functions\": [
    {
      \"id\": \"a.f\",
      \"source\": \"a\",
      \"hash\": \"x\",
      \"model\": \"M.f\",
      \"dependencies\": [\"a.g\"],
      \"obligations\": [
        {
          \"label\": \"refines\",
          \"status\": \"failed\",
          \"detail\": \"d\",
          \"axioms\": [\"propext\"],
          \"file\": \"Proofs/A.lean\",
          \"line\": 3
        },
        {
          \"label\": \"ge.u32\",
          \"status\": \"missing\"
        }
      ],
      \"data\": {
        \"k\": 1
      }
    }
  ]
}"

def read (text : String) : Option LockSection := (Json.parse text >>= fromJson?).toOption

#guard (read (toJson lock).compress).map (·.doc.render) == some lock.doc.render
#guard (read (lock.doc.render)).map (·.doc.render) == some lock.doc.render
#guard (read ((toJson lock).compress.replace "\"source\"" "\"file\"")).map (·.functions.size) == some 0
#guard (read ((toJson lock).compress.replace "\"missing\"" "\"unchecked\"")).map (·.functions.size) == some 0
#guard (read ((toJson lock).compress.replace "\"inputs\"" "\"input\"")).isNone

def located (text : String) : Bool := (Diagnostics.failure 254 text).message.isEmpty

#guard located "src/a.c:3:1: error: no"
#guard located "error: src/a.c:3:1: no\nmore"
#guard !located "leanfran.toml not found"
#guard !located "src/a.c: clang exited with 1\nsrc/a.c:3:1: error: no"

end LeanfranTest.Lock
