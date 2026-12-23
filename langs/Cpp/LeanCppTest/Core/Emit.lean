import LeanCpp.EmitCpp
import LeanCpp.RuntimeExterns

/-! `Emit <module> <output> <alias>=<root>...` writes a C++ source file with the functions `<root>...` of
the module, and `leanfran_test::<alias>` for each of them.

`Emit --externs <output>` writes a call of every extern of `Init` and `Std` that the runtime implements,
so that the C++ compiler compares the declarations of Lean and of the runtime. -/

open Lean LeanCpp

/-- The result type of `d`, and its parameters with names. -/
private def signature (d : IR.Decl) : Except String (String × Array String × Array String) := do
  let types ← (d.params.filter Emit.liveParam).mapM (Emit.typeName ·.ty)
  let names := (Array.range types.size).map fun i => s!"a_{i}"
  return (← Emit.typeName d.resultType, (types.zip names).map fun (t, a) => s!"{t} {a}", names)

private def forward (d : IR.Decl) (name target : String) : Except String String := do
  let (result, params, names) ← signature d
  let head := s!"{result} {name}({Emit.joinArgs params}) noexcept"
  return s!"{head};\n{head} \{\n    return {target}({Emit.joinArgs names});\n}\n"

private def find (env : Environment) (n : Name) : Except String IR.Decl :=
  match IR.findEnvDecl env n with
  | some d => pure d
  | none => throw s!"no IR for {n}"

/-- The host functions of `ir`, declared before the generated code, and their bridges after it. -/
private def hosts (ir : Emit.Output) (env : Environment) : Except String (String × String) := do
  let mut declarations := ""
  let mut bridges := ""
  for (n, i, host) in ir.bridges do
    let d ← find env n
    let (result, params, _) ← signature d
    let parts := host.splitOn "::"
    let scope := "::".intercalate parts.dropLast
    declarations := declarations ++
      s!"namespace {scope} \{\n{result} {parts.getLast!}({Emit.joinArgs params});\n} // namespace {scope}\n"
    bridges := bridges ++ (← forward d s!"bridge{i}" s!"::{host}")
  return (declarations, if bridges.isEmpty then "" else "\nnamespace {\n" ++ bridges ++ "} // namespace\n")

private def sourceFile (env : Environment) (entries : Array (String × Name)) : Except String String := do
  let ir ← Emit.generate env (entries.map Prod.snd) runtimeExterns (specs := true)
  let (declarations, bridges) ← hosts ir env
  let functions ← entries.mapM fun (alias, root) => do
    let d ← find env root
    let own ← forward d alias (ir.method root)
    -- `<alias>_original` runs the Lean bodies of the replaced functions.
    if ir.original root == ir.method root then return own
    return own ++ (← forward d s!"{alias}_original" (ir.original root))
  return Emit.preamble ++ "\n" ++ declarations ++ ir.source ++ bridges ++ "\nnamespace leanfran_test {\n" ++
    String.join functions.toList ++ "} // namespace leanfran_test\n"

private def runtimeEntries (env : Environment) : Array (String × Name) := Id.run do
  let mut names := #[]
  for idx in [0:env.header.moduleNames.size] do
    for d in IR.declMapExt.getModuleIREntries env idx do
      if let .extern f .. := d then
        if (Leanfran.IRAnalysis.externSymbol env f).any runtimeExterns.contains then names := names.push f
  return names.zipIdx.map fun (n, i) => (s!"call_{i}", n)

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  initSearchPath (← findSysroot)
  let load (module : Name) := importModules #[{module}] {} (loadExts := true)
  let (output, source) ← match args with
    | ["--externs", output] =>
      let env ← load `Std
      let entries := runtimeEntries env
      IO.println s!"{entries.size} externs"
      pure (output, sourceFile env entries)
    | module :: output :: entries =>
      let entries : Array (String × Name) := entries.toArray.map fun e => match e.splitOn "=" with
        | [alias, root] => (alias, root.toName)
        | _ => (e, e.toName)
      pure (output, sourceFile (← load module.toName) entries)
    | _ => throw (IO.userError "usage: Emit --externs <output> | Emit <module> <output> <alias>=<root>...")
  match source with
  | .ok text => IO.FS.writeFile output text; return 0
  | .error e => IO.eprintln s!"error: {e}"; return 1
