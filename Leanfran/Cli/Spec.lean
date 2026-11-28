namespace Leanfran.Cli

inductive Arity where
  | flag
  | one
  | many
  deriving BEq, Inhabited

structure Opt where
  name : String
  arity : Arity := .one
  metavar : String := "<value>"
  required : Bool := false
  default? : Option String := none
  choices : Array String := #[]
  description : String
  deriving Inhabited

structure Parsed where
  values : Array (String × Array String) := #[]
  deriving Inhabited

def Parsed.flag (parsed : Parsed) (name : String) : Bool :=
  parsed.values.any (·.1 == name)

def Parsed.many (parsed : Parsed) (name : String) : Array String :=
  ((parsed.values.find? (·.1 == name)).map (·.2)).getD #[]

def Parsed.get? (parsed : Parsed) (name : String) : Option String :=
  (parsed.many name)[0]?

def Parsed.getD (parsed : Parsed) (name fallback : String) : String :=
  (parsed.get? name).getD fallback

structure Command where
  name : String
  summary : String
  options : Array Opt := #[]
  details : String := ""
  run : Parsed → IO UInt32

structure Program where
  name : String
  synopsis : Array String
  commands : Array Command
  notes : String := ""

end Leanfran.Cli
