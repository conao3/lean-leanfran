import 'dart:io';

import '../lib/src/block_hash.dart';
import '../lib/src/sha256.dart';
import '../lib/src/utf8.dart';

int _failures = 0;

void check(String name, Object? actual, Object? expected) {
  if ('$actual' == '$expected') return;
  _failures++;
  print('FAILED $name:\n  found    $actual\n  expected $expected');
}

String text(String s) => sha256Hex(encodeUtf8Strict(s));

void main() {
  // FIPS 180-4 and the NIST examples.
  check(
    'empty',
    text(''),
    'e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855',
  );
  check(
    'abc',
    text('abc'),
    'ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad',
  );
  check(
    '448 bits',
    text('abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq'),
    '248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1',
  );
  check(
    '896 bits',
    text(
      'abcdefghbcdefghicdefghijdefghijkefghijklfghijklmghijklmn'
      'hijklmnoijklmnopjklmnopqklmnopqrlmnopqrsmnopqrstnopqrstu',
    ),
    'cf5b16a778af8380036ce59e7b0492370b249b11e8f07a51afac45037afee9d1',
  );
  check(
    'a million characters',
    text('a' * 1000000),
    'cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0',
  );
  // The lengths around the padding, from sha256sum.
  const boundaries = {
    55: '9f4390f8d30c2dd92ec9f095b65e2b9ae9b0a925a5258e241c9f1e910f734318',
    56: 'b35439a4ac6f0948b6d6f9e3c6af0f5f590ce20f1bde7090ef7970686ec6738a',
    63: '7d3e74a05d7db15bce4ad9ec0658ea98e3f06eeecf16b4c6fff2da457ddc2f34',
    64: 'ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb',
    65: '635361c48bb9eab14198e76ea8ab7f1a41685d6ad62aa9146d301d4f17eb0ae0',
    119: '31eba51c313a5c08226adf18d4a359cfdfd8d2e816b13f4af952f7ea6584dcfb',
    120: '2f3d335432c70b580af0e8e1b3674a7c020d683aa5f73aaaedfdc55af904c21c',
    128: '6836cf13bac400e9105071cd6af47084dfacad4e5e302c94bfed24e013afb73e',
  };
  for (final MapEntry(key: length, value: digest) in boundaries.entries) {
    check('$length bytes', text('a' * length), digest);
  }
  check(
    'all bytes',
    sha256Hex([for (var i = 0; i < 256; i++) i]),
    '40aff2e9d2d8922e47afd4648e6967497158785fbd1da870e7110266bf944880',
  );

  // The lengths keep the ends of the parts unambiguous.
  check(
    'block',
    blockHash('a', ['b'], 'def x := 1\n'),
    'a76235c84eb07e80b3763f173e2d232cb6d92cc913ba143387b3fa6ca4b417a8',
  );
  check(
    'UTF-8 lengths',
    blockHash('a', [], 'é😀'),
    '61a8d07915d1e6f14c7e43ca43bf7679d1ea7c57456c4c5d12b7c07ecf682efa',
  );
  final ambiguous = {
    blockHash('ab', [], 'c'),
    blockHash('a', [], 'bc'),
    blockHash('a', ['b'], 'c'),
    blockHash('a', ['b', 'c'], ''),
    blockHash('a', ['bc'], ''),
    blockHash('a', [], '1:b1:c'),
    blockHash('a', [], ''),
    blockHash('a', [''], ''),
  };
  check('distinct blocks', ambiguous.length, 8);
  check(
    'line breaks',
    blockHash('a', [], 'x\r\ny\rz\n'),
    blockHash('a', [], 'x\ny\nz\n'),
  );
  check('normalizeLf', normalizeLf('\r\n\r\r\n\n').length, 4);

  if (_failures == 0) print('sha256_test.dart: passed');
  exitCode = _failures == 0 ? 0 : 1;
}
