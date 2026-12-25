#!/usr/bin/env bash
set -euo pipefail

usage='usage: maint/test-property-parity.sh <path to leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>'
leanfran=$(realpath "${1:?$usage}")
lang=${2:?$usage}
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
cd "$work"
run=()
export LEANFRAN_CLI=$leanfran LEANFRAN_SEED=1 LEANFRAN_RUNS=200
unset LEANFRAN_AUTO_SYNC
. "$root/maint/block-project.sh"

case $lang in
    rust) type=UInt32 ;;
    go|dart|zig) type=Int64 ;;
    c|cpp|java|csharp|kotlin) type=Int32 ;;
    *) type=Int ;;
esac
specs="def next (x : $type) : $type := if x > 100 then 103 else x + 1
def even (x : $type) : Bool := x % 2 == 0
def fails (x : $type) : $type := if x > 100 then panic! \"bad specification\" else x + 1
def zLast (_x _r : $type) : Bool := false
def aFirst (_x _r : $type) : Bool := false
def sameBool (x : Bool) : Bool := x"
if [[ $lang == clojure ]]; then specs=${specs//\"/\\\"}; fi
if [[ $lang == swift ]]; then after=$'\n"""#)'; fi
if [[ $lang == csharp ]]; then after=$'\n""");\nreturn LeanfranModelTests.Run() ? 0 : 1;'; fi
if [[ $lang == zig ]]; then after=');'; fi
if [[ $lang == elixir ]]; then after=$'\n"""\nend'; fi
write "$specs"

case $lang in
    rust)
        "$leanfran" --lang rust sync
        sed -i.bak 's/default-features = false/default-features = false, features = ["check"]/' Cargo.toml
        rm Cargo.toml.bak
        cat >>"$file" <<'RUST'

#[leanfran::model(refines = facts::next, requires = facts::even)]
pub fn wrong(x: u32) -> u32 {
    if x > 100 { 102 } else { x + 1 }
}

#[leanfran::model(refines = facts::next, requires = facts::even)]
pub fn host_panic(x: u32) -> u32 {
    if x > 100 { panic!("bad function") } else { x + 1 }
}

#[leanfran::model(refines = facts::fails, requires = facts::even)]
pub fn spec_panic(x: u32) -> u32 {
    if x > 100 { 103 } else { x + 1 }
}

#[leanfran::model(ensures(z_last = facts::z_last, a_first = facts::a_first))]
pub fn ordered(x: u32) -> u32 { x }

#[leanfran::model(refines = facts::same_bool)]
pub fn counted(x: bool) -> bool {
    use std::io::Write;
    let mut log = std::fs::OpenOptions::new().append(true).create(true).open("calls").unwrap();
    writeln!(log, "{x}").unwrap();
    x
}
RUST
        sed -i.bak '/^fn main()/,$d' src/main.rs
        rm src/main.rs.bak
        mv src/main.rs src/lib.rs
        test_models() { CARGO_TARGET_DIR="$root/langs/Rust/test-out/fixtures/test-property-parity" cargo test -q -- --test-threads=1; }
        ;;
    python)
        cat >>"$file" <<'PYTHON'

from leanfran.verify import model

@model(refines=facts.next, requires=facts.even)
def wrong(x: int) -> int:
    return 102 if x > 100 else x + 1

@model(refines=facts.next, requires=facts.even)
def host_panic(x: int) -> int:
    if x > 100:
        raise ValueError("bad function")
    return x + 1

@model(refines=facts.fails, requires=facts.even)
def spec_panic(x: int) -> int:
    return 103 if x > 100 else x + 1

@model(ensures={"z_last": facts.zLast, "a_first": facts.aFirst})
def ordered(x: int) -> int:
    return x

@model(refines=facts.sameBool)
def counted(x: bool) -> bool:
    with open("calls", "a") as log:
        print(x, file=log)
    return x
PYTHON
        test_models() {
            "${run[@]}" python - <<'PYTHON'
from app import facts
from leanfran.verify import PropertyFailure, check_module
try:
    check_module(facts)
except PropertyFailure as error:
    print(error)
    raise SystemExit(1)
PYTHON
        }
        ;;
    typescript)
        cat >>"$file" <<'TS'

