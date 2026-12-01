# sorted-search

A fast implementation that equals the specification only under an
assumption. `sorted-member?` in [`src/search/core.clj`](src/search/core.clj)
looks for `x` in a list and stops at the first element larger than `x`:

```clojure
(lt/defn sorted-member? {:refines member :requires ascending}
  [x Int xs (List Int)] Bool
  (if-let [y (first xs)]
    (cond
      (= x y) true
      (< x y) false
      :else (sorted-member? x (rest xs)))
    false))
```

The marks `{:refines member :requires ascending}` name two functions of a
`deflean` block: for an `ascending` list, the result is that of `member`, which
is `List.contains`. [`lean/Proofs/Search.lean`](lean/Proofs/Search.lean) proves
it, and `leanfran --lang clojure check` prints
`search.core/sorted-member? [refines]: proved`. The equality needs the
assumption: `(sorted-member? 1 '(2 1))` is `false`, though `1` is in the list.

`search.main` also runs `leanfran.typed/check`, which compares the function with
`member` on sorted lists that the option `:gens` generates, since few random
lists are sorted.

## Run

```
make test    # run search.main and compare with expected.txt
make run
```
