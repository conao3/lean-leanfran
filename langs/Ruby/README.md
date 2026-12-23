# Ruby

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for Ruby: compile embedded Lean 4 blocks to Ruby modules, validate boundary types and JSON Schema with `Leanfran::ValidationError#path`, and verify Ruby methods against Lean specifications. Lean and Lake run at build time; generated code uses only the `leanfran` gem at runtime.

## Install

Install the prebuilt `leanfran` compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Use Ruby 3.4 or later, Lean 4.35.0 (`lean` and `lake`) and the [leanfran compiler](https://github.com/conao3/lean-leanfran/blob/master/README.md#get-started). Match the gem version to `leanfran --version`. For a published version, add this to your `Gemfile` and run `bundle install`:

```ruby
gem "leanfran", "0.28.1"
```

Run both the compiler and Ruby under `bundle exec` when using Bundler. For a direct install, use the `gem` command:

```sh
gem install leanfran -v 0.28.1
```

To run from a source checkout, run these commands from the leanfran checkout before entering your project:

```sh
lake build leanfran
export PATH="$PWD/.lake/build/bin:$PATH"
export LEANFRAN_RUBY_LIB="$PWD/langs/Ruby/lib"
export RUBYLIB="$LEANFRAN_RUBY_LIB${RUBYLIB:+:$RUBYLIB}"
```

## First Lean block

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

## Next steps

- Follow the [Ruby guide](https://github.com/conao3/lean-leanfran/blob/master/docs/ruby-guide.md) to validate JSON and generate Ruby from a Lake package.
- In [verified-clamp](https://github.com/conao3/lean-leanfran/tree/master/langs/Ruby/samples/verified-clamp), the compiler translates a Ruby method into a Lean model. Prove its refinement obligation to let generated code call the Ruby method.
- See [Ruby development](https://github.com/conao3/lean-leanfran/blob/master/docs/ruby-development.md) to test the backend.
