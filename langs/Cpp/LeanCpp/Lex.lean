import Leanfran.Embed.Types

/-! A scanner of the tokens of C++20 source. It runs no compiler and no user code.

Offsets count the code points of the text after a byte order mark is dropped and each CRLF becomes LF. Lines and
columns start at 1, and columns count code points. -/

open Lean
open Leanfran.Embed (MapEntry)

namespace LeanCpp.Lex

structure Source where
  chars : Array Char
  /-- The offset in the bytes of the file of each character, and that of the end. -/
  bytes : Array Nat
  /-- The offset of the first character of each line. -/
  lines : Array Nat
  deriving Inhabited

structure Position where
  line : Nat
  column : Nat
  deriving Inhabited, BEq, Repr

structure Error where
  line : Nat
  column : Nat
  message : String
  deriving Inhabited, Repr

def Source.ofString (text : String) : Source := Id.run do
  let mut chars := Array.emptyWithCapacity text.utf8ByteSize
  let mut bytes := Array.emptyWithCapacity text.utf8ByteSize
  let mut lines := #[0]
  let mut offset := 0
  for c in text.toList do
    if offset == 0 && c == '\uFEFF' then
      offset := c.utf8Size
      continue
    if c == '\n' && chars.back? == some '\r' then
      chars := chars.pop.push '\n'
    else
      chars := chars.push c
      bytes := bytes.push offset
    if c == '\n' then lines := lines.push chars.size
    offset := offset + c.utf8Size
  return {chars, bytes := bytes.push offset, lines}

/-- The index of the last value that is at most `x`, in ascending `values`. -/
private def lastAtMost (values : Array Nat) (x : Nat) : Nat := Id.run do
  let mut low := 0
  let mut high := values.size
  while low + 1 < high do
    let middle := (low + high) / 2
    if values[middle]! ≤ x then low := middle else high := middle
  return low

def Source.position (s : Source) (offset : Nat) : Position :=
  let line := lastAtMost s.lines offset
  {line := line + 1, column := offset - s.lines[line]! + 1}

/-- The offset of the character that holds the byte `byte` of the file. -/
def Source.ofByte (s : Source) (byte : Nat) : Nat := lastAtMost s.bytes byte

def Source.slice (s : Source) (start stop : Nat) : String :=
  String.ofList (s.chars.extract start stop).toList

def Source.error (s : Source) (offset : Nat) (message : String) : Error :=
  let {line, column} := s.position offset
  {line, column, message}

inductive Kind where
  | identifier
  | number
  | char
  | string
  | rawString
  | punctuator
  | headerName
  deriving BEq, Inhabited, Repr

def Kind.name : Kind → String
  | .identifier => "identifier"
  | .number => "number"
  | .char => "char"
  | .string => "string"
  | .rawString => "raw-string"
  | .punctuator => "punctuator"
  | .headerName => "header-name"

structure Token where
  kind : Kind
  /-- The spelling without line continuations. -/
  text : String
  start : Nat
  stop : Nat
  /-- The range of the characters between the parentheses of a raw string literal. -/
  content : Nat × Nat := (0, 0)
  deriving Inhabited

structure Directive where
  name : String
  tokens : Array Token
  start : Nat
  stop : Nat
  deriving Inhabited

private inductive Item where
  | token (t : Token)
  | directive (d : Directive)
  deriving Inhabited

/-- A conditional group from `#if` to the end of `#endif`. -/
structure Region where
  start : Nat
  stop : Nat
  /-- The directives `#if`, `#ifdef`, `#ifndef`, `#elif`, `#elifdef`, `#elifndef` and `#else` of the group. -/
  branches : Array Directive
  /-- Whether the group is the include guard of the whole file. -/
  guard : Bool := false
  deriving Inhabited

structure Component where
  name : String
  inline : Bool := false
  deriving Inhabited, BEq, Repr

def Component.anonymous (c : Component) : Bool := c.name.isEmpty

/-- One definition of a namespace. A namespace that the file reopens has a `Namespace` for each definition. -/
structure Namespace where
  path : Array Component
  start : Nat
  /-- The offsets of the names in the definition, which are the last ones of `path`. An unnamed one has that of `{`. -/
  names : Array Nat
  /-- The offsets after `{` and of `}`. -/
  bodyStart : Nat
  bodyStop : Nat
  deriving Inhabited

