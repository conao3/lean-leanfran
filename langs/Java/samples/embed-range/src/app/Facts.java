package app;

import io.github.conao3.leanfran.LeanBlock;

@LeanBlock("""
    def inRange (n : UInt32) : Bool := 1 ≤ n && n ≤ 100
    theorem first : inRange 1 = true := by decide
    theorem last : inRange 100 = true := by decide
    theorem outside : inRange 101 = false := by decide
    """)
public final class Facts {}
