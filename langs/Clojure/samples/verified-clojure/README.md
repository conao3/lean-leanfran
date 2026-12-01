# verified-clojure

Clojure functions proved correct in Lean. The functions are written with
`leanfran.typed/defn`, which keeps a Lean signature on an ordinary Clojure
function. Its verification marks name the Lean functions that specify it, and
`leanfran --lang clojure check` judges the proofs in `lean/Proofs/`:

```
verified.sort/sort-ints [ascending]: proved
verified.sum/sum-to-fast [refines]: proved
```

## A closed form that refines a specification

[`src/verified/sum.clj`](src/verified/sum.clj) defines `sum-to` in Lean as the
recursive sum `0 + 1 + ... + n`, and `sum-to-fast` in Clojure as
`n (n + 1) / 2`:

```clojure
(lt/defn sum-to-fast {:refines sum-to} [n Nat] Nat
  (quot (* n (inc n)) 2))
```

[`lean/Proofs/Sum.lean`](lean/Proofs/Sum.lean) proves
`sumToFast.proof.refines`: the two are equal on every `n`. The generated code of
`sum-to`, and of the Lean function `average` that calls it, then calls
`sum-to-fast`: `(sum-to 1000000)` does not recurse a million times.

## Insertion sort

[`src/verified/sort.clj`](src/verified/sort.clj) sorts in Clojure:

```clojure
(lt/defn insert-sorted [x Int xs (List Int)] (List Int)
  (if-let [y (first xs)]
    (if (<= x y)
      (cons x xs)
      (cons y (insert-sorted x (rest xs))))
    (list x)))

(lt/defn sort-ints {:ensures {ascending ascending}} [xs (Array Int)] (List Int)
  (reduce (fn [acc x] (insert-sorted x acc)) () xs))
```

`(clojure sort-ints)` in the `deflean` block `proofs` gives the block the Lean
models of these functions, and the block proves about them:

| Theorem | Statement |
|---|---|
| `insert-sorted-nil`, `insert-sorted-cons` | the equations of `insert-sorted` on `[]` and `y :: t` |
| `mem-insert-sorted` | the elements of `(insert-sorted x xs)` are `x` and those of `xs` |
| `insert-sorted-sorted` | `insert-sorted` keeps a sorted list sorted |
| `sort-ints-sorted` | `sort-ints` returns a sorted list |

[`lean/Proofs/Sort.lean`](lean/Proofs/Sort.lean) proves
`sortInts.proof.ascending` with `sort-ints-sorted`.

## Run

```
make test    # run verified.main and compare with expected.txt
make run
```

`verified.main` also runs `leanfran.typed/check`, which compares each function
with its specifications on generated inputs, and
`leanfran.typed/check-translation`, which compares it with its Lean model.
