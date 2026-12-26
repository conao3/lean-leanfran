# Emacs Lisp

Generate a lexical-binding file for GNU Emacs 27 or later with bignum support.
The file contains the reachable Lean functions and their conversions. It uses only built-in Elisp.

## Generate and load

In a Lake package containing a module named `Example`, build the module and select its public definitions.

```sh
lake build Example
lake env leanfran --lang elisp module generate --module-name Example --output-file example.el
emacs -Q --batch --eval '(setq byte-compile-error-on-warn t)' -f batch-byte-compile example.el
emacs -Q --batch -l ./example.elc --eval '(princ (example-total (list 1 2 3)))'
```

The [sample](../langs/Elisp/samples/Example.lean) prints `6` for this call.
Use `--roots Example.total` to select a single function. Without explicit roots the summary lists
definitions skipped for unsupported signatures. Explicitly selecting such a definition fails generation.

For project generation use [leanfran.toml](../langs/Elisp/leanfran.toml) and run `leanfran generate`.
The output name defaults to the module name in kebab case with an `.el` extension.
Public function names start with the module name followed by the Lean name in kebab case.
The file ends with `(provide 'example)`, so `(require 'example)` loads it from `load-path`
when the file has the default name.
The generator removes the leading Lean namespace specified by `--namespace` (by default the module)
before adding the module prefix. For example, `Example.move` becomes `example-move`.

## Types

| Lean | Elisp |
| --- | --- |
| `Nat`, `Int` | Native integers of arbitrary precision. A negative `Nat` argument signals an error. |
| `Bool` | `nil` for false and `t` for true. Inputs follow Elisp truth conventions. |
| `String` | Emacs string. Length counts characters. |
| `List α` | Proper list of converted elements. The empty list is `nil`. |
| Structure | Property list with kebab-case field names, such as `(:x 4 :visible t :label "A")`. |
| Inductive | Property list with a constructor keyword at `:tag` and positional fields at `:_0`, `:_1` and so on. |

```elisp
(example-move '(:x 4 :visible t :label "A") -2)
;; => (:x 2 :visible nil :label "A!")
(example-score '(:tag :fork :_0 (:tag :leaf :_0 8) :_1 (:tag :empty)))
;; => 8
```

## Externs

Declare a pure host function with an `elisp:` symbol. Use an ASCII letter followed by letters,
digits, hyphens, underscores or plus signs. The bridge converts arguments and the return value
using the same table. Load the host definition before invoking a function that calls it.

```lean
@[extern "elisp:example-adjust"]
opaque adjust : Bool → List Int → List Int
```

```elisp
(defun example-adjust (enabled xs)
  (if enabled (mapcar #'1+ xs) xs))
```

## Limits

Public functions require concrete, pure signatures. Indexed families, proof fields, IO and
higher-order public values are unsupported. Generation fails for reachable externs without a
mapping. Self tail calls use a loop. Other recursion and nested closures use the Emacs stack,
which `max-lisp-eval-depth` limits.

Emacs signals `overflow-error` for an integer of more than `integer-width` bits (65536 by default).
Bind the variable to a larger value around a call that needs wider integers.

```elisp
(let ((integer-width 200000))
  (example-power 100000))
```
