from leanfran import lean

spec = lean(
    "spec",
    r"""
def joined (s t : String) : String := s ++ t

def length (s : String) : Int := s.length

def same (s t : String) : Bool := s == t

def differs (s t : String) : Bool := s != t

def before (s t : String) : Bool := decide (s < t)

def atMost (s t : String) : Bool := decide (s ≤ t)

def after (s t : String) : Bool := decide (s > t)

def atLeast (s t : String) : Bool := decide (s ≥ t)

def within (s t : String) : Bool := t.contains s

def outside (s t : String) : Bool := !t.contains s

def member (s : String) (xs : List String) : Bool := xs.contains s

def literal (s : String) : String := s ++ "\x00\x01\t\r\n\x1f\x7f\"\\{}é́ßİ｡😀"
""",
)
