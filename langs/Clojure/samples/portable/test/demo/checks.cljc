(ns demo.checks
  (:require
    [demo.portable :as portable]
    [leanfran.typed :as typed]))


(defn wrong
  [n]
  (if (zero? n) 0 n))


(typed/verify wrong {:sig [[Nat] Nat] :refines portable/twice})


(defn positive
  [n]
  (inc n))


(typed/verify positive {:sig [[Nat] Nat] :ensures {larger (> % n)}})


(defn -main
  [& _]
  (portable/-main)
  (assert (:pass? (typed/check #'positive)))
  (let [failure (typed/check #'wrong {:seed 42})]
    (assert (false? (:pass? failure)))
    (assert (= [1] (get-in failure [:counterexample :args])))))


#?(:cljs (set! *main-cli-fn* -main))
