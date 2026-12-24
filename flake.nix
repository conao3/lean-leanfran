{
  description = "leanfran: Lean 4 backends for Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, C++, Verilog, and SQL";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
    # Emscripten 6.0.9 targets the Binaryen 132 pass pipeline.
    wasm-tools.url = "github:NixOS/nixpkgs/02c087f3fe673c9e317f206a627cb6b910336dbe";
    flake-parts.url = "github:hercules-ci/flake-parts";
    treefmt-nix.url = "github:numtide/treefmt-nix";
    aeneas.url = "github:AeneasVerif/aeneas/c5eb4a28cef65e0aa27743105308243e535a2a2b";
  };

  outputs =
    inputs:
    inputs.flake-parts.lib.mkFlake { inherit inputs; } {
      imports = [ inputs.treefmt-nix.flakeModule ];
      systems = [
        "x86_64-linux"
        "aarch64-darwin"
      ];
      perSystem =
        {
          pkgs,
          config,
          system,
          ...
        }:
        let
          version = (builtins.fromTOML (builtins.readFile ./langs/Rust/Cargo.toml)).workspace.package.version;
          nodejs = pkgs.nodejs_26;
          pnpm = pkgs.pnpm.override { nodejs-slim = pkgs.nodejs-slim_26; };
          jdk = pkgs.jdk25;
          clojure = pkgs.clojure.override { inherit jdk; };
          vp = pkgs.writeShellApplication {
            name = "vp";
            runtimeInputs = [
              nodejs
              pnpm
            ];
            text = ''
              workspace_root="$PWD"
              while [[ "$workspace_root" != / && ! -f "$workspace_root/pnpm-workspace.yaml" ]]; do
                workspace_root="$(dirname "$workspace_root")"
              done
              if [[ ! -f "$workspace_root/pnpm-workspace.yaml" ]]; then
                echo "vp must run inside the TypeScript workspace" >&2
                exit 1
              fi
              if [[ "''${1:-}" == install ]]; then
                shift
                exec pnpm install "$@"
              fi
              vp_cli="$workspace_root/node_modules/vite-plus/bin/vp"
              if [[ ! -f "$vp_cli" ]]; then
                echo "The local Vite+ CLI is missing; run 'vp install' first" >&2
                exit 1
              fi
              export PATH="${nodejs}/bin:$workspace_root/node_modules/.bin:$PATH"
              ${pkgs.lib.optionalString pkgs.stdenv.hostPlatform.isLinux ''
                # Keep tsrs beside its type libraries without modifying pnpm's hard-linked binary.
                tsrs="$workspace_root/node_modules/.pnpm/node_modules/@tsrs/linux-x64-gnu/tsrs"
                if [[ -f "$tsrs" && -z "''${TSRS_BINARY:-}" ]]; then
                  export TSRS_BINARY="$tsrs-${builtins.baseNameOf pkgs.stdenv.cc.cc.lib.outPath}"
                  if [[ ! -x "$TSRS_BINARY" || "$tsrs" -nt "$TSRS_BINARY" ]]; then
                    ${pkgs.patchelf}/bin/patchelf --set-interpreter ${pkgs.stdenv.cc.bintools.dynamicLinker} \
                      --set-rpath ${pkgs.lib.makeLibraryPath [ pkgs.stdenv.cc.cc ]} \
                      --output "$TSRS_BINARY.$$" "$tsrs"
                    mv "$TSRS_BINARY.$$" "$TSRS_BINARY"
                  fi
                fi
              ''}
              exec ${nodejs}/bin/node "$vp_cli" "$@"
            '';
          };
          wasmBinaryen = inputs.wasm-tools.legacyPackages.${system}.binaryen;
          wasmRuntime =
            pkgs.runCommand "leanfran-wasm-runtime"
              {
                nativeBuildInputs = [
                  pkgs.emscripten
                  pkgs.python3
                ];
                UV_INCLUDE = "${pkgs.libuv.dev}/include";
                LEANFRAN_WASM_LEAN_TARBALL = pkgs.fetchurl {
                  url = "https://codeload.github.com/leanprover/lean4/tar.gz/refs/tags/v4.35.0";
                  sha256 = "6747b099d03d3675f2716e7cf5924a16bfbf75822b13a3d36f51f933ffcc307b";
                };
              }
              ''
                mkdir "$out"
                export EM_CACHE="$out/em-cache"
                export EM_BINARYEN_ROOT=${wasmBinaryen}
                cp ${./langs/C/support/wasm/lean_c.py} lean_c.py
                cp ${./langs/C/support/wasm/runtime.py} runtime.py
                python3 -B runtime.py "$out" ${pkgs.lean4}/include
                # A link with the options of link.py builds the system libraries. Emscripten
                # builds a library that is missing from the cache itself.
                echo '#include <string>
                extern "C" int probe(const char *s) { try { return std::stoi(s); } catch (...) { return 0; } }' > probe.cpp
                em++ -Oz -fwasm-exceptions --no-entry -sMODULARIZE=1 -sEXPORT_ES6=1 \
                  -sENVIRONMENT=web,worker,node -sFILESYSTEM=0 -sALLOW_MEMORY_GROWTH=1 \
                  -sABORTING_MALLOC=0 -sEXPORTED_FUNCTIONS=_probe probe.cpp -o probe.mjs
              '';
          common = [ pkgs.lean4 ];
          # The formatter of nix fmt brings rustc: only for the shells whose Makefile runs treefmt.
          treefmt = [ config.treefmt.build.wrapper ];
          rustTools = [
            pkgs.elan
            pkgs.rustc
            pkgs.cargo
            pkgs.clippy
            pkgs.rustfmt
            pkgs.cargo-nextest
            pkgs.gcc
            pkgs.lld
            nodejs
            inputs.aeneas.packages.${system}.default
          ];
          pythonTools = [
            pkgs.python314
            pkgs.uv
            pkgs.ruff
            pkgs.gcc
          ];
          typescriptTools = [
            nodejs
            pnpm
            vp
            pkgs.gcc
          ];
          clojureTools = [
            jdk
            clojure
            pkgs.clj-kondo
            pkgs.cljstyle
          ];
          phpTools = php: [
            php
            php.packages.composer
            (pkgs.phpstan.override { inherit php; })
            (pkgs.phpunit.override { inherit php; })
            pkgs.mago
            pkgs.gcc
          ];
          goTools =
            go:
            [
              go
              pkgs.gofumpt
              pkgs.golangci-lint
              pkgs.go-tools
              pkgs.gopls
              pkgs.python3
              pkgs.gnumake
            ]
            ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          cTools = [
            pkgs.go
            pkgs.clang-tools
            pkgs.cmake
            pkgs.pkg-config
          ]
          ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
            pkgs.gcc
            pkgs.clang
          ];
          cppTools =
            gcc:
            [
              pkgs.clang-tools
              pkgs.cmake
              pkgs.ninja
              pkgs.pkg-config
              (pkgs.python3.withPackages (p: [ p.jsonschema ]))
            ]
            ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
              gcc
              pkgs.clang
            ];
          swiftTools = [
            pkgs.swift
            pkgs.swiftpm
            pkgs.swift-format
            (pkgs.python3.withPackages (p: [ p.jsonschema ]))
          ]
          ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          csharpTools = [
            pkgs.dotnet-sdk_10
            (pkgs.python3.withPackages (p: [ p.jsonschema ]))
          ]
          ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          dotnetEnv = {
            DOTNET_NOLOGO = "1";
            DOTNET_CLI_TELEMETRY_OPTOUT = "1";
            DOTNET_SKIP_FIRST_TIME_EXPERIENCE = "1";
          };
          elixirTools =
            beam: elixir:
            [
              elixir
              beam.hex
              (pkgs.python3.withPackages (p: [ p.jsonschema ]))
            ]
            ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          elixirEnv = {
            LC_ALL = "C.UTF-8";
            HEX_OFFLINE = "1";
          };
          # Each pair of Elixir and OTP has its own build directory.
          elixirBuild = {
            MIX_BUILD_ROOT = "_build/e118";
          };
          javaTools =
            java:
            [
              java
              (pkgs.python3.withPackages (ps: [ ps.jsonschema ]))
            ]
            ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          # The kotlinc wrapper puts its own JDK first on PATH.
          kotlinTools =
            java:
            [
              (pkgs.kotlin.override { jre = java; })
              java
              pkgs.ktfmt
              (pkgs.python3.withPackages (ps: [ ps.jsonschema ]))
            ]
            ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          dartTools = [
            pkgs.dart
            pkgs.jq
            (pkgs.python3.withPackages (p: [ p.jsonschema ]))
          ]
          ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          verilogTools = [
            pkgs.verilator
            pkgs.iverilog
            pkgs.yosys
            pkgs.python3
            pkgs.gnumake
          ]
          ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          sqlTools = [
            pkgs.postgresql_18
            pkgs.sqlite
            pkgs.python3
            pkgs.gnumake
          ]
          ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          zigTools = [
            pkgs.zig_0_17
            (pkgs.python3.withPackages (p: [ p.jsonschema ]))
          ]
          ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          pythonEnv = {
            UV_PYTHON_DOWNLOADS = "never";
            UV_PYTHON = "${pkgs.python314}/bin/python3";
          };
        in
        {
          packages = {
            leanfran = pkgs.stdenv.mkDerivation {
              pname = "leanfran";
              inherit version;
              src = pkgs.lib.fileset.toSource {
                root = ./.;
                fileset = pkgs.lib.fileset.unions [
                  ./lean-toolchain
                  ./lakefile.toml
                  ./lake-manifest.json
                  ./Main.lean
                  ./Leanfran
                  ./langs/Rust/LeanRust.lean
                  ./langs/Rust/LeanRust
                  ./langs/Python/LeanPython.lean
                  ./langs/Python/LeanPython
                  ./langs/Python/src/leanfran/lean/LeanPythonLib
                  ./langs/TypeScript/LeanTs.lean
                  ./langs/TypeScript/LeanTs
                  ./langs/TypeScript/src/lean/LeanTsLib
                  ./langs/Clojure/LeanClj.lean
                  ./langs/Clojure/LeanClj
                  ./langs/Clojure/resources/leanfran/lean
                  ./langs/PHP/LeanPhp.lean
                  ./langs/PHP/LeanPhp
                  ./langs/PHP/src/lean/LeanPhpLib
                  ./langs/Go/LeanGo.lean
                  ./langs/Go/LeanGo
                  ./langs/Go/lean/LeanGoLib
                  ./langs/C/LeanC.lean
                  ./langs/C/LeanC
                  ./langs/C/support
                  ./langs/C/lean/LeanfranC
                  ./langs/C/lean/LeanCLib
                  ./langs/Java/LeanJava.lean
                  ./langs/Java/LeanJava
                  ./langs/Java/lean/LeanJavaLib
                  ./langs/Ruby/LeanRuby.lean
                  ./langs/Ruby/LeanRuby
                  ./langs/Swift/LeanSwift.lean
                  ./langs/Swift/LeanSwift
                  ./langs/Swift/Sources/Leanfran/lean/LeanSwiftLib
                  ./langs/Verilog/LeanVerilog.lean
                  ./langs/Verilog/LeanVerilog
                  ./langs/SQL/LeanSql.lean
                  ./langs/SQL/LeanSql
                  ./langs/Ruby/lib/leanfran/lean/LeanRubyLib
                  ./langs/CSharp/LeanCSharp.lean
                  ./langs/CSharp/LeanCSharp
                  ./langs/CSharp/src/Leanfran/lean/LeanCSharpLib
                  ./langs/Elixir/LeanElixir.lean
                  ./langs/Elixir/LeanElixir
                  ./langs/Elixir/lib/leanfran/lean/LeanElixirLib
                  ./langs/Kotlin/LeanKotlin.lean
                  ./langs/Kotlin/LeanKotlin
                  ./langs/Kotlin/lean/LeanKotlinLib
                  ./langs/Dart/LeanDart.lean
                  ./langs/Dart/LeanDart
                  ./langs/Dart/lean/LeanDartLib
                  ./langs/Zig/LeanZig.lean
                  ./langs/Zig/LeanZig
                  ./langs/Zig/src/lean/LeanZigLib
                  ./langs/Cpp/LeanCpp.lean
                  ./langs/Cpp/LeanCpp
                  ./langs/Cpp/lean/LeanCppLib
                ];
              };
              nativeBuildInputs = [
                pkgs.lean4
                pkgs.makeWrapper
              ];
              buildPhase = ''
                runHook preBuild
                lake build leanfran
                runHook postBuild
              '';
              installPhase = ''
                runHook preInstall
                install -Dm755 .lake/build/bin/leanfran $out/bin/leanfran
                wrapProgram $out/bin/leanfran --set-default LEAN_SYSROOT ${pkgs.lean4}
                install -Dm644 langs/Go/lean/LeanGoLib/Go.lean $out/share/leanfran-go/LeanGoLib/Go.lean
                install -Dm644 -t $out/share/leanfran-c langs/C/support/leanfran.h langs/C/support/leanfran.c
                runHook postInstall
              '';
              meta.mainProgram = "leanfran";
            };
            wasm = pkgs.writeShellApplication {
              name = "leanfran-wasm";
              runtimeInputs = [
                config.packages.leanfran
                pkgs.lean4
                pkgs.emscripten
                pkgs.python3
                pkgs.git
              ];
              text = ''
                export EM_BINARYEN_ROOT=${wasmBinaryen}
                export LEANFRAN_WASM_RUNTIME=${wasmRuntime}
                export UV_INCLUDE=${pkgs.libuv.dev}/include
                exec leanfran --lang wasm "$@"
              '';
            };
            cargo-leanfran = pkgs.rustPlatform.buildRustPackage {
              pname = "cargo-leanfran";
              inherit version;
              src = pkgs.lib.fileset.toSource {
                root = ./.;
                fileset = pkgs.lib.fileset.unions [
                  ./LICENSE
                  ./langs/Rust/Cargo.toml
                  ./langs/Rust/Cargo.lock
                  ./langs/Rust/README.md
                  ./langs/Rust/crates
                  ./langs/Rust/tests
                  ./langs/Rust/samples
                ];
              };
              postUnpack = ''sourceRoot="$sourceRoot/langs/Rust"'';
              cargoLock.lockFile = ./langs/Rust/Cargo.lock;
              cargoBuildFlags = [
                "-p"
                "cargo-leanfran"
              ];
              cargoTestFlags = [
                "-p"
                "cargo-leanfran"
              ];
            };
            rust = pkgs.symlinkJoin {
              name = "leanfran-${version}";
              paths = [
                config.packages.leanfran
                config.packages.cargo-leanfran
                inputs.aeneas.packages.${system}.default
              ];
            };
            default = config.packages.leanfran;
          };
          # What the shells need and cache.nixos.org lacks: maint/ci-nix-cache.sh keeps it for CI.
          legacyPackages.uncached = {
            rust = [ inputs.aeneas.packages.${system}.default ];
            php = [
              (pkgs.phpstan.override { php = pkgs.php84; })
              (pkgs.phpunit.override { php = pkgs.php84; })
            ];
            wasm = [ wasmRuntime ];
          };
          devShells = {
            default = pkgs.mkShell {
              packages = pkgs.lib.unique (
                common
                ++ treefmt
                ++ rustTools
                ++ pythonTools
                ++ typescriptTools
                ++ clojureTools
                ++ phpTools pkgs.php84
                ++ goTools pkgs.go
                ++ cTools
                ++ cppTools pkgs.gcc
                ++ swiftTools
                ++ csharpTools
                ++ zigTools
                ++ [
                  pkgs.ruby_3_4
                  pkgs.beam27Packages.elixir_1_18
                  pkgs.beam27Packages.hex
                  (pkgs.kotlin.override { jre = jdk; })
                  pkgs.dart
                ]
              );
              env = pythonEnv // dotnetEnv // elixirBuild;
            };
            integration = pkgs.mkShell {
              packages =
                common
                ++ pythonTools
                ++ typescriptTools
                ++ [
                  pkgs.ruby_3_4
                  pkgs.swift
                  pkgs.swiftpm
                  pkgs.cargo
                  pkgs.rustc
                  pkgs.rustfmt
                  pkgs.go
                  jdk
                  (pkgs.kotlin.override { jre = jdk; })
                  clojure
                  pkgs.php84
                  pkgs.php84Packages.composer
                  pkgs.dotnet-sdk_10
                  pkgs.beam27Packages.elixir_1_18
                  pkgs.beam27Packages.hex
                  pkgs.dart
                  pkgs.zig_0_17
                  pkgs.pkg-config
                  pkgs.cmake
                  pkgs.ninja
                ]
                ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.clang;
              env = pythonEnv // dotnetEnv // elixirBuild;
            };
            rust = pkgs.mkShell { packages = common ++ treefmt ++ rustTools; };
            python = pkgs.mkShell {
              packages = common ++ treefmt ++ pythonTools;
              env = pythonEnv;
            };
            typescript = pkgs.mkShell { packages = common ++ treefmt ++ typescriptTools; };
            clojure = pkgs.mkShell { packages = common ++ treefmt ++ clojureTools; };
            php = pkgs.mkShell { packages = common ++ phpTools pkgs.php84; };
            php85 = pkgs.mkShell { packages = common ++ phpTools pkgs.php85; };
            go = pkgs.mkShell { packages = common ++ goTools pkgs.go; };
            go126 = pkgs.mkShell { packages = common ++ goTools pkgs.go_1_26; };
            c = pkgs.mkShell { packages = common ++ cTools; };
            wasm = pkgs.mkShell {
              packages = common ++ [
                nodejs
                pkgs.typescript
                pkgs.emscripten
                pkgs.python3
                pkgs.gnumake
              ];
              EM_BINARYEN_ROOT = wasmBinaryen;
              LEANFRAN_WASM_RUNTIME = wasmRuntime;
              LEANFRAN_WASM_EM_CACHE = "${wasmRuntime}/em-cache";
              UV_INCLUDE = "${pkgs.libuv.dev}/include";
            };
            swift = pkgs.mkShell { packages = common ++ swiftTools; };
            dart = pkgs.mkShell { packages = common ++ dartTools; };
            csharp = pkgs.mkShell {
              packages = common ++ csharpTools;
              env = dotnetEnv;
            };
            elixir = pkgs.mkShell {
              packages = common ++ elixirTools pkgs.beam27Packages pkgs.beam27Packages.elixir_1_18;
              env = elixirEnv // elixirBuild;
            };
            elixir120 = pkgs.mkShell {
              packages = common ++ elixirTools pkgs.beam29Packages pkgs.beam29Packages.elixir_1_20;
              env = elixirEnv // {
                MIX_BUILD_ROOT = "_build/e120";
              };
            };
            verilog = pkgs.mkShell { packages = common ++ verilogTools; };
            sql = pkgs.mkShell { packages = common ++ sqlTools; };
            ruby = pkgs.mkShell {
              packages = common ++ [
                pkgs.ruby_3_4
                pkgs.rubocop
                (pkgs.python3.withPackages (p: [ p.jsonschema ]))
                pkgs.gcc
              ];
            };
            ruby40 = pkgs.mkShell {
              packages = common ++ [
                pkgs.ruby_4_0
                (pkgs.python3.withPackages (p: [ p.jsonschema ]))
                pkgs.gcc
              ];
            };
            java = pkgs.mkShell {
              packages =
                common
                ++ treefmt
                ++ javaTools pkgs.jdk21
                ++ [ (pkgs.maven.override { jdk_headless = pkgs.jdk21; }) ];
            };
            java25 = pkgs.mkShell { packages = common ++ javaTools pkgs.jdk25; };
            kotlin = pkgs.mkShell {
              packages =
                common ++ kotlinTools pkgs.jdk21 ++ [ (pkgs.maven.override { jdk_headless = pkgs.jdk21; }) ];
            };
            kotlin25 = pkgs.mkShell { packages = common ++ kotlinTools pkgs.jdk25; };
            zig = pkgs.mkShell { packages = common ++ zigTools; };
            cpp = pkgs.mkShell { packages = common ++ cppTools pkgs.gcc; };
            cpp14 = pkgs.mkShell {
              packages = common ++ cppTools pkgs.gcc14;
              env = pkgs.lib.optionalAttrs pkgs.stdenv.hostPlatform.isLinux {
                # Lean's libleanrt.a is built with pkgs.gcc; keep GCC 14 for C++ compiles.
                LEAN_CC = "${pkgs.gcc}/bin/gcc";
              };
            };
          };
          treefmt = {
            projectRootFile = "flake.nix";
            programs.nixfmt.enable = true;
            programs.rustfmt.enable = true;
            programs.rustfmt.edition = "2021";
            programs.ruff-check.enable = true;
            programs.ruff-format.enable = true;
            settings.formatter.ruff-check.excludes = [
              "langs/Python/test-out/*"
              "langs/Python/samples/**/_lean/*"
              "langs/Python/tests/embed/**/_lean/*"
            ];
            settings.formatter.ruff-format.excludes = [
              "langs/Python/test-out/*"
              "langs/Python/samples/**/_lean/*"
              "langs/Python/tests/embed/**/_lean/*"
            ];
          };
        };
    };
}
