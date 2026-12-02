<?php

declare(strict_types=1);

namespace App;

use Conao3\Leanfran\Lean;

#[Lean(<<<'LEAN'
    inductive Shade where
      | red
      | Red
      | blue

    structure Words where
      this : Int
      this_ : Int

    structure Longer extends Words where
      more : Int

    structure Wide where
      n : Int
      size : Nat
      items : List Int
      maybe : Option Int
      real : Float
      part? : Option Int

    structure Limited where
      value : Int
      limit : value ≤ 100

    structure Literals where
      byte : UInt8
      wrapped : byte ≥ 300
      exact : Int
      top : exact ≤ 9007199254740993
      far : Int
      away : far ≤ 100000000000000000001
      real : Float
      rounded : real ≤ 9007199254740993

    def kinds (_ : Shade) (_ : Words) (_ : Longer) (_ : Wide) (_ : Limited) (_ : Literals) (_ : LeanPhpModels.App.Real) : Bool := true
    LEAN, models: [Real::class])]
final class Kinds
{
    use Kinds\Functions;
}
