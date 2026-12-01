# Add a language

Add support for the language requested by the contributor to leanfran.

Read `AGENTS.md`, `CONTRIBUTING.md` and the existing backend development guides first.
For a backend that translates Lean IR, follow the existing emitters and
host-language runtimes. Match Lean's runtime semantics and extern conventions.
Give the backend a Lake project under `langs/<LANGUAGE>/` for its tests and oracles, and
compare its public calls with the native Lean oracle. Put its command line in the module
`Lean<X>.Cli`: a command table of `Leanfran.Cli` with `module generate`, which
`Leanfran.Module.command` runs with the `emit` function of a `Leanfran.Module.Language` value,
and `obligations check` and `theorems check`, which `Leanfran.Check.command` and
`Leanfran.Check.theoremsCommand` run with a policy. Add its library to
the root `lakefile.toml` and to the `leanfran` package of `flake.nix`, and its `--lang` value to
the root `Main.lean` and to `maint/test-cli.sh`. Write
the expected command-line output of the language in `maint/cli-expect/<language>.txt` (the format is in
`maint/cli-expect/lib.sh`). Add host-language tests, runnable examples
and documentation covering setup, usage and supported features.

To embed Lean blocks in host-language sources, join `leanfran --lang <language> sync`,
`check` and `status`. `Leanfran.Embed` (`Leanfran/Embed/`) runs them for every language: it
writes the Lake workspace in `.leanfran/<language>/workspace`, builds the blocks, maps Lean
errors to the host source, generates and installs the files, and writes
`leanfran.manifest.json` and `leanfran.lock`. The backend supplies two things:

- A `Leanfran.Embed.Backend` value in `Lean<X>/Embed.lean`. It names the language and the
  package file (such as `go.mod`) that marks the project root without `leanfran.toml`, launches
  the language package, and gives the
  workspace `lakefile.toml` and the Lean support modules. `Lean<X>.Cli` adds
  `Leanfran.Embed.commands` of this value to its command table, and `languages` of
  `Leanfran/Config.lean` lists the keys of its `[embed.<language>]` table and its Lean libraries.
  Add these libraries to `OTHER_LIBRARIES` of `langs/Rust/crates/leanfran-build/src/gen.rs` too,
  which lets `cargo leanfran check` skip the proofs of the language: the Rust test
  `crates/leanfran-build/tests/gen.rs` fails while the two lists differ.
  Generated files start with the line of `Leanfran.Header.text`: `sync` removes and overwrites the
  files of the manifest and those whose line names a module of these libraries.
- The commands `scan` and `translate` of the language package. Both take no arguments and
  read one JSON object with the project root as `root` from standard input. `scan` also
  receives the table `[embed.<language>]` of `leanfran.toml` as `config` (an empty object
  without one) and the `[[require]]` tables as `require`, reads the project's sources and
  prints the blocks, their source positions and hashes, and the functions to verify as one
  JSON object. A block whose Lean imports the translation of a function has
  `"needs_models": true`, and may list the ids of the functions that it needs as `"functions"`:
  the block is stale when one of them changes, or any function without the list. `translate` also receives that result as `scan`
  and the generation summaries as `blocks`, and prints the Lean translation of the
  functions. `sync` builds, generates and installs the blocks without `needs_models` first,
  then runs `translate` and does the same with the others and with the blocks that use them;
  `blocks` has only the blocks of the first stage, and the lakefile must build them without
  the modules of the second stage. A `sync` that the language starts while it compiles or loads the project, with
  `LEANFRAN_AUTO_SYNC=1`, gets `LEANFRAN_SYNC_MODELS=0` when `translate` would start that again: it ends after the first
  stage and leaves the others stale. `check` then judges the theorems of every block with
  `theorems check`: the workspace must not turn warnings into errors, since a `sorry` of a block is a
  warning of `sync`, and the runtime must define `lean_sorry`. Both run in the project root, write no files, compare
  `LEANFRAN_VERSION`, `LEANFRAN_GENERATOR_VERSION` and `LEANFRAN_LEAN_VERSION` with the
  package's own constants, and exit with 0, with 252 for arguments or an input that they
  cannot read, with 254 for an error in the project
  (`<file>:<line>:<column>: error: <message>` on standard error), or with 255 for an error in
  the environment. Other messages start with `leanfran: `. An unreadable input is
  `leanfran: the input of <command> is not JSON: <reason>` or
  `leanfran: the input of <command> must be an object with the string "root"`.

The Go backend is the example: `langs/Go/LeanGo/Embed.lean` holds its `Backend`, and
`langs/Go/cmd/leanfran-go/` holds `scan` and `translate`. `maint/test-embed.sh` runs the
shared flow with the fake package `tests/embed/fake.sh`; the `scan` and `translate` results
that the script writes for it show the JSON that the two commands exchange with the compiler.
`maint/test-theorems.sh` checks a block with unproved theorems in a new project of each language.

A backend that uses Lean's native emitter and runtime should exercise the API
and build integration it supplies. See the [C development guide](c-development.md)
for checks covering wrappers, initialization, ownership and linking.

Give the backend's Makefile the targets `build`, `test`, `test-generate`, `check-samples`,
`check-verify`, `check-cli`, `check`, `format`, `format-check` and `gen-externs`; a target
without work in this backend has no recipe. `check` runs the checks and `format-check`.
`maint/test-make-targets.sh` checks the names. List the expected command lines of
`leanfran --lang <language>` and of the language package in
`maint/cli-expect/<language>.txt`, and add the language to `maint/test-cli.sh`,
`maint/test-host.sh` (`check-cli`) and `maint/test-generate.sh` (`test-generate`).

Write `docs/<language>-guide.md` with the sections `Install`, `Quick start`, `Lean blocks`,
`Types`, `Generated code`, `Commands`, `Configuration`, `Verifying <Language> functions` and
`Limits`, in this order. Samples go under `Quick start`, performance and the runtime under
`Generated code`, and the verification section has `Marking a function`,
`Obligations and proof status` and `Random tests`. `langs/<LANGUAGE>/README.md` has `Install`,
`First Lean block` and `Next steps`, and `docs/<language>-development.md` has `Layout`,
`Conventions`, `Testing` and `Publishing`. Use the words "Lean block", "generated code",
"model" (the Lean translation of a function), "obligation", "workspace"
(`.leanfran/<language>/workspace`) and "project file" (`leanfran.toml`) in them. Describe the
`[embed.<language>]` table in the settings of `docs/generate-guide.md`.

Integrate the backend into the shared Nix environment, root Makefile and CI. Add
the backend and its development guide to `CONTRIBUTING.md` and update the
repository layout in `AGENTS.md`.
List the language in the root README: the registry badge in the header, the
language and documentation tables, and the install notes in Get started.
Run the relevant build, test and formatting checks, and report their results
along with any remaining limitations for review.
