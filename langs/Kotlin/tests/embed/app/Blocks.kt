package app

import io.github.conao3.leanfran.kotlin.LeanBlock

@LeanBlock(
    "shapes",
    """
    inductive Color where
      | red
      | green

    structure Size where
      width : UInt32
      height : UInt32
      positive : 0 < width

    structure Marker where

    inductive Shape where
      | shapes
      | circle (radius : UInt32)
      | box (size : Size)

    def area : Shape → UInt32
      | .shapes => 0
      | .circle radius => 3 * radius * radius
      | .box size => size.width * size.height

    def mark (m : Marker) : Marker := m

    def paint (c : Color) : Color := match c with
      | .red => .green
      | .green => .red

    def log (n : UInt32) : IO UInt32 := pure (n + 1)
    """,
)
@LeanBlock(
    name = "areas",
    source =
        $$"""
        def total (a b : Shape) : UInt32 := area a + area b

        def grow (size : Size) : Size := { size with height := size.height * 2 }

        def twice (n : UInt32) : UInt32 := n + n
        """,
    uses = ["shapes"],
)
private class Blocks