structure Argument where
  tokens : Array Token
  start : Nat
  stop : Nat
  deriving Inhabited

/-- A use of a macro outside the preprocessing directives. -/
structure Call where
  name : String
  /-- `none` for a name without parentheses. -/
  arguments? : Option (Array Argument)
  start : Nat
  stop : Nat
  deriving Inhabited

/-- A name before `(` in a declaration at the scope of a file or of a namespace. -/
structure Declared where
  scope : Array Component
  /-- The name as written, with its qualifiers. -/
  name : Array String
  start : Nat
  deriving Inhabited

structure File where
  source : Source
  tokens : Array Token := #[]
  directives : Array Directive := #[]
  regions : Array Region := #[]
  namespaces : Array Namespace := #[]
  calls : Array Call := #[]
  declared : Array Declared := #[]
  deriving Inhabited

def blockMacro : String := "LEANFRAN_BLOCK"
def modelMacro : String := "LEANFRAN_MODEL"

namespace Source

/-- The offset after the line continuations that start at `i`. -/
private partial def unsplice (s : Source) (i : Nat) : Nat := Id.run do
  if s.chars[i]? != some '\\' then return i
  let mut j := i + 1
  while s.chars[j]?.any (fun c => c == ' ' || c == '\t' || c == '\x0b' || c == '\x0c' || c == '\r') do j := j + 1
  if s.chars[j]? == some '\n' then return s.unsplice (j + 1) else return i

private def next (s : Source) (i : Nat) : Nat := s.unsplice (i + 1)

private def at? (s : Source) (i : Nat) : Option Char := s.chars[i]?

end Source

private def isIdentStart (c : Char) : Bool := c.isAlpha || c == '_' || c == '$' || c.toNat > 127
private def isIdentChar (c : Char) : Bool := isIdentStart c || c.isDigit

