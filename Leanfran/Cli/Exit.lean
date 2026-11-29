namespace Leanfran.Cli.Exit

def ok : UInt32 := 0
def unmet : UInt32 := 1
def usage : UInt32 := 252
def content : UInt32 := 254
def environment : UInt32 := 255

def codes : String :=
  "exit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), " ++
  "252 invalid parameters, 254 input that cannot be converted, 255 other errors"

def message (text : String) : IO Unit :=
  IO.eprintln s!"leanfran: {text}"

def fileError (file : String) (error : IO.Error) : String :=
  match error with
  | .noFileOrDirectory .. => s!"{file}: no such file"
  | error => s!"{file}: {((toString error).splitOn "\n").headD ""}"

def fail (code : UInt32) (text : String) : IO UInt32 := do
  message text
  return code

def usageError (place text : String) : IO UInt32 := do
  message text
  message s!"see '{place} --help'"
  return usage

def guard (action : IO UInt32) : IO UInt32 := do
  try action
  catch error => fail environment (toString error)

end Leanfran.Cli.Exit
