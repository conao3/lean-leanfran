import Leanfran.Embed.All
import Leanfran.Sha256

namespace LeanfranTest.Sha256

open Lean Leanfran

private def hexOf (text : String) : String := Sha256.hex text.toUTF8

#guard hexOf "" == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
#guard hexOf "abc" == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
#guard hexOf "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq" ==
  "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"
#guard hexOf ("".pushn 'a' 55) == "9f4390f8d30c2dd92ec9f095b65e2b9ae9b0a925a5258e241c9f1e910f734318"
#guard hexOf ("".pushn 'a' 56) == "b35439a4ac6f0948b6d6f9e3c6af0f5f590ce20f1bde7090ef7970686ec6738a"
#guard hexOf ("".pushn 'a' 64) == "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb"
#guard hexOf ("".pushn 'a' 1000) == "41edece42d63e8d9bf515a9ba6932e1c20cbc9f5a5d134645adb5db1b9737ea3"
#guard Embed.sha256 "λ" == "6bb5604cb68c1e249874295f9dad38394b818646a41a813af58598b72f0c221b"

#guard (Embed.All.row 0 "{\"blocks\":[]}" "").compress == "{\"blocks\":[]}"
#guard (Embed.All.row 255 "" "note\nleanfran: no host\n").compress == "{\"error\":{\"code\":255,\"message\":\"no host\"}}"
#guard (Embed.All.row 254 "" "").compress == "{\"error\":{\"code\":254,\"message\":\"the command printed no JSON\"}}"

end LeanfranTest.Sha256
