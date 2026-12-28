(ns demo.portable
  (:require
    [leanfran.core :refer [deflean]]
    [leanfran.json :as json]
    [leanfran.typed :as typed]
    [leanfran.types :as types]
    [malli.core :as m]))


(deflean spec
  (def twice [n Nat] Nat (+ n n))
  (def four-times [n Nat] Nat (twice (twice n))))


(typed/defn double-n
  {:refines twice}
  [n Nat]
  Nat
  (+ n n))


(defn -main
  [& _]
  (let [result (typed/check #'double-n {:seed 42})
        schema (types/fn-schema #'twice)]
    (assert (= {:pass? true :seed 42 :num-tests 200} result))
    (assert (m/validate (second schema) [21]))
    (assert (not (m/validate (second schema) [-1])))
    (let [value {:n #?(:clj 18446744073709551615N :cljs (js/BigInt "18446744073709551615"))}]
      (assert (= value (json/read-str (json/write-str value)))))
    (assert (= "array" (:type (json/json-schema '(Array Nat)))))
    (assert (= 84 (four-times 21)))
    (with-redefs [double-n (constantly 17)]
      (assert (= 17 (twice 1)))
      (assert (= 2 ((leanfran.core/lean-function #'twice) 1))))
    (println "84, 200 checks passed")))


#?(:cljs (set! *main-cli-fn* -main))
