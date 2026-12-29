# Ruby

Compile a Lean block to Ruby and call it like a module. The generated code uses the leanfran gem at runtime. Lean and Lake are build tools.

## Install

Use Ruby 3.4 or later, Lean 4.37.1 and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Match the gem version to `leanfran --version`. For a published version, add this to your Gemfile and run `bundle install`.

```ruby
gem "leanfran", "0.33.0"
```

Run both the compiler and Ruby under `bundle exec` when using Bundler. For a direct install, use the gem command.

```sh
gem install leanfran -v 0.33.0
```

To run from a source checkout, run these commands from the leanfran checkout before entering your project.

```sh
lake build leanfran
export PATH="$PWD/.lake/build/bin:$PATH"
export LEANFRAN_RUBY_LIB="$PWD/langs/Ruby/lib"
export RUBYLIB="$LEANFRAN_RUBY_LIB${RUBYLIB:+:$RUBYLIB}"
```

## Quick start

In an empty directory, create the project file `leanfran.toml`.

```toml
[embed.ruby]
```

Save this as `main.rb`.

```ruby
require 'leanfran'

RangeCheck = Leanfran.lean('range_check', <<~'LEAN')
  def inside (x lo hi : Int) : Bool := lo ≤ x && x ≤ hi
  theorem lower (lo hi : Int) (h : lo ≤ hi) : inside lo lo hi = true := by
    simp [inside, h]
LEAN

raise unless RangeCheck.inside(2, 2, 5)
raise if RangeCheck.inside(6, 2, 5)
```

Run the compiler before loading the file.

```sh
leanfran --lang ruby sync
ruby main.rb
leanfran --lang ruby check --require proved
```

Ruby exits silently when both checks pass. The compiler builds a Lake workspace in `.leanfran/ruby/workspace` and writes `_lean/range_check.rb` beside `main.rb`.

Try the [samples](../langs/Ruby/samples/) for embedded range checks, pricing with JSON input, a tail-recursive sum and a verified clamp.

## Lean blocks

Use `Leanfran.lean` or `::Leanfran.lean` with a literal snake_case name unique in its directory. Write the source as a single-quoted string or single-quoted heredoc. Prism scans UTF-8 Ruby files without running them. The call loads the generated module and returns it. Bind it to a constant for later calls.

A block named `rates` in `lib/tax.rb` defines the Lean module `LeanRubyEmbed.lib.rates`. Another block can start with `import LeanRubyEmbed.lib.rates`. Use Lean namespaces to keep declarations distinct. Keep specifications in blocks that can compile before model translation. Blocks that import `LeanRubyModels` build afterwards.

Missing output or a changed block raises `Leanfran::StaleError` on load. Run `sync` again. In development, `LEANFRAN_AUTO_SYNC=1` permits the loader to run the compiler specified by `LEANFRAN_CLI` (default `leanfran`). The loader checks the block hash. Use `status` to check the whole project.

## Types

- Pass Ruby integers for `Int`, `Nat`, fixed-width integers and `Fin n`. The boundary checks their ranges. Pass `true` or `false` for `Bool`, a Ruby float for `Float` and `Float32`, and valid UTF-8 strings for `String` and single-scalar `Char`.
- Use immutable `Leanfran::Bytes` for `ByteArray`, Ruby arrays for lists and arrays, and two-element arrays for pairs. The runtime copies inputs and freezes returned collections.
- Use `Leanfran::UNIT`, `Leanfran::Option::NONE`, `Leanfran::Option::Some.new(x)`, `Leanfran::Except::Ok.new(x)` and `Leanfran::Except::Err.new(e)`. Explicit constructors preserve nested options.
- Construct generated records and variants with keyword arguments. Deciders check subtypes and proof fields. Rescue `Leanfran::ValidationError` and inspect `path` for the failing argument or field.
- Call `IO` and `BaseIO` functions directly, omitting the world token. They run immediately and return the payload. A Lean `IO` error raises `Leanfran::IOError`.

### JSON and JSON Schema

In the [pricing sample](../langs/Ruby/samples/pricing), run `leanfran generate` and use the generated class.

```ruby
require_relative 'generated/pricing'

line = Example::Pricing::LineItem
item = line.from_json('{"cents":125,"quantity":3}')
puts item.to_json
puts line.json_schema('draft-2020-12')
```

Choose `draft-2020-12` for Draft 2020-12, `draft-07` for Draft 7 or `openapi-3.0` for OpenAPI 3.0. Schemas describe numeric and length bounds. Keep runtime validation for predicates the schema cannot express.

JSON uses Base64 for bytes, `null` for unit, `{}` for none and `{"value":null}` for some unit. Even an option field must be present. Duplicate keys, missing or extra fields and invalid values raise a validation error with a path starting at `$`.

## Generated code

Lean docstrings appear as Ruby comments immediately above the public class and method registrations. Each line starts with `#`.

Each module produces one Ruby file. The runtime uses loops for self tail calls and a trampoline for mutual tail calls. It can reuse exclusive buffers internally. Non-tail calls still consume stack space.

