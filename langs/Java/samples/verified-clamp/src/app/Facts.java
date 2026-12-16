package app;

import io.github.conao3.leanfran.LeanBlock;

@LeanBlock("""
    namespace facts

    @[noinline] def clamp (x : Int32) : Int32 :=
      if x < 0 then 0 else if x > 100 then 100 else x

    def twice (x : Int32) : Int32 := clamp x + clamp x

    end facts
    """)
public final class Facts {}
