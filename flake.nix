{
  description = "leanfran: Lean 4 backends for Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, C++, Emacs Lisp, Verilog, SQL, and DynamoDB";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
    # Emscripten 6.0.9 targets the Binaryen 132 pass pipeline.
    wasm-tools.url = "github:NixOS/nixpkgs/02c087f3fe673c9e317f206a627cb6b910336dbe";
    flake-parts.url = "github:hercules-ci/flake-parts";
    treefmt-nix.url = "github:numtide/treefmt-nix";
    aeneas.url = "github:AeneasVerif/aeneas/5a1b6eb7abc81e3ec82724c23a4b027d5b7c0a91";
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
          # The sources of the compiler, from the tables of lakefile.toml. The libraries of tests/ are not part of it.
          compilerSources =
            let
              inherit (pkgs.lib) fileset;
              lakefile = builtins.fromTOML (builtins.readFile ./lakefile.toml);
              path = file: ./. + "/${file}";
              libraries = builtins.filter (
                library: !(pkgs.lib.hasPrefix "tests/" (library.srcDir or ""))
              ) lakefile.lean_lib;
              librarySources =
                library:
                let
                  root = path "${library.srcDir or "."}/${library.name}";
                in
                [
                  root
                  (fileset.maybeMissing (root + ".lean"))
                ];
            in
            fileset.unions (
              [
                ./lean-toolchain
                ./lakefile.toml
                ./lake-manifest.json
                ./Main.lean
              ]
              ++ builtins.concatMap librarySources libraries
              ++ map (input: path input.path) (lakefile.input_dir ++ lakefile.input_file)
            );
          nodejs = pkgs.nodejs_26;
          pnpm = pkgs.pnpm.override { nodejs-slim = pkgs.nodejs-slim_26; };
          jdk = pkgs.jdk25;
          clojure = pkgs.clojure.override { inherit jdk; };
          mkVp =
            nodejs: pnpm:
            pkgs.writeShellApplication {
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
          vp = mkVp nodejs pnpm;
          nodejs22 = pkgs.nodejs_22;
          pnpm22 = pkgs.pnpm.override { nodejs-slim = pkgs.nodejs-slim_22; };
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
                  url = "https://codeload.github.com/leanprover/lean4/tar.gz/refs/tags/v4.37.1";
                  sha256 = "5f5bfdb0155cd36348c7f109ddd8a8600f585de61a1843c1032dcecfbeaeefed";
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
          rustCoreTools = [
            pkgs.elan
            pkgs.rustc
            pkgs.cargo
            pkgs.clippy
            pkgs.rustfmt
            pkgs.cargo-nextest
            pkgs.gcc
            pkgs.lld
            nodejs
          ];
          rustTools = rustCoreTools ++ [ inputs.aeneas.packages.${system}.default ];
          pythonToolsFor = python: [
            python
            pkgs.uv
            pkgs.ruff
            pkgs.gcc
          ];
          pythonTools = pythonToolsFor pkgs.python314;
          typescriptToolsFor = nodejs: pnpm: [
            nodejs
            pnpm
            (mkVp nodejs pnpm)
            pkgs.gcc
          ];
          typescriptTools = typescriptToolsFor nodejs pnpm;
          clojureToolsFor = jdk: [
            pkgs.nodejs
            jdk
            (pkgs.clojure.override { inherit jdk; })
            pkgs.clj-kondo
            pkgs.cljstyle
          ];
          clojureTools = clojureToolsFor jdk;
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
          # The JSON dump of later versions of Clang does not name the namespace of an enum, which the C++ translation reads.
          llvm = pkgs.llvmPackages_21;
          # In this order, `cc` is GCC, and `CC` and `NIX_CC`, which Lake reads, are Clang.
          cCompilers = pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
            pkgs.gcc
            llvm.clang
          ];
          cTools = [
            pkgs.go
            llvm.clang-tools
            pkgs.cmake
            pkgs.pkg-config
            pkgs.python3
          ]
          ++ cCompilers;
          cppTools =
            gcc:
            [
              llvm.clang-tools
              pkgs.cmake
              pkgs.ninja
              pkgs.pkg-config
              (pkgs.python3.withPackages (p: [ p.jsonschema ]))
            ]
            ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
              gcc
              llvm.clang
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
          # Hex runs on the Elixir that builds it, so the scope replaces the default Elixir of nixpkgs.
          beam118 = pkgs.beam27Packages.overrideScope (_: previous: { elixir = previous.elixir_1_18; });
          beam120 = pkgs.beam29Packages.overrideScope (_: previous: { elixir = previous.elixir_1_20; });
          elixirTools =
            beam:
            [
              beam.elixir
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
          dynamodbTools = [
            (pkgs.python3.withPackages (p: [
              p.boto3
              p.jsonschema
              p.moto
            ]))
          ]
          ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          zigTools = [
            pkgs.zig_0_17
            (pkgs.python3.withPackages (p: [ p.jsonschema ]))
          ]
          ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux pkgs.gcc;
          pythonEnvFor = python: {
            UV_PYTHON_DOWNLOADS = "never";
            UV_PYTHON = "${python}/bin/python3";
          };
          pythonEnv = pythonEnvFor pkgs.python314;
        in
        {
          packages = {
            leanfran = pkgs.stdenv.mkDerivation {
              pname = "leanfran";
              inherit version;
              src = pkgs.lib.fileset.toSource {
                root = ./.;
                fileset = compilerSources;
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
                  beam118.elixir
                  beam118.hex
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
                  beam118.elixir
                  beam118.hex
                  pkgs.dart
                  pkgs.zig_0_17
                  pkgs.pkg-config
                  pkgs.cmake
                  pkgs.ninja
                ]
                ++ pkgs.lib.optional pkgs.stdenv.hostPlatform.isLinux llvm.clang;
              env = pythonEnv // dotnetEnv // elixirBuild;
            };
            rust = pkgs.mkShell { packages = common ++ treefmt ++ rustTools; };
            rust-core = pkgs.mkShell { packages = common ++ treefmt ++ rustCoreTools; };
            python = pkgs.mkShell {
              packages = common ++ treefmt ++ pythonTools;
              env = pythonEnv;
            };
            python312 = pkgs.mkShell {
              packages = common ++ pythonToolsFor pkgs.python312;
              env = pythonEnvFor pkgs.python312 // {
                UV_PROJECT_ENVIRONMENT = ".venv-312";
              };
            };
            typescript = pkgs.mkShell { packages = common ++ treefmt ++ typescriptTools; };
            node22 = pkgs.mkShell { packages = common ++ typescriptToolsFor nodejs22 pnpm22; };
            clojure = pkgs.mkShell { packages = common ++ treefmt ++ clojureTools; };
            clojure21 = pkgs.mkShell { packages = common ++ clojureToolsFor pkgs.jdk21; };
            php = pkgs.mkShell { packages = common ++ phpTools pkgs.php84; };
            php85 = pkgs.mkShell { packages = common ++ phpTools pkgs.php85; };
            go = pkgs.mkShell { packages = common ++ goTools pkgs.go; };
            go126 = pkgs.mkShell { packages = common ++ goTools pkgs.go_1_26; };
            # The part of `c` that builds the compiler.
            compiler = pkgs.mkShell { packages = common ++ cCompilers; };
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
              packages = common ++ elixirTools beam118;
              env = elixirEnv // elixirBuild;
            };
            elixir120 = pkgs.mkShell {
              packages = common ++ elixirTools beam120;
              env = elixirEnv // {
                MIX_BUILD_ROOT = "_build/e120";
              };
            };
            verilog = pkgs.mkShell { packages = common ++ verilogTools; };
            elisp = pkgs.mkShell { packages = common ++ [ pkgs.emacs-nox ]; };
            sql = pkgs.mkShell { packages = common ++ sqlTools; };
            dynamodb = pkgs.mkShell { packages = common ++ dynamodbTools; };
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