Keep `_lean/` out of Rails autoloading. For example, put `Rails.autoloaders.main.ignore(Rails.root.join("app/models/_lean"))` in an initializer for blocks in `app/models`. Exclude each generated directory from its Zeitwerk loader before setup. Let `Leanfran.lean` load these files because their constants depend on the block ID.

## Commands

- `leanfran --lang ruby sync` builds the blocks and updates the generated files and `leanfran.manifest.json`.
- `leanfran --lang ruby check` also checks theorems and model obligations and writes `leanfran.lock`.
- `leanfran --lang ruby status --require proved` checks freshness and the saved proof states without Lean or Lake.
- `leanfran generate` compiles standalone Lake modules from the project file.

Commit the generated files, manifest, lock, proofs and `.leanfran/.gitignore`. Leave the workspace out of Git.

## Configuration

Limit the scan to project directories with `paths` (default `["."]`). For example, in a library with a `lib` directory, use the following settings.

```toml
[embed.ruby]
paths = ["lib"]

[check]
require = "proved"
```

The scanner skips symlinks, vendor directories and generated blocks. The compiler launches `ruby` on PATH and checks the gem version. Set `LEANFRAN_RUBY_LIB` to add a local library directory to that process. For standalone modules, see the [generate guide](generate-guide.md#names-and-files) for `path`, `as` and `bind`.

## Verifying functions

### Marking a function

In a fresh project with `[embed.ruby]`, save this as `main.rb`.

```ruby
require 'leanfran'

module Pricing
  extend ::Leanfran::Verify

  FACTS = ::Leanfran.lean('facts', <<~'LEAN')
    namespace facts
    @[noinline] def clamp (x lo hi : Int) : Int :=
      if x < lo then lo else if x > hi then hi else x
    def twice (x : Int) : Int := clamp x 0 100 + clamp x 0 100
    end facts
  LEAN

  def self.clamp(x, lo, hi)
    x < lo ? lo : (x > hi ? hi : x)
  end

  model :clamp, refines: 'facts.clamp', params: { x: :int, lo: :int, hi: :int }, returns: :int
end
```

Declare a public singleton method on the owner that extends `Leanfran::Verify`. List the parameters in order. Use symbols such as `:int`, `:nat`, `:uint8`, `:bool`, `:string` and `:char`. Compose types with arrays such as `[:option, :int]` or `[:list, :string]`. Use Lean names for `refines:`, an optional Boolean precondition such as `requires: 'facts.ordered'` and ordered postconditions such as `ensures: { bounded: 'facts.bounded' }`. Define those predicates in Lean first. A precondition takes the arguments. Each postcondition also takes the result last. You can use postconditions alone.

### Obligations and proof status

Run `leanfran --lang ruby check` to see the model (the Lean translation of the method) and each obligation. Save this proof as `lean/Proofs/Pricing.lean`.

```lean
import LeanRubyModels

open LeanRubyModel.Pricing

theorem LeanRubyModel.Pricing.clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp [clamp, facts.clamp]
  rfl
```

Use `leanfran --lang ruby check --require proved` as the proof gate. It requires proofs for block theorems and method obligations. Missing proofs, `sorry`, extra axioms and `unextracted` models fail the gate. Unsupported helpers affect their callers. Independent methods can still pass.

A proved unconditional refinement with at least one argument can replace calls to the spec via `@[csimp]`. The signature must match exactly. Coercions, function arguments, IO, BaseIO and types needing proof deciders cannot be replaced. Load the Ruby owner before invoking generated callers. The bridge calls the owner's own public method and validates its result. Out-of-range arguments fall back to the original Lean body.

Edits leave existing generated calls in place. Run `sync` to drop stale replacements after changing a method, helper or proof. Run `check` again to enable newly proved replacements. See [verified-clamp](../langs/Ruby/samples/verified-clamp) for the saved lock and generated code.

### Random tests

After `sync`, run this from the project root.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 ruby -r ./main.rb -e 'abort unless Pricing.check_model(:clamp)'
```

With no models to check, the tester returns `false`. The tester runs Ruby code, including methods that cannot be translated. Use only trusted projects. It tries boundary values and defaults to 200 accepted cases per method with seed 1. Failed preconditions discard inputs, up to 100 times the requested count. Tests compare the result with the original Lean body even after replacement, then check postconditions in order. Shrinking preserves the failing label, reason and initial run number.

## Limits

Use pure methods with fixed positional arguments, Boolean conditions and supported operations such as integer arithmetic, comparisons and ternaries. Ruby integer division rounds down. A fallible model must succeed on the specified domain. Dynamic dispatch, refinements, splats and default arguments can prevent translation. The proof covers the model under its declared types and preconditions. It assumes the runtime, translator and generated code preserve those semantics. Avoid monkey-patching verified methods.

The generator skips unsupported public signatures such as higher-order arguments and undecidable proof fields. A reachable unknown extern is a generation error.
