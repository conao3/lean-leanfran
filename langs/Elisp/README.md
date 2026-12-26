# Emacs Lisp

## Install

Use Emacs 27 or later with bignum support and the Lean toolchain selected by the repository.
The generated file has no runtime dependency outside Emacs.

## First Lean module

From the repository root, compile the sample and call a Lean function.

```sh
lake build leanfran
cd langs/Elisp
../../.lake/build/bin/leanfran generate
emacs -Q --batch -l .lake/generated/example.el --eval '(princ (example-square 12))'
```

The call prints `144`. Run `make check` in this directory to compare both source and bytecode with Lean.

## Next steps

See the [Emacs Lisp guide](https://github.com/conao3/lean-leanfran/blob/master/docs/elisp-guide.md)
for the data representations and extern syntax.