private def punctuators : List String :=
  ["%:%:", "<<=", ">>=", "...", "<=>", "->*", "::", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=", "&&", "||",
    "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "##", ".*", "<%", "%>", "<:", ":>", "%:"]

private def digraphs : List (String × String) :=
  [("<%", "{"), ("%>", "}"), ("<:", "["), (":>", "]"), ("%:", "#"), ("%:%:", "##")]

/-- The offsets of up to `count` characters from `i` without line continuations. -/
private def logical (s : Source) (i count : Nat) : Array Nat := Id.run do
  let mut offsets := #[]
  let mut i := s.unsplice i
  for _ in [0:count] do
    if i ≥ s.chars.size then break
    offsets := offsets.push i
    i := s.next i
  return offsets

private def punctuator (s : Source) (i : Nat) : Token := Id.run do
  let offsets := logical s i 4
  let chars := offsets.toList.map (s.chars[·]!)
  let mut found := (punctuators.find? fun p => p.toList.isPrefixOf chars).getD (String.ofList (chars.take 1))
  -- `<::` is `<` and `::` unless `:` or `>` follows.
  if found == "<:" && chars[2]? == some ':' && !(chars[3]? == some ':' || chars[3]? == some '>') then found := "<"
  return {kind := .punctuator, text := (digraphs.lookup found).getD found, start := i,
          stop := offsets[found.length - 1]! + 1}

/-- The end and the spelling of the characters from `i` while `keep` accepts the character and the one before it. -/
private def span (s : Source) (i : Nat) (keep : Char → Char → Bool) : Nat × String := Id.run do
  let mut text := (s.chars[i]!).toString
  let mut stop := i + 1
  let mut last := s.chars[i]!
  let mut j := s.next i
  while j < s.chars.size && keep last s.chars[j]! do
    last := s.chars[j]!
    text := text.push last
    stop := j + 1
    j := s.next j
  return (stop, text)

private def number (s : Source) (i : Nat) : Token := Id.run do
  let mut text := ""
  let mut stop := i
  let mut j := i
  while j < s.chars.size do
    let c := s.chars[j]!
    let last := text.toList.getLast?.getD ' '
    let continues := isIdentChar c || c == '.' || ((c == '+' || c == '-') && "eEpP".contains last) ||
      (c == '\'' && (s.at? (s.next j)).any isIdentChar)
    unless continues do break
    text := text.push c
    stop := j + 1
    j := s.next j
  return {kind := .number, text, start := i, stop}

/-- The user-defined suffix of a literal that ends at `i`. -/
private def suffix (s : Source) (i : Nat) : Nat × String :=
  let j := s.unsplice i
  if (s.at? j).any isIdentStart then span s j (fun _ c => isIdentChar c) else (i, "")

/-- A character or string literal whose quote is at `quote`. It ends at the end of the line at the latest. -/
private def quoted (s : Source) (start quote : Nat) (pre : String) : Token := Id.run do
  let mark := s.chars[quote]!
  let mut text := pre.push mark
  let mut stop := quote + 1
  let mut j := s.next quote
  let mut closed := false
  while j < s.chars.size && !closed do
    let c := s.chars[j]!
    if c == '\n' then break
    text := text.push c
    stop := j + 1
    j := s.next j
    if c == mark then closed := true
    else if c == '\\' && j < s.chars.size && s.chars[j]! != '\n' then
      text := text.push s.chars[j]!
      stop := j + 1
      j := s.next j
  if closed then
    let (last, more) := suffix s stop
    text := text ++ more
    stop := last
  return {kind := if mark == '"' then .string else .char, text, start, stop}

/-- A raw string literal whose quote is at `quote`. Line continuations are part of its text. -/
private def rawString (s : Source) (start quote : Nat) : Except Error Token := do
  let mut j := quote + 1
  while (s.at? j).any (fun c => !(c == '(' || c == ')' || c == '\\' || c == '"' || c.isWhitespace)) do j := j + 1
  unless s.at? j == some '(' do throw (s.error start "invalid delimiter of a raw string literal")
  if j - (quote + 1) > 16 then
    throw (s.error start "the delimiter of a raw string literal has more than 16 characters")
  let delimiter := s.chars.extract (quote + 1) j
  let first := j + 1
  let size := delimiter.size
  let mut k := first
  let mut found := false
  while k < s.chars.size && !found do
    if s.chars[k]! == ')' && s.at? (k + size + 1) == some '"' && s.chars.extract (k + 1) (k + 1 + size) == delimiter then
      found := true
    else k := k + 1
  unless found do throw (s.error start "unterminated raw string literal")
  let (stop, _) := suffix s (k + size + 2)
  return {kind := .rawString, text := s.slice start stop, start, stop, content := (first, k)}

private def rawPrefixes : List String := ["R", "u8R", "uR", "UR", "LR"]
private def literalPrefixes : List String := ["u8", "u", "U", "L"]

private def items (s : Source) : Except Error (Array Item) := do
  let mut out := #[]
  let mut fresh := true
  let mut directive : Option (Nat × Nat × Array Token) := none
  let mut i := s.unsplice 0
  while i < s.chars.size do
    let c := s.chars[i]!
    if c == '\n' then
      if let some (start, stop, tokens) := directive then
        out := out.push (.directive {name := (tokens[0]?.map (·.text)).getD "", tokens := tokens.extract 1 tokens.size, start, stop})
      directive := none
      fresh := true
      i := s.next i
      continue
    if c.isWhitespace || c == '\x0b' || c == '\x0c' then
      i := s.next i
      continue
    let following := s.at? (s.next i)
    if c == '/' && following == some '/' then
      while i < s.chars.size && s.chars[i]! != '\n' do i := s.next i
      continue
    if c == '/' && following == some '*' then
      let start := i
      i := s.next (s.next i)
      while i < s.chars.size && !(s.chars[i]! == '*' && s.at? (s.next i) == some '/') do i := s.next i
      if i ≥ s.chars.size then throw (s.error start "unterminated comment")
      i := s.next (s.next i)
      continue
    let headerName := directive.any fun (_, _, tokens) =>
      tokens.size == 1 && ["include", "include_next", "import"].contains tokens[0]!.text
    let token ← if headerName && c == '<' then
        let (stop, text) := span s i (fun last c => last != '>' && c != '\n')
        pure {kind := .headerName, text, start := i, stop : Token}
      else if isIdentStart c then
        let (stop, text) := span s i (fun _ c => isIdentChar c)
        let quote := s.unsplice stop
        if s.at? quote == some '"' && rawPrefixes.contains text then rawString s i quote
        else if (s.at? quote).any (fun c => c == '"' || c == '\'') && literalPrefixes.contains text then
          pure (quoted s i quote text)
        else pure {kind := .identifier, text, start := i, stop}
      else if c.isDigit || (c == '.' && following.any Char.isDigit) then pure (number s i)
      else if c == '"' || c == '\'' then pure (quoted s i i "")
      else pure (punctuator s i)
    if let some (start, _, tokens) := directive then directive := some (start, token.stop, tokens.push token)
    else if fresh && token.text == "#" && token.kind == .punctuator then
      directive := some (token.start, token.stop, #[])
    else out := out.push (.token token)
    fresh := false
    i := s.unsplice token.stop
  if let some (start, stop, tokens) := directive then
    out := out.push (.directive {name := (tokens[0]?.map (·.text)).getD "", tokens := tokens.extract 1 tokens.size, start, stop})
  return out

private def opensGroup (name : String) : Bool := ["if", "ifdef", "ifndef"].contains name
private def continuesGroup (name : String) : Bool := ["elif", "elifdef", "elifndef", "else"].contains name

/-- The macro that `d` requires to be undefined. -/
private def guardMacro (d : Directive) : Option String :=
  match d.name, (d.tokens.map (·.text)).toList with
  | "ifndef", [name] => some name
  | "if", ["!", "defined", name] | "if", ["!", "defined", "(", name, ")"] => some name
  | _, _ => none

private def readRegions (s : Source) (all : Array Item) : Except Error (Array Region) := do
  let mut stack : Array (Array Directive) := #[]
  let mut regions : Array Region := #[]
  for item in all do
    let .directive d := item | continue
    if opensGroup d.name then stack := stack.push #[d]
    else if continuesGroup d.name then
      let some top := stack.back? | throw (s.error d.start s!"#{d.name} without #if")
      stack := stack.pop.push (top.push d)
    else if d.name == "endif" then
      let some top := stack.back? | throw (s.error d.start "#endif without #if")
      stack := stack.pop
      regions := regions.push {start := top[0]!.start, stop := d.stop, branches := top}
  if let some top := stack.back? then throw (s.error top[0]!.start s!"unterminated #{top[0]!.name}")
  let guard : Option Nat := do
    let .directive opening ← all[0]? | none
    let .directive define ← all[1]? | none
    let .directive last ← all.back? | none
    let name ← guardMacro opening
    guard (define.name == "define" && (define.tokens[0]?.map (·.text)) == some name)
    let region ← regions.find? (·.start == opening.start)
    guard (region.branches.size == 1 && region.stop == last.stop)
    return opening.start
  let marked := regions.map fun r => {r with guard := guard == some r.start}
  return marked.qsort fun a b => a.start < b.start

private inductive Scope where
  | namespace (index : Nat)
  | linkage
  | other
  deriving Inhabited

private structure Walk where
  scopes : Array Scope := #[]
  parens : Nat := 0
  initializer : Bool := false
  /-- The first token of the declaration. -/
  first : Nat := 0
  deriving Inhabited

private def skipAttributes (tokens : Array Token) (i : Nat) : Nat := Id.run do
  let mut j := i
  while (tokens[j]?.map (·.text)) == some "[" && (tokens[j + 1]?.map (·.text)) == some "[" do
    let mut depth := 0
    while j < tokens.size do
      if tokens[j]!.text == "[" then depth := depth + 1
      if tokens[j]!.text == "]" then depth := depth - 1
      j := j + 1
      if depth == 0 then break
  return j

/-- The names of a namespace definition whose keyword is at `i` with their offsets, and the index of its `{`. -/
private def namespaceHeader (tokens : Array Token) (i : Nat) : Option (Array (Component × Nat) × Nat) := do
  let text := fun j => (tokens[j]?.map (·.text)).getD ""
  let inline := i > 0 && text (i - 1) == "inline"
  let mut j := skipAttributes tokens (i + 1)
  if text j == "{" then return (#[({name := "", inline}, tokens[j]!.start)], j)
  let mut names := #[]
  let mut nested := inline
  for _ in [0:tokens.size] do
    if text j == "inline" then
      nested := true
      j := j + 1
    let name ← tokens[j]?
    guard (name.kind == .identifier)
    names := names.push ({name := name.text, inline := nested}, name.start)
    nested := false
    j := skipAttributes tokens (j + 1)
    if text j != "::" then break
    j := j + 1
  guard (text j == "{")
  return (names, j)

private def readScopes (s : Source) (all : Array Item) : Array Namespace × Array Declared := Id.run do
  let tokens := all.filterMap fun | .token t => some t | _ => none
  let text := fun j => (tokens[j]?.map (·.text)).getD ""
  let mut namespaces : Array Namespace := #[]
  let mut declared := #[]
  let mut state : Walk := {}
  -- The state before each open conditional group, and the state after its first branch.
  let mut groups : Array (Walk × Option Walk) := #[]
  let mut opening : Std.HashMap Nat (Array (Component × Nat) × Nat) := {}
  let mut i := 0
  for item in all do
    match item with
    | .directive d =>
      if opensGroup d.name then groups := groups.push (state, none)
      else if continuesGroup d.name then
        if let some (before, after) := groups.back? then
          groups := groups.pop.push (before, after <|> some state)
          state := before
      else if d.name == "endif" then
        if let some (_, after) := groups.back? then
          groups := groups.pop
          state := after.getD state
    | .token t =>
      let atNamespace := state.scopes.all fun | .other => false | _ => true
      if t.kind == .punctuator then
        match t.text with
        | "{" =>
          if let some (names, start) := opening[i]? then
            let outer := (state.scopes.filterMap fun | .namespace k => some k | _ => none).back?
            let path := ((outer.map (namespaces[·]!.path)).getD #[]) ++ names.map (·.1)
            state := {state with scopes := state.scopes.push (.namespace namespaces.size)}
            namespaces := namespaces.push {path, start, names := names.map (·.2), bodyStart := t.stop, bodyStop := s.chars.size}
          else
            let linkage := atNamespace && text (i - 2) == "extern" && (tokens[i - 1]?.any (·.kind == .string))
            state := {state with scopes := state.scopes.push (if linkage then .linkage else .other)}
          if state.scopes.all fun | .other => false | _ => true then
            state := {state with initializer := false, first := i + 1}
        | "}" =>
          if let some (.namespace k) := state.scopes.back? then
            namespaces := namespaces.modify k fun n => {n with bodyStop := t.start}
          state := {state with scopes := state.scopes.pop}
          if state.scopes.all fun | .other => false | _ => true then
            state := {state with initializer := false, first := i + 1}
        | "(" => state := {state with parens := state.parens + 1}
        | ")" => state := {state with parens := state.parens - 1}
        | "=" => if atNamespace && state.parens == 0 then state := {state with initializer := true}
        | ";" => if atNamespace then state := {state with initializer := false, first := i + 1, parens := 0}
        | _ => pure ()
      else if t.kind == .identifier then
        if t.text == "namespace" && atNamespace && text (i - 1) != "using" then
          if let some (names, brace) := namespaceHeader tokens i then opening := opening.insert brace (names, t.start)
        else if atNamespace && state.parens == 0 && !state.initializer && text (i + 1) == "(" then
          let mut first := i
          let mut name := #[t.text]
          while first ≥ state.first + 2 && text (first - 1) == "::" && tokens[first - 2]!.kind == .identifier do
            first := first - 2
            name := #[tokens[first]!.text] ++ name
          if first > state.first then
            let outer := (state.scopes.filterMap fun | .namespace k => some k | _ => none).back?
            let scope := (outer.map (namespaces[·]!.path)).getD #[]
            declared := declared.push {scope, name, start := t.start}
      i := i + 1
  return (namespaces, declared)

private def readCalls (tokens : Array Token) (macros : Array String) : Array Call := Id.run do
  let mut calls := #[]
  for (t, i) in tokens.zipIdx do
    unless t.kind == .identifier && macros.contains t.text do continue
    unless (tokens[i + 1]?.map (·.text)) == some "(" do
      calls := calls.push {name := t.text, arguments? := none, start := t.start, stop := t.stop}
      continue
    let mut depth := 0
    let mut arguments := #[]
    let mut current : Array Token := #[]
    let mut stop := t.stop
    let mut from' := tokens[i + 1]!.stop
    for j in [i + 1:tokens.size] do
      let token := tokens[j]!
      let mark := if token.kind == .punctuator then token.text else ""
      stop := token.stop
      if mark == "(" then
        depth := depth + 1
        if depth == 1 then continue
      if mark == ")" then
        depth := depth - 1
        if depth == 0 then
          unless arguments.isEmpty && current.isEmpty do
            arguments := arguments.push {tokens := current, start := from', stop := token.start}
          break
      if mark == "," && depth == 1 then
        arguments := arguments.push {tokens := current, start := from', stop := token.start}
        current := #[]
        from' := token.stop
      else current := current.push token
    calls := calls.push {name := t.text, arguments? := some arguments, start := t.start, stop}
  return calls

def scan (text : String) (macros : Array String := #[blockMacro, modelMacro]) : Except Error File := do
  let source := Source.ofString text
  let all ← items source
  let tokens := all.filterMap fun | .token t => some t | _ => none
  let directives := all.filterMap fun | .directive d => some d | _ => none
  let regions ← readRegions source all
  let (namespaces, declared) := readScopes source all
  return {source, tokens, directives, regions, namespaces, declared, calls := readCalls tokens macros}

/-- The names of the namespaces around `offset`, from the outermost. -/
def File.namespaceAt (file : File) (offset : Nat) : Array Component :=
  (file.namespaces.foldl (init := (#[], 0)) fun (path, start) n =>
    if n.bodyStart ≤ offset && offset < n.bodyStop && n.bodyStart ≥ start then (n.path, n.bodyStart) else (path, start)).1

/-- The names of the namespaces in which a declaration with its name at `offset` is a member. The names before the last
    one of `namespace a::b` declare members too. -/
def File.scopeAt (file : File) (offset : Nat) : Array Component :=
  match file.namespaces.find? fun n => n.start ≤ offset && offset < n.bodyStart with
  | some n =>
    let before := (n.names.filter (· < offset)).size
    n.path.extract 0 (n.path.size - n.names.size + before)
  | none => file.namespaceAt offset

/-- The innermost conditional group around `offset`, without the include guard. -/
def File.regionAt (file : File) (offset : Nat) : Option Region :=
  (file.regions.filter fun r => !r.guard && r.start ≤ offset && offset < r.stop).back?

/-- The first token that starts at `offset` or after it. -/
def File.tokenIndex (file : File) (offset : Nat) : Nat := Id.run do
  let mut low := 0
  let mut high := file.tokens.size
  while low < high do
    let middle := (low + high) / 2
    if file.tokens[middle]!.start < offset then low := middle + 1 else high := middle
  return low

/-- The tokens from `start` to `stop`. -/
def File.tokensIn (file : File) (start stop : Nat) : Array Token := Id.run do
  let mut found := #[]
  let mut i := file.tokenIndex start
  while i < file.tokens.size && file.tokens[i]!.stop ≤ stop do
    found := found.push file.tokens[i]!
    i := i + 1
  return found

/-- The macros that the file defines, in any conditional group. -/
def File.defines (file : File) : Array String :=
  file.directives.filterMap fun d => if d.name == "define" then d.tokens[0]?.map (·.text) else none

/-- The text of a raw string literal and the position in the file of the start of each of its lines. -/
def File.rawText (file : File) (token : Token) : Option (String × Array MapEntry) := do
  guard (token.kind == .rawString)
  let (start, stop) := token.content
  let mut entries := #[]
  let mut text := ""
  let mut bytes := 0
  let mut newLine := true
  for i in [start:stop] do
    if newLine then
      let {line, column} := file.source.position i
      entries := entries.push {offset := bytes, line, column}
    let c := file.source.chars[i]!
    text := text.push c
    bytes := bytes + c.utf8Size
    newLine := c == '\n'
  if entries.isEmpty then
    let {line, column} := file.source.position start
    entries := #[{offset := 0, line, column}]
  return (text, entries)

end LeanCpp.Lex
