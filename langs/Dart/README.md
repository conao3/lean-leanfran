# Dart

Compile a Lean block to a Dart library and call its functions. [leanfran](https://github.com/conao3/lean-leanfran) does the same for other languages. The generated code uses the `leanfran` package at runtime. Lean and Lake are build tools.

## Install

Use Dart 3.14.3 or later on a 64-bit Linux or macOS system, Lean 4.35.0 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Match the package version to `leanfran --version`.

```sh
dart pub add leanfran:0.29.0
```

To run from a source checkout, build the compiler in the checkout and use a path dependency on its directory `langs/Dart`.

```sh
lake build leanfran
export PATH="$PWD/.lake/build/bin:$PATH"
```

## First Lean block

In a Dart package with the name `my_app`, create the project file `leanfran.toml` beside `pubspec.yaml`.

```toml
[embed.dart]
```

Save this as `lib/src/facts.dart`.

```dart
import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
def inside (x lo hi : Int) : Bool := lo ≤ x && x ≤ hi

theorem lower (lo hi : Int) (h : lo ≤ hi) : inside lo lo hi = true := by
  simp [inside, h]
''');
```

Save this as `bin/main.dart`.

```dart
import 'package:my_app/src/_lean/facts.dart';

void main() {
  for (final x in [2, 6]) {
    print(Facts.inside(BigInt.from(x), BigInt.two, BigInt.from(5)));
  }
}
```

Generate the code, run the program and check the theorem.

```sh
leanfran --lang dart sync
dart run bin/main.dart
leanfran --lang dart check --require proved
```

The program prints `true` and `false`. The compiler builds a Lake workspace in `.leanfran/dart/workspace` and writes the generated code to `lib/src/_lean/facts.dart`. When the Lean block changes, a call throws `StaleBlockException` until `sync` runs again.

## Next steps

- Follow the [Dart guide](https://github.com/conao3/lean-leanfran/blob/master/docs/dart-guide.md) for the types, JSON, the settings of the project file and the [limits](https://github.com/conao3/lean-leanfran/blob/master/docs/dart-guide.md#limits).
- [Verify a Dart function](https://github.com/conao3/lean-leanfran/blob/master/docs/dart-guide.md#verifying-functions). The compiler translates it into a Lean model, and a proof of the refinement obligation lets the generated code call it.
- The [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Dart/samples) are complete projects.
- See [Dart development](https://github.com/conao3/lean-leanfran/blob/master/docs/dart-development.md) to test the backend.
