import Leanassay
import LeanKotlinLib.Kotlin

local instance : Plausible.Arbitrary Int32 where
  arbitrary := Int32.ofInt <$> Plausible.Arbitrary.arbitrary

#assay Kotlin.I32.div Kotlin.I32.rem