import { model } from "leanfran/verify"
import * as facts from "./_lean/facts.ts"
import { appendFileSync } from "node:fs"

export function wrong(x: bigint): bigint { return x > 100n ? 102n : x + 1n }
model(wrong, { refines: facts.next, requires: facts.even })

export function hostPanic(x: bigint): bigint {
  if (x > 100n) throw new Error("bad function")
  return x + 1n
}
model(hostPanic, { refines: facts.next, requires: facts.even })

export function specPanic(x: bigint): bigint { return x > 100n ? 103n : x + 1n }
model(specPanic, { refines: facts.fails, requires: facts.even })

export function ordered(x: bigint): bigint { return x }
model(ordered, { ensures: { z_last: facts.zLast, a_first: facts.aFirst } })

export function counted(x: boolean): boolean {
  appendFileSync("calls", String(x) + "\n")
  return x
}
model(counted, { refines: facts.sameBool })
TS
        test_models() {
            node --input-type=module - <<'TS'
import * as functions from "./src/facts.ts"
import { checkModule } from "leanfran/verify"
try { await checkModule(functions) }
catch (error) { console.error(error.message); process.exitCode = 1 }
TS
        }
        ;;
    clojure)
        cat >>"$file" <<'CLJ'

(require '[leanfran.typed :as lt])
(lt/defn wrong {:refines next :requires even} [x Int] Int
  (if (> x 100) 102 (inc x)))
(lt/defn host-panic {:refines next :requires even} [x Int] Int
  (if (> x 100) (throw (ex-info "bad function" {})) (inc x)))
(lt/defn spec-panic {:refines fails :requires even} [x Int] Int
  (if (> x 100) 103 (inc x)))
(lt/defn ordered {:ensures {z_last z-last a_first a-first}} [x Int] Int x)
(lt/defn counted {:refines same-bool} [x Bool] Bool
  (do (spit "calls" (str x "\n") :append true) x))
CLJ
        test_models() {
            clojure -M -e "(require '[app.facts :as f] '[leanfran.typed :as lt])
              (let [results (mapv lt/check [#'f/wrong #'f/host-panic #'f/spec-panic #'f/ordered #'f/counted])]
                (doseq [result results :when (not (:pass? result))] (println (:message result)))
                (when-not (every? :pass? results) (System/exit 1)))"
        }
        ;;
    php)
        sed '$d' "$file" >body
        cat >>body <<'PHP'

    #[\Conao3\Leanfran\Model(refines: 'next', requires: 'even')]
    public static function wrong(int $x): int { return $x > 100 ? 102 : $x + 1; }

    #[\Conao3\Leanfran\Model(refines: 'next', requires: 'even')]
    public static function hostPanic(int $x): int {
        return $x > 100 ? throw new \RuntimeException('bad function') : $x + 1;
    }

    #[\Conao3\Leanfran\Model(refines: 'fails', requires: 'even')]
    public static function specPanic(int $x): int { return $x > 100 ? 103 : $x + 1; }

    #[\Conao3\Leanfran\Model(ensures: ['z_last' => 'zLast', 'a_first' => 'aFirst'])]
    public static function ordered(int $x): int { return $x; }

    #[\Conao3\Leanfran\Model(refines: 'sameBool')]
    public static function counted(bool $x): bool {
        file_put_contents('calls', ($x ? 'true' : 'false') . PHP_EOL, FILE_APPEND);
        return $x;
    }
}
PHP
        mv body "$file"
        rm vendor/autoload.php vendor/conao3/leanfran
        printf '{"name":"app/app","require":{"conao3/leanfran":"1.0.0"},"require-dev":{"nikic/php-parser":"^5.9"},"autoload":{"psr-4":{"App\\\\":"src/"}},"repositories":[{"type":"path","url":"%s/langs/PHP","options":{"versions":{"conao3/leanfran":"1.0.0"}}}]}\n' "$root" >composer.json
        composer install --no-interaction --no-progress --quiet
        test_models() {
            php <<'PHP'
<?php
require 'vendor/autoload.php';
try { \Conao3\Leanfran\Verify::checkClass(\App\Facts::class); }
catch (\RuntimeException $error) { fwrite(STDERR, $error->getMessage() . PHP_EOL); exit(1); }
PHP
        }
        ;;
    go)
        sed -i.bak '/^package /a\
import "os"
' "$file"
        rm "$file.bak"
        cat >>"$file" <<'GO'

//leanfran:model refines=next requires=even
func wrong(x int64) int64 {
    if x > 100 { return 102 }; return x + 1
}

//leanfran:model refines=next requires=even
func hostPanic(x int64) int64 {
    if x > 100 { panic("bad function") }; return x + 1
}

//leanfran:model refines=fails requires=even
func specPanic(x int64) int64 {
    if x > 100 { return 103 }; return x + 1
}

//leanfran:model ensures=z_last:zLast,a_first:aFirst
func ordered(x int64) int64 { return x }

//leanfran:model refines=sameBool
func counted(x bool) bool {
    log, err := os.OpenFile("calls", os.O_CREATE | os.O_WRONLY | os.O_APPEND, 0600)
    if err != nil { panic(err) }
    if x { log.WriteString("true\n") } else { log.WriteString("false\n") }
    log.Close()
    return x
}
GO
        test_models() { go test -count=1 ./...; }
        ;;
    swift)
        cat >>"$file" <<'SWIFT'
