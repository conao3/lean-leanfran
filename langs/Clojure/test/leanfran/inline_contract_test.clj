(ns leanfran.inline-contract-test
  (:require
    [clojure.test :as t]
    [leanfran.translate :as translate]
    [leanfran.typed :as lt]))


(defn destructured
  [[x]]
  x)


(lt/verify destructured
           {:sig [[(Array Int)] (Option Int)]
            :ensures {matches (= x %)}})


(lt/defn identical-bool
  {:ensures {same (= flag %)}}
  [flag Bool]
  Bool
  flag)


(lt/defn not-identical
  {:ensures {same (= flag %)}}
  [flag Bool]
  Bool
  (not flag))


(t/deftest checks-inline-postconditions
  (let [v #'destructured
        m (meta v)
        result (lt/check #'not-identical {:num-tests 20})]
    (t/is (= [["matches" '(= x %)]] (get-in m [:lean/sig :marks :ensures])))
    (t/is (not-any? fn? (tree-seq coll? seq (:lean/sig m))))
    (t/is ((get-in m [:lean/inline-preds "matches"]) [2] 2))
    (t/is (:pass? (lt/check v {:num-tests 20})))
    (t/is (:pass? (lt/check #'identical-bool {:num-tests 20})))
    (t/is (false? (:pass? result)))
    (t/is (re-find #"same" (:message result)))
    (t/is (= 'clojure.core/= (get-in m [:lean/sig :vars '=])))
    (t/is (re-find #"def destructured.inline.matches .* : Bool := \(clj_body"
                   (translate/source (translate/components [v] false))))))


(t/deftest compares-the-inline-predicate-to-lean
  (doseq [v [#'destructured #'identical-bool #'not-identical]]
    (t/is (:pass? (lt/check-translation v {:num-tests 30}))))
  (let [v #'identical-bool
        before (meta v)]
    (try
      (alter-meta! v assoc-in [:lean/inline-preds "same"] (constantly false))
      (let [result (lt/check-translation v {:num-tests 30})]
        (t/is (false? (:pass? result)))
        (t/is (= {:label "same" :clojure false :model true} (get-in result [:counterexample :predicate]))))
      (finally (reset-meta! v before)))))
