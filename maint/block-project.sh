# A new project with one Lean block, in the current directory, for the test scripts that source this file with $root and
# $lang: `write <Lean>` writes the block $block into $file, and `call <n>` prints `twice 3` and runs `unwritten n`.

# depend <package>: the project uses a copy of the package langs/<language>.
depend() {
    case $lang in
        rust)
            printf '[package]\nname = "app"\nversion = "0.1.0"\nedition = "2021"\n\n[dependencies]\nleanfran = { path = "%s/crates/leanfran", default-features = false }\n\n[build-dependencies]\nleanfran-build = { path = "%s/crates/leanfran-build" }\n' \
                "$1" "$1" >Cargo.toml
            ;;
        swift)
            swift_lib="$1/test-out/block"
            mkdir -p "$swift_lib"
            if [[ ! -f $swift_lib/libLeanfran.a ]] || find "$1/Sources" -newer "$swift_lib/libLeanfran.a" -print -quit | grep -q .; then
                # Scripts that run at the same time replace the files as a whole, the archive last.
                swift_build=$(mktemp -d "$swift_lib/build.XXXXXX")
                swiftc -swift-version 6 -emit-library -static -emit-module -module-name Leanfran \
                    -emit-module-path "$swift_build/Leanfran.swiftmodule" "$1"/Sources/Leanfran/{,RT/}*.swift \
                    -o "$swift_build/libLeanfran.a"
                mv "$swift_build"/Leanfran.* "$swift_lib/"
                mv "$swift_build/libLeanfran.a" "$swift_lib/"
                rm -r "$swift_build"
            fi
            ;;
        csharp)
            csharp_package=$1
            cp "$root/langs/CSharp/NuGet.config" .
            printf '<Project Sdk="Microsoft.NET.Sdk">\n  <PropertyGroup>\n    <OutputType>Exe</OutputType>\n    <TargetFramework>net10.0</TargetFramework>\n  </PropertyGroup>\n  <ItemGroup>\n    <ProjectReference Include="%s/src/Leanfran/Leanfran.csproj" />\n  </ItemGroup>\n</Project>\n' \
                "$1" >app.csproj
            ;;
        ruby) export LEANFRAN_RUBY_LIB="$1/lib" ;;
        elixir)
            (cd "$1" && MIX_ENV=dev mix compile >&2)
            elixir_build=${MIX_BUILD_ROOT:-_build}
            [[ $elixir_build == /* ]] || elixir_build=$1/$elixir_build
            export LEANFRAN_ELIXIR_EBIN="$elixir_build/dev/lib/leanfran/ebin"
            cat >mix.exs <<EX
defmodule App.MixProject do
  use Mix.Project

  def project do
    [app: :app, version: "0.1.0", compilers: [:leanfran] ++ Mix.compilers(), deps: [{:leanfran, path: "$1"}]]
  end
end
EX
            ;;
        java) export LEANFRAN_JAVA_CLASSPATH="$1/test-out/leanfran-java.jar" ;;
        dart)
            # Without a run of pub, which needs a writable home directory.
            mkdir -p .dart_tool
            printf '{"configVersion": 2, "packages": [\n  {"name": "leanfran", "rootUri": "file://%s", "packageUri": "lib/", "languageVersion": "3.14"},\n  {"name": "app", "rootUri": "../", "packageUri": "lib/", "languageVersion": "3.14"}\n]}\n' \
                "$1" >.dart_tool/package_config.json
            ;;
        kotlin) export LEANFRAN_KOTLIN_CLASSPATH="$1/test-out/leanfran-kotlin.jar:$1/test-out/leanfran-java.jar" ;;
        python) export PYTHONPATH="$1/src:src" ;;
        typescript)
            mkdir -p node_modules
            rm -f node_modules/leanfran
            ln -s "$1" node_modules/leanfran
            ;;
        clojure)
            # The classes of maint/Clojure/compile-cli.sh start faster. Clojure reads a source that is newer than its class.
            clojure_classes=
            if [[ -d $1/test-out/cli-classes ]]; then clojure_classes=" \"$1/test-out/cli-classes\""; fi
            printf '{:paths ["src"%s] :deps {io.github.conao3/leanfran {:local/root "%s"}}}\n' "$clojure_classes" "$1" >deps.edn
            ;;
        php)
            mkdir -p vendor/conao3
            rm -f vendor/conao3/leanfran vendor/autoload.php
            ln -s "$1" vendor/conao3/leanfran
            ln -s "$1/vendor/autoload.php" vendor/autoload.php
            ;;
        go)
            printf 'module example.com/facts\n\ngo 1.26\n\nrequire github.com/conao3/leanfran-go v0.15.0\n\nreplace github.com/conao3/leanfran-go => %s\n\ntool github.com/conao3/leanfran-go/cmd/leanfran-go\n' \
                "$1" >go.mod
            ;;
        zig)
            # The path of a Zig package is relative.
            cat >build.zig.zon <<ZON
.{
    .name = .app,
    .version = "0.0.0",
    .fingerprint = 0xc96e70cf31244b37,
    .minimum_zig_version = "0.17.1",
    .dependencies = .{ .leanfran = .{ .path = "$(python3 -c 'import os, sys; print(os.path.relpath(*map(os.path.realpath, sys.argv[1:])))' "$1" .)" } },
    .paths = .{""},
}
ZON
            cat >build.zig <<'ZIG'
const std = @import("std");
const leanfran_pkg = @import("leanfran");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const dep = b.dependency("leanfran", .{ .target = target, .optimize = optimize });
    const exe = b.addExecutable(.{ .name = "app", .root_module = b.createModule(.{
        .root_source_file = b.path("src/main.zig"),
        .target = target,
        .optimize = optimize,
    }) });
    leanfran_pkg.setup(b, dep, .{ .compile = &.{exe}, .modules = &.{exe.root_module} });
    b.installArtifact(exe);
    const run = b.addRunArtifact(exe);
    run.addPassthruArgs();
    b.step("run", "Run the program").dependOn(&run.step);
}
ZIG
            ;;
    esac
}

printf '[embed.%s]\n' "$lang" >leanfran.toml
case $lang in
    rust)
        (cd "$root/langs/Rust" && cargo build -q -p cargo-leanfran)
        export PATH="$root/langs/Rust/target/debug:$PATH"
        depend "$root/langs/Rust"
        printf 'fn main() {\n    leanfran_build::Builder::new().compile().unwrap();\n}\n' >build.rs
        mkdir -p src
        printf 'mod facts;\n\nfn main() {\n    println!("{}", facts::facts::twice(3));\n    let n = std::env::args().nth(1).unwrap().parse().unwrap();\n    facts::facts::unwritten(n);\n}\n' >src/main.rs
        file=src/facts.rs block=app::facts::facts
        before=$'leanfran::lean! {\n    pub mod facts;\n    r#"' after=$'\n"#\n}'
        ;;
    python)
        printf '[project]\nname = "app"\nversion = "0"\n' >pyproject.toml
        mkdir -p src/app
        touch src/app/__init__.py
        printf 'paths = ["src/app"]\n' >>leanfran.toml
        file=src/app/facts.py block=app.facts:facts
        before=$'from leanfran import lean\n\nfacts = lean(\n    "facts",\n    """' after=$'\n""",\n)'
        depend "$root/langs/Python"
        run=(uv run --no-sync --project "$root/langs/Python")
        ;;
    typescript)
        printf '{"name": "app", "type": "module", "dependencies": {"leanfran": "*"}}\n' >package.json
        mkdir -p src
        depend "$root/langs/TypeScript"
        file=src/facts.ts block=src/facts.ts:facts
        before=$'import { lean, type LeanBlock } from "leanfran"\n\nexport const block: LeanBlock = lean(\n  "facts",\n  String.raw`' after=$'\n`,\n)'
        ;;
    clojure)
        depend "$root/langs/Clojure"
        mkdir -p src/app
        file=src/app/facts.clj block=app.facts/facts
        before=$'(ns app.facts\n  (:require [leanfran.core :as lean]))\n\n(lean/deflean facts\n  "' after=$'")'
        ;;
    php)
        printf '{"name": "app/app", "autoload": {"psr-4": {"App\\\\": "src/"}}}\n' >composer.json
        mkdir -p src
        depend "$root/langs/PHP"
        file=src/Facts.php block='App\Facts'
        before=$'<?php\n\ndeclare(strict_types=1);\n\nnamespace App;\n\nuse Conao3\\Leanfran\\Lean;\n\n#[Lean(<<<\'LEAN\'' after=$'\nLEAN)]\nfinal class Facts\n{\n    use Facts\\Functions;\n}'
        ;;
    go)
        depend "$root/langs/Go"
        file=facts.go block=example.com/facts
        before=$'package facts\n\nimport "github.com/conao3/leanfran-go"\n\nvar _ = leanfran.Lean(`' after=$'\n`)'
        ;;
    swift)
        export LEANFRAN_SWIFT_CLI="$root/langs/Swift/test-out/leanfran-swift"
        depend "$root/langs/Swift"
        file=main.swift block=facts
        before=$'import Foundation\nimport Leanfran\nLeanfran.lean("facts", #"""'
        after=$'\n"""#)\ndo {\n  let n = try Facts.twice(3)\n  FileHandle.standardOutput.write(Data("\\(n)\\n".utf8))\n  _ = try Facts.unwritten(UInt32(CommandLine.arguments[1])!)\n} catch {\n  FileHandle.standardError.write(Data("\\(error)\\n".utf8))\n  exit(1)\n}'
        ;;
    csharp)
        export LEANFRAN_CSHARP_CLI="$root/langs/CSharp/test-out/cli/Leanfran.Cli.dll"
        depend "$root/langs/CSharp"
        file=Program.cs block=facts
        before=$'using System;\nusing Leanfran;\n\nLean.Block("facts", """'
        after=$'\n""");\ntry\n{\n    Console.WriteLine(Facts.Twice(3));\n    Facts.Unwritten(uint.Parse(args[0]));\n    return 0;\n}\ncatch (Exception e)\n{\n    Console.Error.WriteLine(e.Message);\n    return 1;\n}'
        ;;
    ruby)
        depend "$root/langs/Ruby"
        file=facts.rb block=facts
        before="require 'leanfran'
Facts = Leanfran.lean('facts', <<~'LEAN')"
        after=$'\nLEAN'
        ;;
    elixir)
        depend "$root/langs/Elixir"
        mkdir -p lib
        file=lib/facts.ex block=lib.facts
        before=$'defmodule App.Facts do\n  use Leanfran\n\n  lean :facts, ~S"""'
        after=$'\n"""\n\n  def twice(n), do: Facts.twice(n)\n  def unwritten(n), do: Facts.unwritten(n)\nend'
        ;;
    java)
        depend "$root/langs/Java"
        mkdir -p src/app
        file=src/app/Facts.java block=app.Facts
        before=$'package app;\n\nimport io.github.conao3.leanfran.LeanBlock;\n\n@LeanBlock("""'
        after=$'\n    """)\npublic final class Facts {}'
        ;;
    kotlin)
        depend "$root/langs/Kotlin"
        mkdir -p src/main/kotlin/app
        file=src/main/kotlin/app/Blocks.kt block=app.facts
        before=$'package app\n\nimport io.github.conao3.leanfran.kotlin.LeanBlock\n\n@LeanBlock(\n    "facts",\n    """'
        after=$'\n""",\n)\nprivate class Blocks'
        ;;
    dart)
        printf 'name: app\nenvironment:\n  sdk: ^3.14.3\n' >pubspec.yaml
        depend "$root/langs/Dart"
        mkdir -p lib bin
        printf "import 'package:app/_lean/facts.dart';\n\nvoid main(List<String> args) {\n  print(Facts.twice(3));\n  Facts.unwritten(int.parse(args.single));\n}\n" >bin/main.dart
        file=lib/facts.dart block=facts
        before=$'import \'package:leanfran/leanfran.dart\';\n\nconst facts = LeanBlock(\'facts\', r\'\'\''
        after=$'\n\'\'\');'
        ;;
    zig)
        export LEANFRAN_ZIG_CLI="$root/langs/Zig/test-out/leanfran-zig"
        export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$root/langs/Zig/test-out/zig-global-cache}
        depend "$root/langs/Zig"
        mkdir -p src "$ZIG_GLOBAL_CACHE_DIR"
        file=src/main.zig block=src/facts
        before='const std = @import("std");
const leanfran = @import("leanfran");

pub const facts = leanfran.lean(@import("_lean/facts.zig"),'
        after=');

pub fn main(init: std.process.Init) !void {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    const n = try std.fmt.parseInt(u32, args[1], 10);
    var stdout_buffer: [64]u8 = undefined;
    var stdout = std.Io.File.stdout().writerStreaming(init.io, &stdout_buffer);
    try stdout.interface.print("{d}\n", .{try facts.twice(.{ .gpa = init.gpa }, 3)});
    try stdout.interface.flush();
    var diag: leanfran.Diagnostics = .{};
    _ = facts.unwritten(.{ .gpa = init.gpa, .diag = &diag }, n) catch {
        var stderr_buffer: [64]u8 = undefined;
        var stderr = std.Io.File.stderr().writerStreaming(init.io, &stderr_buffer);
        try stderr.interface.print("{s}\n", .{diag.message()});
        try stderr.interface.flush();
        std.process.exit(1);
    };
}'
        ;;
    c)
        mkdir -p src
        printf 'sources = ["src/**/*.c"]\n' >>leanfran.toml
        file=src/facts.c block=facts
        before='/* leanfran:lean facts' after=$'\n*/'
        ;;
    cpp)
        # The runtime of the package, built once.
        cpp_runtime=$root/langs/Cpp/test-out/block/libleanfran_cpp.a
        if [[ ! -f $cpp_runtime ]] || find "$root/langs/Cpp/src" "$root/langs/Cpp/include" -newer "$cpp_runtime" -print | grep -q .; then
            cpp_objects=$(mktemp -d)
            find "$root/langs/Cpp/src" -name '*.cpp' -print0 | (cd "$cpp_objects" && xargs -0 -n 1 -P 4 "${CXX:-c++}" -std=c++20 -O1 -I "$root/langs/Cpp/include" -c)
            mkdir -p "$(dirname "$cpp_runtime")"
            ar rcs "$cpp_objects/runtime.a" "$cpp_objects"/*.o
            mv "$cpp_objects/runtime.a" "$cpp_runtime"
            rm -r "$cpp_objects"
        fi
        mkdir -p src
        file=src/facts.cpp block=facts
        before=$'#include <facts.hpp>\n\nLEANFRAN_BLOCK(facts, R"lean(' after=$'\n)lean");'
        ;;
    *)
        echo "$usage" >&2
        exit 252
        ;;
esac

write() {
    # Mix compares the times of files in seconds, so a change of a file waits for the next second.
    if [[ $lang == elixir && -e $file ]]; then sleep 1.1; fi
    if [[ $lang == java ]]; then
        { printf '%s\n' "$before"; printf '%s\n' "$1" | sed 's/^/    /'; printf '%s\n' "$after"; } >"$file"
    elif [[ $lang == zig ]]; then
        { printf '%s\n' "$before"; printf '%s\n' "$1" | sed 's/^/    \\\\/'; printf '%s\n' "$after"; } >"$file"
    else
        { printf '%s\n' "$before"; printf '%s' "$1"; printf '%s\n' "$after"; } >"$file"
    fi
}

call() {
    case $lang in
        # The program is target/debug/app in every script, so each script has a target directory.
        rust) CARGO_TARGET_DIR="$root/langs/Rust/test-out/fixtures/$(basename "$0" .sh)" cargo run -q -- "$1" ;;
        python) "${run[@]}" python -c "from app.facts import facts; print(facts.twice(3)); facts.unwritten($1)" ;;
        typescript) node --input-type=module -e "import * as facts from './src/_lean/facts.ts'; import './src/facts.ts'; console.log(facts.twice(3)); facts.unwritten($1)" ;;
        clojure) clojure -J-XX:-UsePerfData -M -e "(require 'app.facts) (println (app.facts/twice 3)) (app.facts/unwritten $1)" ;;
        php)
            php -r "require 'vendor/autoload.php'; foreach (glob('src/Facts/{,Internal/}*.php', GLOB_BRACE) as \$f) require \$f;
                require 'src/Facts.php'; echo App\\Facts::twice(3), PHP_EOL; App\\Facts::unwritten($1);"
            ;;
        go)
            mkdir -p cmd
            printf 'package main\n\nimport (\n\t"fmt"\n\n\t"example.com/facts"\n)\n\nfunc main() {\n\tfmt.Println(facts.Twice(3))\n\tfacts.Unwritten(%s)\n}\n' "$1" >cmd/main.go
            go run ./cmd
            ;;
        swift)
            swiftc -swift-version 6 -I "$swift_lib" -L "$swift_lib" -lLeanfran "$PWD/main.swift" "$PWD/_Lean/Facts.swift" -o app || return
            ./app "$1"
            ;;
        csharp)
            # The SDK does not compile the files of a directory whose name starts with a dot.
            local artifacts
            artifacts="$PWD/.artifacts/$(basename "$csharp_package")"
            dotnet build app.csproj -c Release --artifacts-path "$artifacts" --disable-build-servers -v quiet >&2 || return
            dotnet "$artifacts/bin/app/release/app.dll" "$1"
            ;;
        ruby) ruby -I "$LEANFRAN_RUBY_LIB" -r./facts -e "puts Facts.twice(3); Facts.unwritten($1)" ;;
        zig) zig build run -- "$1" ;;
        elixir)
            mix compile --warnings-as-errors >&2 || return
            mix run --no-compile -e "IO.puts(App.Facts.twice(3)); App.Facts.unwritten($1)"
            ;;
        java)
            cat > Main.java <<'JAVA'
import app.facts.Facts;

public class Main {
    public static void main(String[] args) {
        System.out.println(Facts.twice(3));
        Facts.unwritten(Long.parseLong(args[0]));
    }
}
JAVA
            javac --release 21 -encoding UTF-8 -Xlint:all -Werror -cp "$LEANFRAN_JAVA_CLASSPATH" \
                -d build "$file" src/app/facts/*.java Main.java || return
            java -XX:-UsePerfData -cp "build:$LEANFRAN_JAVA_CLASSPATH" Main "$1"
            ;;
        kotlin)
            cat > src/main/kotlin/app/Main.kt <<'KT'
package app

fun main(args: Array<String>) {
    println(Facts.twice(3u))
    Facts.unwritten(args[0].toUInt())
}
KT
            rm -rf build
            kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -Werror \
                -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d build src/main/kotlin >&2 || return
            java -XX:-UsePerfData -cp "build:$LEANFRAN_KOTLIN_CLASSPATH:$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar" \
                app.MainKt "$1"
            ;;
        dart) dart bin/main.dart "$1" ;;
        c)
            printf '#include "facts.h"\n#include <stdio.h>\n\nint main(void) {\n    uint32_t r;\n    lf_error e = {0};\n    if (leanfran_init(&e) != LF_OK || facts_twice(3, &r, &e) != LF_OK) return 2;\n    printf("%%u\\n", r);\n    fflush(stdout);\n    return facts_unwritten(%s, &r, &e) != LF_OK;\n}\n' "$1" >main.c
            out=$(find . -name leanfran.pc -exec dirname {} \; | head -1)
            printf 'include %s/leanfran.mk\nbuild:\n\t@true\n' "$out" >build.mk
            make -s -f build.mk build || return
            eval 'cc -std=c11 main.c -o main '"$(PKG_CONFIG_PATH=$out pkg-config --cflags --libs leanfran)" || return
            ./main
            ;;
        cpp)
            cat >main.cpp <<'CPP'
#include <facts.hpp>

#include <cstdio>
#include <exception>

int main() {
    try {
        std::printf("%u\n", static_cast<unsigned>(lean::facts::twice(3)));
        std::fflush(stdout);
        static_cast<void>(lean::facts::unwritten(ARGUMENT));
    } catch (const std::exception &e) {
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
}
CPP
            cat >build.mk <<'MK'
include leanfran-cpp/leanfran.mk
main: main.cpp src/facts.cpp $(LEANFRAN_CPP_SOURCES)
	$(CXX) -std=c++20 -Wall -Wextra -Werror $(LEANFRAN_CPP_CPPFLAGS) -I'$(RUNTIME)/include' -DARGUMENT=$(ARGUMENT) \
		$^ '$(LIBRARY)' -o $@
.PHONY: main
MK
            make -s -f build.mk CXX="${CXX:-c++}" RUNTIME="$root/langs/Cpp" LIBRARY="$cpp_runtime" ARGUMENT="$1" || return
            ./main
            ;;
    esac
}