// leanfran:model refines=facts.next requires=facts.even
public func wrong(_ x: Int) -> Int { x > 100 ? 102 : x + 1 }
// leanfran:model refines=facts.next requires=facts.even
public func hostPanic(_ x: Int) -> Int {
  if x > 100 { fatalError("bad function") }
  return x + 1
}
// leanfran:model refines=facts.fails requires=facts.even
public func specPanic(_ x: Int) -> Int { x > 100 ? 103 : x + 1 }
// leanfran:model ensures=z_last:facts.zLast ensures=a_first:facts.aFirst
public func ordered(_ x: Int) -> Int { x }
// leanfran:model refines=facts.sameBool
public func counted(_ x: Bool) -> Bool {
  let log = FileHandle(forWritingAtPath: "calls")!
  log.seekToEndOfFile()
  log.write(Data("\(x)\n".utf8))
  return x
}
exit(LeanfranModelTests.run() ? 0 : 1)
SWIFT
        test_models() {
            if [[ ! -x app ]]; then
                swiftc -swift-version 6 -I "$swift_lib" -emit-library -static -emit-module -module-name LeanfranTesting \
                    -emit-module-path "$swift_lib/LeanfranTesting.swiftmodule" "$root"/langs/Swift/Sources/LeanfranTesting/*.swift \
                    -o "$swift_lib/libLeanfranTesting.a" || return
                swiftc -swift-version 6 -I "$swift_lib" -L "$swift_lib" -lLeanfranTesting -lLeanfran \
                    "$PWD/main.swift" "$PWD"/_Lean/*.swift -o app || return
            fi
            SWIFT_BACKTRACE=disable ./app
        }
        ;;
    csharp)
        cat >Calc.cs <<'CS'
using System;
using System.IO;
using Leanfran;

public static class Calc
{
    [LeanModel(Refines = "facts.next", Requires = "facts.even")]
    public static int wrong(int x) => x > 100 ? 102 : x + 1;

    [LeanModel(Refines = "facts.next", Requires = "facts.even")]
    public static int hostPanic(int x) => x > 100 ? throw new InvalidOperationException("bad function") : x + 1;

    [LeanModel(Refines = "facts.fails", Requires = "facts.even")]
    public static int specPanic(int x) => x > 100 ? 103 : x + 1;

    [LeanModel]
    [LeanEnsure("z_last", "facts.zLast")]
    [LeanEnsure("a_first", "facts.aFirst")]
    public static int ordered(int x) => x;

    // The translation rejects this function, and the tests still run it.
    [LeanModel(Refines = "facts.sameBool")]
    public static bool counted(bool x)
    {
        File.AppendAllText("calls", $"{x}\n");
        return x;
    }
}
CS
        test_models() {
            if [[ ! -d .artifacts ]]; then
                dotnet build app.csproj -c Release --artifacts-path "$PWD/.artifacts" --disable-build-servers -v quiet || return
            fi
            dotnet .artifacts/bin/app/release/app.dll
        }
        ;;
    elixir)
        cat >lib/calc.ex <<'EX'
defmodule App.Calc do
  use Leanfran.Verify

  model :wrong, params: [x: :int], returns: :int, refines: "next", requires: "even"
  def wrong(x), do: if(x > 100, do: 102, else: x + 1)

  model :host_panic, params: [x: :int], returns: :int, refines: "next", requires: "even"
  def host_panic(x), do: if(x > 100, do: raise("bad function"), else: x + 1)

  model :spec_panic, params: [x: :int], returns: :int, refines: "fails", requires: "even"
  def spec_panic(x), do: if(x > 100, do: 103, else: x + 1)

  model :ordered, params: [x: :int], returns: :int, ensures: [z_last: "zLast", a_first: "aFirst"]
  def ordered(x), do: x

  # The translation rejects this function, and the tests still run it.
  model :counted, params: [x: :bool], returns: :bool, refines: "sameBool"

  def counted(x) do
    File.write!("calls", "#{x}\n", [:append])
    x
  end
end
EX
        test_models() {
            mix compile --warnings-as-errors || return
            mix run --no-compile -e 'unless Leanfran.Testing.check_all(:app), do: System.halt(1)'
        }
        ;;
    kotlin)
        cat >src/main/kotlin/app/Calc.kt <<'KT'
package app

import io.github.conao3.leanfran.kotlin.Ensure
import io.github.conao3.leanfran.kotlin.Model
import java.io.File

@Model(refines = "next", requires = "even") fun wrong(x: Int): Int = if (x > 100) 102 else x + 1

@Model(refines = "next", requires = "even")
fun hostPanic(x: Int): Int = if (x > 100) throw IllegalStateException("bad function") else x + 1

object Calc {
    @Model(refines = "fails", requires = "even") fun specPanic(x: Int) = if (x > 100) 103 else x + 1

    @Ensure("z_last", "zLast") @Ensure("a_first", "aFirst") fun ordered(x: Int): Int = x
}

// The translation rejects this function, and the tests still run it.
@Model(refines = "sameBool")
fun counted(x: Boolean): Boolean {
    File("calls").appendText("$x\n")
    return x
}

fun main() {
    if (!LeanfranModelTests.run()) kotlin.system.exitProcess(1)
}
KT
        test_models() {
            if [[ ! -d build ]]; then
                kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -Werror -Wextra \
                    -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d build src/main/kotlin || return
            fi
            java -XX:-UsePerfData -cp "build:$LEANFRAN_KOTLIN_CLASSPATH:$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar" app.CalcKt
        }
        ;;
    dart)
        cat >lib/calc.dart <<'DART'
import 'dart:io';

import 'package:leanfran/leanfran.dart';

@LeanModel(refines: 'facts.next', requires: 'facts.even')
int wrong(int x) => x > 100 ? 102 : x + 1;

@LeanModel(refines: 'facts.next', requires: 'facts.even')
int hostPanic(int x) => x > 100 ? throw StateError('bad function') : x + 1;

@LeanModel(refines: 'facts.fails', requires: 'facts.even')
int specPanic(int x) => x > 100 ? 103 : x + 1;

@LeanEnsure('z_last', 'facts.zLast')
@LeanEnsure('a_first', 'facts.aFirst')
int ordered(int x) => x;

// The translation rejects this function, and the tests still run it.
@LeanModel(refines: 'facts.sameBool')
bool counted(bool x) {
  File('calls').writeAsStringSync('$x\n', mode: FileMode.append);
  return x;
}
DART
        cat >bin/models.dart <<'DART'
import 'dart:io';

import 'package:app/_lean/leanfran_model_tests.dart';

void main() {
  if (!LeanfranModelTests.run()) exitCode = 1;
}
DART
        test_models() { dart bin/models.dart; }
        ;;
    ruby)
        cat >calc.rb <<'RUBY'
require_relative 'facts'
module Calc
  extend ::Leanfran::Verify
  def self.wrong(x) = x > 100 ? 102 : x + 1
  def self.host_panic(x) = x > 100 ? raise("bad function") : x + 1
  def self.spec_panic(x) = x > 100 ? 103 : x + 1
  def self.ordered(x) = x
  def self.counted(x)
    File.open('calls', 'a') { |file| file.puts(x) }
    x
  end
  model :wrong, refines: "next", requires: "even", params: { x: :int }, returns: :int
  model :host_panic, refines: "next", requires: "even", params: { x: :int }, returns: :int
  model :spec_panic, refines: "fails", requires: "even", params: { x: :int }, returns: :int
  model :ordered, ensures: { z_last: "zLast", a_first: "aFirst" }, params: { x: :int }, returns: :int
  model :counted, refines: "sameBool", params: { x: :bool }, returns: :bool
end
exit Calc.check_model
RUBY
        test_models() { ruby -I "$LEANFRAN_RUBY_LIB" calc.rb; }
        ;;
    zig)
        cat >>"$file" <<'ZIG'

// leanfran:model refines=facts.next requires=facts.even
pub fn wrong(x: i64) i64 {
    return if (x > 100) 102 else x + 1;
}

// leanfran:model refines=facts.next requires=facts.even
pub fn host_panic(x: i64) i64 {
    if (x > 100) @panic("bad function");
    return x + 1;
}

// leanfran:model refines=facts.fails requires=facts.even
pub fn spec_panic(x: i64) i64 {
    return if (x > 100) 103 else x + 1;
}

// leanfran:model ensures=z_last:facts.zLast ensures=a_first:facts.aFirst
pub fn ordered(x: i64) i64 {
    return x;
}

// The translation rejects this function, and the tests still run it.
// leanfran:model refines=facts.sameBool
pub fn counted(x: bool) bool {
    var threaded: std.Io.Threaded = .init_single_threaded;
    const io = threaded.io();
    const log = std.Io.Dir.cwd().createFile(io, "calls", .{ .truncate = false }) catch @panic("calls");
    defer log.close(io);
    const line = if (x) "true\n" else "false\n";
    const size = (log.stat(io) catch @panic("calls")).size;
    log.writePositionalAll(io, line, size) catch @panic("calls");
    return x;
}

pub fn main(init: std.process.Init) !void {
    if (!@import("_lean/leanfran_model_tests.zig").run(init.io, init.gpa)) std.process.exit(1);
}
ZIG
        test_models() { zig build && ./zig-out/bin/app; }
        ;;
    java)
        cat >src/app/Calc.java <<'JAVA'
package app;
import io.github.conao3.leanfran.*;
import java.nio.file.*;

public final class Calc {
    @Model(refines = "next", requires = "even")
    public static int wrong(int x) { return x > 100 ? 102 : x + 1; }

    @Model(refines = "next", requires = "even")
    public static int hostPanic(int x) {
        if (x > 100) throw new IllegalStateException("bad function");
        return x + 1;
    }

    @Model(refines = "fails", requires = "even")
    public static int specPanic(int x) { return x > 100 ? 103 : x + 1; }

    @Model(ensures = {@Ensure(name = "z_last", value = "zLast"), @Ensure(name = "a_first", value = "aFirst")})
    public static int ordered(int x) { return x; }

    @Model(refines = "sameBool")
    public static boolean counted(boolean x) throws java.io.IOException {
        Files.writeString(Path.of("calls"), x + "\n", StandardOpenOption.APPEND);
        return x;
    }
}
JAVA
        test_models() { java -XX:-UsePerfData -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester; }
        ;;
    c)
        cat >>"$file" <<'C'

#include "leanfran.h"
#include <stdio.h>
#include <stdlib.h>

LF_MODEL("refines=next", "requires=even")
int32_t wrong(int32_t x) { return x > 100 ? 102 : x + 1; }

LF_MODEL("refines=next", "requires=even")
int32_t host_panic(int32_t x) {
    if (x > 100) abort();
    return x + 1;
}

LF_MODEL("refines=fails", "requires=even")
int32_t spec_panic(int32_t x) { return x > 100 ? 103 : x + 1; }

LF_MODEL("ensures=z_last:zLast", "ensures=a_first:aFirst")
int32_t ordered(int32_t x) { return x; }

LF_MODEL("refines=sameBool")
bool counted(bool x) {
    FILE *log = fopen("calls", "a");
    if (!log) abort();
    fputs(x ? "true\n" : "false\n", log);
    fclose(log);
    return x;
}
C
        test_models() { make -s -f leanfran/leanfran.mk leanfran-model-test; }
        ;;
    cpp)
        printf 'cxxflags = ["-I%s"]\n' "$root/langs/Cpp/include" >>leanfran.toml
        cat >>"$file" <<'CPP'

#include <cstdint>
#include <cstdio>
#include <stdexcept>

namespace calc {

LEANFRAN_MODEL("refines=next", "requires=even")
std::int32_t wrong(std::int32_t x) { return x > 100 ? 102 : x + 1; }

// The translation rejects this function and `counted`, and the tests still run them.
LEANFRAN_MODEL("refines=next", "requires=even")
std::int32_t host_panic(std::int32_t x) {
    if (x > 100) throw std::runtime_error("bad function");
    return x + 1;
}

LEANFRAN_MODEL("refines=fails", "requires=even")
std::int32_t spec_panic(std::int32_t x) { return x > 100 ? 103 : x + 1; }

LEANFRAN_MODEL("ensures=z_last:zLast", "ensures=a_first:aFirst")
std::int32_t ordered(std::int32_t x) { return x; }

LEANFRAN_MODEL("refines=sameBool")
bool counted(bool x) {
    std::FILE *log = std::fopen("calls", "a");
    if (log == nullptr) throw std::runtime_error("calls");
    std::fputs(x ? "true\n" : "false\n", log);
    std::fclose(log);
    return x;
}

} // namespace calc
CPP
        test_models() { make -s -f leanfran-cpp/leanfran.mk leanfran-model-test CXX="${CXX:-c++}" LDLIBS="$cpp_runtime"; }
        ;;
esac

if [[ $lang != rust ]]; then "${run[@]}" "$leanfran" --lang "$lang" sync; fi
for attempt in 1 2; do
    : >calls
    if test_models >output 2>&1; then
        cat output >&2
        printf '%s\n' 'test-property-parity.sh: expected counterexamples' >&2
        exit 1
    fi
    if [[ $(wc -l <calls) -ne 200 ]]; then
        cat output >&2
        printf 'test-property-parity.sh: expected 200 boolean inputs, got %s\n' "$(wc -l <calls)" >&2
        exit 1
    fi
    sed -nE '/\(seed 1, run [0-9]+\)$/ {p; n; p; n; p;}' output | sed -E 's/^ +[^ ]+\.go:[0-9]+: //; s/^ +/  /' >"examples.$attempt"
done
diff -u examples.1 examples.2
cat examples.1
if [[ $(grep -cE 'input: x=102n?$' examples.1) != 3 ]] ||
    ! grep -Eq 'wrong \[refines\]: mismatch \(seed 1, run [0-9]+\)$' examples.1 ||
    ! grep -Eq '^  expected: 103n?, got: 102n?$' examples.1 ||
    ! grep -Eq 'host[-_]?([Pp])anic \[refines\]: mismatch \(seed 1, run [0-9]+\)$' examples.1 ||
    ! grep -Eq '^  expected: 103n?, got: failed: .+$' examples.1 ||
    ! grep -Eq 'spec[-_]?([Pp])anic \[refines\]: the spec failed \(seed 1, run [0-9]+\)$' examples.1 ||
    ! grep -Fxq '  error: panic: bad specification' examples.1 ||
    ! grep -Eq 'ordered \[z_last\]: zLast does not hold \(seed 1, run 0\)$' examples.1; then
    cat output >&2
    exit 1
fi
printf 'test-property-parity.sh: %s passed\n' "$lang"
