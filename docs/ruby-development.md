# Ruby development

## Layout

- Under `langs/Ruby/LeanRuby/`, `Cli.lean` defines the commands and replacement policy. `Generate.lean` selects roots, `EmitRuby.lean` lowers Lean IR and `Marshal.lean` emits the public API. `Marshal/Inspect.lean` collects type information.
- Under `langs/Ruby/lib/leanfran/`, `rt/` implements Lean operations. The public entry point loads the runtime without loading Prism. The tools under `cli/` scan Ruby source, translate methods and run model tests.
- `langs/Ruby/LeanRuby/Embed.lean` launches Ruby and shares the operation model in `langs/Ruby/lib/leanfran/lean/LeanRubyLib/Ruby.lean` with the gem. The project file `leanfran.toml` controls scanning through `[embed.ruby]`. The compiler builds the workspace in `.leanfran/ruby/workspace`.
- `langs/Ruby/LeanRubyTest/` supplies the native oracle. See `langs/Ruby/test/`, `langs/Ruby/samples/` and `maint/Ruby/` for consumers and comparisons.

## Conventions

Emit one file per module with `Leanfran.Header.text` on the first line and the frozen string directive on the second. Resolve relative imports from the final generated code location. Keep Lean block source maps in Unicode code points and Lean string positions in UTF-8 bytes.

Preserve the ownership of each Lean argument. Copy and validate Ruby inputs before reusing exclusive internal buffers. Keep shared constants persistent and returned values immutable. Keep byte buffers binary. Use the same public descriptors for validation, JSON, schema export and test inputs.

Prism must scan and translate without executing the application. Track helper dependencies and isolate each method so an unsupported method leaves unrelated proofs intact. The model is the Lean translation of the Ruby method. Let the shared checker judge each obligation. Keep the original Lean body available for random comparisons and range fallback after replacement.

## Testing

From the repository root, run these checks.

```sh
nix build .#leanfran
python3 maint/check-skills.py result/bin/leanfran
make check BACKENDS=Ruby
```

The primary shell (`nix develop .#ruby`) uses Ruby 3.4 and runs RuboCop. The secondary shell (`nix develop .#ruby40`) runs `check-secondary` with Ruby 4.0. Both compare generated programs with Lean's C backend, check stack depth and complexity, exercise IO and JSON boundaries, validate schemas and run the samples. The verification suite checks operation semantics, contracts, proof isolation, replacement, freshness and seeded failures.

After changing runtime externs, run `nix develop .#ruby -c make -C langs/Ruby gen-externs`. Update the generator version in `langs/Ruby/LeanRuby/Generate.lean` and `GENERATOR_VERSION` in `langs/Ruby/lib/leanfran/version.rb` together when generated code changes between releases.

## Publishing

From the repository root, build the gem in a temporary directory and save it under `langs/Ruby/`.

```sh
nix develop .#ruby -c make -C langs/Ruby gem
```

The build stages the library, README and root license together. It treats warnings as errors and checks the gem metadata and contents, including the Lean operation model.

`make check BACKENDS=Ruby` also installs the gem locally in a fresh `GEM_HOME` on Ruby 3.4 and 4.0. The test copies the source of verified-clamp into a separate directory and runs sync, check and status without `LEANFRAN_RUBY_LIB`. It then runs the generated code and the model test.

For RubyGems OIDC trusted publishing, register `conao3/lean-leanfran`, workflow `publish.yml` and GitHub environment `rubygems` for the gem. Use a pending trusted publisher before the first release. Grant the publish job `id-token: write` and use `rubygems/configure-rubygems-credentials` for short-lived credentials. Check the tag against the gem version and query RubyGems before upload. Skip an existing version and stop on lookup errors. Only the release workflow should start publication.
