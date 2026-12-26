# Emacs Lisp development

Run `make check BACKENDS=Elisp` with Nix, or `make -C langs/Elisp check` with Lake and
Emacs on PATH. The [guide](elisp-guide.md) describes the public interface.

- `LeanElisp/Cli.lean` collects reachable declarations and handles module and project generation.
- `LeanElisp/Emit.lean` translates Lean IR into lexical Elisp. Tag-only values are integers.
  Allocated constructors use vectors with the tag at slot 0, scalar storage at slot 1 and
  object fields starting at slot 2. The emitter treats objects as shared to preserve aliases.
  A closure copies its captured arguments, because a self tail call assigns to the parameters.
  `primitive` maps the extern symbols of Lean, and `builtin?` replaces a Lean function with an
  Elisp function, such as `Nat.repr` with `number-to-string`.
- `LeanElisp/Marshal.lean` reads compiler layouts and emits conversions for public calls and externs.
  Recursive types register their conversion functions before visiting their fields.

Add cases to `samples/Example.lean`, `Oracle.lean` and `Test.el` in `langs/Elisp`.
The script `maint/Elisp/test.sh` compares interpreted and compiled output with the native
Lean executable, checks the extern bridge and checks rejection of unsupported symbols.
