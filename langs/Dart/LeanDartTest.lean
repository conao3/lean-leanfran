import LeanDart
import LeanDartTest.Complexity
import LeanDartTest.Depth
import LeanDartTest.Externs
import LeanDartTest.Unsupported
import LeanDartTest.Vectors

namespace LeanDartTest

#guard ["a", "area", "same_2", "a_b_"].all LeanDart.validOutput
#guard ["", "Area", "_a", "2a", "a-b", "a/b", "é", "aé", "class", "null"].all (!LeanDart.validOutput ·)

#guard ["Area", "SameFn2"].all LeanDart.validFacade
#guard ["", "area", "_A", "A-B", "List", "LeanOk", "Function"].all (!LeanDart.validFacade ·)

#guard ["package:app/src/area.dart", "area.dart", "../gen/area.dart", "./my-gen/a.b.dart"].all LeanDart.validBinding
#guard ["", "area", ".dart", "a/.dart", "/area.dart", "a//b.dart", "//host/a.dart", "package:app", "package:a.dart",
  "package:/a.dart", "package:app/../a.dart", "dart:core", "dart:core.dart", "file:/a.dart", "file:a.dart",
  "http://h/a.dart", "https://h/a.dart", "a b.dart", "a'.dart", "a$b.dart", "é.dart", ".../a.dart", "package:app/.../a.dart", "a.dart?x", "a:b.dart"].all
  (!LeanDart.validBinding ·)

private def config := "/app/.dart_tool/package_config.json"

private def root (uri : String) : Option String :=
  let text := s!"\{\"configVersion\":2,\"packages\":[\{\"name\":\"other\",\"rootUri\":\"../\"},\{\"name\":\"leanfran\",\"rootUri\":\"{uri}\"}]}"
  ((LeanDart.Embed.packageRoot config text).toOption.bind id).map (·.toString)

#guard root "file:///cache/leanfran-0" == some "/cache/leanfran-0"
#guard root "file:///my%20cache/leanfran" == some "/my cache/leanfran"
#guard root "../../leanfran" == some "/app/.dart_tool/../../leanfran"
#guard (LeanDart.Embed.packageRoot config "{\"configVersion\":2,\"packages\":[]}").toOption == some none
#guard ["{}", "{\"configVersion\":2}", "{\"packages\":[]}", "{\"configVersion\":3,\"packages\":[]}",
  "{\"configVersion\":\"2\",\"packages\":[]}"].all fun text => (LeanDart.Embed.packageRoot config text).toOption.isNone

end LeanDartTest
