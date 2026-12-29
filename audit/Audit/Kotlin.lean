import Leanassay
import LeanKotlinLib.Kotlin

open Plausible

local instance : Arbitrary Int32 where
  arbitrary := Int32.ofInt <$> Arbitrary.arbitrary

#assay Kotlin.I32.div Kotlin.I32.rem Kotlin.U32.div Kotlin.U32.rem
