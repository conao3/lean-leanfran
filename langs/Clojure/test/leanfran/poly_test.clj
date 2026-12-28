(ns leanfran.poly-test
  "Polymorphic functions, several arities, and rest arguments."
  (:require
    [clojure.test :as t]
    [leanfran.core :as lean]
    [leanfran.typed :as lt]
    [leanfran.types :as types]))


(lt/defn ^{:at [{α String}]} member?
  [(implicit α Type) (inst (BEq α)) x α xs (List α)]
  Bool
  (if-let [y (first xs)]
    (or (= x y) (member? x (rest xs)))
    false))


(lt/defn clamp
  ([x Int] Int (clamp x 0 100))
  ([x Int lo Int hi Int] Int (max lo (min hi x))))


(lt/defn total
  [base Int & more (List Int)]
  Int
  (reduce + base more))


(lt/defn uses-member
  [xs (List String)]
  Bool
  (member? "a" xs))


(lean/deflean proofs
              (clojure member? clamp total uses-member)

              (theorem member-nil [(implicit α Type) (inst (BEq α)) (inst (Clj.Truthy α)) (inst (Clj.NonNil α)) (inst (Clj.Same α)) x α] (= (member? x []) false)
                       (by (simp [member?])))

              (theorem clamp-default [x Int] (= (clamp.arity1 x) (clamp.arity3 x 0 100))
                       (by (simp [clamp.arity1])))

              (theorem total-nil [b Int] (= (total b []) b)
                       (by (simp [total Clj.reduce_eq]))))


(lean/deflean generic
              (def first-or
                [(implicit α Type) xs (List α) d α] α
                (.getD (.head? xs) d))

              (export first-or {:at {α Int}})
              (export first-or {:at {α String} :as first-or-string}))


(t/deftest calls-run-as-clojure
  (t/is (true? (member? 2 [1 2 3])))
  (t/is (= 100 (clamp 300)))
  (t/is (= 6 (total 1 2 3)))
  (t/is (= 1 (total 1)))
  (t/is (true? (uses-member ["b" "a"]))))


(t/deftest checks-per-arity-and-instantiation
  (t/is (:pass? (lt/check-translation #'member? {:seed 2})))
  (t/is (:pass? (lt/check-translation #'member? {:seed 2 :at '{α String}})))
  (t/is (:pass? (lt/check-translation #'clamp {:seed 2})))
  (t/is (:pass? (lt/check-translation #'total {:seed 2})))
  (t/is (:pass? (lt/check-translation #'uses-member {:seed 2}))))


(t/deftest every-arity-is-tested
  (let [{:keys [compared out-of-domain reached]} (lt/check-translation #'clamp {:num-tests 200 :seed 2 :sometimes {:any (constantly true)}})]
    (t/is (= [400 0 {:any 400}] [compared out-of-domain reached])))
  (with-redefs [clamp (fn
                        ([x] (+ Long/MAX_VALUE 1 (abs x)))
                        ([x lo hi] (max lo (min hi x))))]
    (t/is (= {:pass? false :verdict :unknown :reason :all-out-of-domain :arity 1 :num-tests 200 :seed 2
              :compared 0 :out-of-domain 200
              :message "leanfran.poly-test/clamp (arity 1): 0 of 200 inputs stayed within Long range (seed 2)"}
             (lt/check-translation #'clamp {:num-tests 200 :seed 2}))))
  (let [r (lt/check-translation #'clamp {:num-tests 200 :seed 2 :sometimes {:default (fn [& xs] (= 2 (count xs)))}})]
    (t/is (= [:unreached-sometimes 3 200 {:default 0}] ((juxt :reason :arity :compared :reached) r)))
    (t/is (= "leanfran.poly-test/clamp (arity 3) [default]: sometimes predicate was not reached in 200 inputs (seed 2)"
             (:message r)))))


(t/deftest exported-instances
  (t/is (= 1 (first-or-int [1 2] 0)))
  (t/is (= 0 (first-or-int [] 0)))
  (t/is (= "x" (first-or-string [] "x"))))


(t/deftest schemas-per-arity
  (t/is (= [:function [:=> [:cat 'integer?] 'integer?] [:=> [:cat 'integer? 'integer? 'integer?] 'integer?]]
           (types/fn-schema #'clamp)))
  (t/is (= [:=> [:cat 'integer? [:* 'integer?]] 'integer?] (types/fn-schema #'total)))
  (t/is (= [:=> [:cat :any [:and 'seq? [:sequential :any]]] :boolean] (types/fn-schema #'member?)))
  (let [cfg (get-in (types/kondo-config [(the-ns 'leanfran.poly-test)])
                    [:linters :type-mismatch :namespaces 'leanfran.poly-test])]
    (t/is (= #{1 3} (set (keys (:arities (get cfg 'clamp))))))
    (t/is (= 1 (get-in cfg ['total :arities :varargs :min-arity])))))
