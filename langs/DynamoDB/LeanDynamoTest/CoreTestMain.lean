import LeanDynamoTest.CoreTest

open Lean

/-- Checks the table of operations against the declarations of Lean, and the values of `CoreTest.lean`. -/
def main : IO UInt32 := do
  initSearchPath (← findSysroot)
  let env ← importModules #[{module := `Init}, {module := `Std}] {}
  let ctx : Core.Context := {fileName := "<test>", fileMap := default, maxHeartbeats := 0}
  try discard <| (LeanDynamo.Domain.checkPrimitives.toIO ctx {env})
  catch error => IO.eprintln s!"dynamodb-core-test: {error}"; return 1
  unless env.contains LeanDynamo.Domain.stringPattern do
    IO.eprintln "dynamodb-core-test: the instance for String patterns does not exist"
    return 1
  for failure in LeanDynamoTest.failures do IO.eprintln s!"dynamodb-core-test: {failure}"
  unless LeanDynamoTest.failures.isEmpty do return 1
  IO.println "dynamodb-core-test: ok"
  return 0
