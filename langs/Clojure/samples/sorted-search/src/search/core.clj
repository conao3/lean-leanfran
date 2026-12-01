(ns search.core
  "Membership in a sorted list that stops at the first larger element, proved
  equal to `List.contains` for sorted lists."
  (:require
    [leanfran.core :refer [deflean]]
    [leanfran.typed :as lt]))


(deflean spec
  (def member
    [x Int xs (List Int)] Bool
    (.contains xs x))

  (def ascending
    [_x Int xs (List Int)] Bool
    (decide (.Pairwise xs (fn [a b] (<= a b))))))


(lt/defn sorted-member?
  "Whether `x` is in `xs`, assuming `xs` is sorted in ascending order."
  {:refines member :requires ascending}
  [x Int xs (List Int)]
  Bool
  (if-let [y (first xs)]
    (cond
      (= x y) true
      (< x y) false
      :else (sorted-member? x (rest xs)))
    false))
