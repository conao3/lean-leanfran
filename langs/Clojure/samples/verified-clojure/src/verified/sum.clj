(ns verified.sum
  "The sum 0 + 1 + ... + n: a specification in Lean, and a closed form in Clojure
  that refines it. The code of the specification, and that of the Lean functions
  that call it, calls the closed form."
  (:require
    [leanfran.core :refer [deflean]]
    [leanfran.typed :as lt]))


(deflean spec
  (def sum-to
    [n Nat] Nat
    (match n
      0 0
      (+ k 1) (+ (sum-to k) (+ k 1))))

  (def average
    [n Nat] Nat
    (/ (sum-to n) (+ n 1))))


(lt/defn sum-to-fast
  "0 + 1 + ... + n in closed form."
  {:refines sum-to}
  [n Nat]
  Nat
  (quot (* n (inc n)) 2))
