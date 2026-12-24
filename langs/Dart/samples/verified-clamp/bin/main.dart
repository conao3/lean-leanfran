import 'dart:io';

import 'package:verified_clamp/_lean/facts.dart';
import 'package:verified_clamp/_lean/leanfran_model_tests.dart';

void main() {
  print('percent: ${Facts.percent(250)} ${Facts.percent(-3)}');
  print('triangles: ${Facts.triangles(BigInt.from(4))}');
  if (!LeanfranModelTests.run()) {
    exitCode = 1;
    return;
  }
  print('verified clamp passed');
}
