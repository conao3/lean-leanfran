import 'package:embed_range/_lean/range.dart';
import 'package:leanfran/leanfran.dart';

void main() {
  final range = Interval(first: BigInt.two, last: BigInt.from(5));
  for (final x in [2, 5, 6]) {
    print('$x: ${Range.inside(range, BigInt.from(x))}');
  }
  try {
    range.copyWith(last: BigInt.one);
  } on ValidationException catch (e) {
    print('rejected ${e.path}');
  }
}
