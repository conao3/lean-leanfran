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
  (let [result (typed/check #'positive {:sometimes {:zero (fn [n _] (zero? n)) :large (fn [_ result] (< 10 result))}})]
    (assert (:pass? result))
    (assert (every? pos? (vals (:reached result)))))
  (assert (= [:negative] (:unreached (typed/check #'positive {:sometimes {:negative (fn [n _] (neg? n))}}))))
  (let [failure (typed/check #'wrong {:seed 42})]
    (assert (false? (:pass? failure)))
    (assert (= [1] (get-in failure [:counterexample :args])))))


#?(:cljs (set! *main-cli-fn* -main))
