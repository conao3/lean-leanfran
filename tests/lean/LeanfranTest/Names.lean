import Leanfran.Names

open Lean Leanfran

#guard componentString `A.b == "b"
#guard componentString (.num `A 3) == "3"
#guard componentString .anonymous == ""

#guard stripName `A.B `A.B.c == `c
#guard stripName `A.B `A.B == `A.B
#guard stripName `A.B `A.Bc.d == `A.Bc.d
#guard stripName .anonymous `A.b == `A.b

#guard sanitize "is?" == "is_q"
#guard sanitize "set!" == "set_bang"
#guard sanitize "x'" == "x_prime"
#guard sanitize "a-b_c1" == "a_b_c1"
#guard sanitize "αβ" == "__"
#guard sanitize "" == ""
#guard (List.range 0x3000).all fun n =>
  let c := Char.ofNat n
  c.isAlphanum == (c.isAlphanum && c.toNat < 128)


#eval show CoreM Unit from do
  let env ← getEnv
  let targets := [(``List.map, ``List.mapTR), (``Nat.add, ``Nat.add)]
  for (name, target) in targets do
    unless csimpTarget env name == target do throwError "{name}: expected {target}, got {csimpTarget env name}"

#guard camelJoin "__HTTP_server__id" == "hTTPServerId"
#guard capitalizeIdent "set_value!" == "SetValueBang"
#guard snakeCase "HTTPServer2ID" == "http_server2_id"
#guard snakeCase "isReady?" == "is_ready?"
