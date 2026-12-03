(ns leanfran.typed-test
  (:require
    [clojure.test :as t]
    [clojure.test.check.generators :as gen]
    [leanfran.core :as lean]
    [leanfran.malli]
    [leanfran.typed :as lt]
    [leanfran.types :as types]
    [malli.core :as m]))


(lt/defn ^{:termination-by (.length xs)} sum-list
  "Sum of a list."
  [xs (List Int)]
  Int
  (if-let [x (first xs)]
    (+ x (sum-list (rest xs)))
    0))


(lt/defn count-up
  [n Nat]
  Nat
  (lt/loop [i Nat 0 acc Nat 0]
    (if (< i n) (recur (inc i) (+ acc i)) acc)))


(t/deftest defn-runs-as-clojure
  (t/is (= 6 (sum-list '(1 2 3))))
  (t/is (= 10 (count-up 5)))
  (t/is (= "Sum of a list." (:doc (meta #'sum-list)))))


(t/deftest defn-records-the-signature
  (let [sig (:lean/sig (meta #'sum-list))]
    (t/is (= '[xs (List Int)] (:binders (first (:arities sig)))))
    (t/is (= 'Int (:ret (first (:arities sig)))))
    (t/is (= 'leanfran.typed-test (:ns sig)))
    (t/is (= '(.length xs) (:termination-by sig)))
    (t/is (= '(if-let [x (first xs)] (+ x (sum-list (rest xs))) 0) (:body (first (:arities sig))))))
  (t/is (not (contains? (meta #'sum-list) :termination-by))))


(t/deftest defn-rejects-a-malformed-signature
  (t/is (thrown? clojure.lang.Compiler$CompilerException
          (eval '(leanfran.typed/defn bad
                   [x]
                   Int x)))))


(t/deftest generators-follow-the-type
  (types/register-commands! "LeanCljEmbed.Test.Types" '[(structure Account [owner String balance Nat])
                                                        (namespace Cards (inductive Suit hearts spades (deriving Repr)))])
  (let [sample #(gen/sample (types/gen %) 50)]
    (t/is (every? #(and (integer? %) (not (neg? %))) (sample 'Nat)))
    (t/is (some #(instance? clojure.lang.BigInt %) (gen/sample (types/gen 'Nat) 300)))
    (t/is (every? list? (sample '(List Int))))
    (t/is (every? vector? (sample '(Array Bool))))
    (t/is (every? #(or (nil? %) (string? %)) (sample '(Option String))))
    (t/is (every? #(and (vector? %) (= 2 (count %))) (sample '(Prod Nat Char))))
    (t/is (every? #(and (= #{:owner :balance} (set (keys %))) (string? (:owner %))) (sample 'LeanCljEmbed.Test.Types.Account)))
    (t/is (every? #{:hearts :spades} (sample 'LeanCljEmbed.Test.Types.Cards.Suit)))
    (t/is (thrown? clojure.lang.ExceptionInfo (types/gen '(Option (Option Nat)))))
    (t/is (thrown? clojure.lang.ExceptionInfo (types/gen 'Unknown)))))


(t/deftest kebab-matches-the-generated-names
  (t/is (= "owner-name" (types/kebab "ownerName")))
  (t/is (= "http-server" (types/kebab "HTTPServer")))
  (t/is (= "x1-y" (types/kebab "x1Y"))))


(lt/defn clamp
  [lo Int hi Int x Int]
  Int
  (max lo (min hi x)))


(lean/deflean models (clojure clamp))


(lt/defn without-a-model
  [x Int]
  Int
  x)


(t/deftest check-translation-compares-the-function-with-its-model
  (t/is (:pass? (lt/check-translation #'clamp {:seed 1})))
  (with-redefs [clamp (fn [_ _ x] x)]
    (t/is (not (:pass? (lt/check-translation #'clamp {:seed 1})))))
  (t/is (thrown-with-msg? clojure.lang.ExceptionInfo
                          #"^leanfran: the Lean block leanfran\.typed-test/leanfran\.typed is out of date; run 'leanfran --lang clojure sync'$"
          (lt/check-translation #'without-a-model))))


(t/deftest malli-schemas-accept-the-generated-values
  (types/register-commands! "LeanCljEmbed.Test.Types" '[(structure Account [owner String balance Nat])
                                                        (inductive Suit hearts spades)])
  (doseq [t '[Nat Int Bool String Char (List Int) (Array (Option Nat)) (Prod Int Bool) LeanCljEmbed.Test.Types.Account LeanCljEmbed.Test.Types.Suit]
          x (gen/sample (types/gen t) 50)]
    (t/is (m/validate (types/malli-schema t) x) (pr-str t x))
    (t/is (types/valid? t x) (pr-str t x)))
  (t/is (not (m/validate (types/malli-schema 'Nat) -1)))
  (t/is (not (m/validate (types/malli-schema 'String) "a\ud83d")))
  (t/is (m/validate (types/malli-schema 'String) "a\n\ud83d\ude00"))
  (t/is (not (m/validate (types/malli-schema 'Char) (char 0xD83D))))
  (t/is (not (m/validate (types/malli-schema '(List Int)) [1])))
  (t/is (every? #(m/validate (types/malli-schema 'Float) %) [##NaN ##Inf -0.0]))
  (t/is (not (m/validate (types/malli-schema 'LeanCljEmbed.Test.Types.Account) {:owner "a" :balance 1 :extra 2})))
  (t/is (= [:=> [:cat 'integer? 'integer? 'integer?] 'integer?] (types/fn-schema #'clamp))))


(t/deftest kondo-config-has-the-signatures
  (let [cfg (get-in (types/kondo-config [(the-ns 'leanfran.typed-test)])
                    [:linters :type-mismatch :namespaces 'leanfran.typed-test])]
    (t/is (= {:arities {1 {:args [:seq] :ret :int}}} (get cfg 'sum-list)))
    (t/is (= {:arities {3 {:args [:int :int :int] :ret :int}}} (get cfg 'clamp))))
  (t/is (= :nilable/string (types/kondo-type '(Option String)))))


(t/deftest ambiguous-type-names-stop
  (types/register-commands! "LeanCljEmbed.Test.Other" '[(structure Account [id Nat])])
  (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #"ambiguous" (types/gen 'Account))))


(lean/deflean wallet
              (structure Wallet [coins Nat])
              (def richer [w Wallet r Wallet] Bool (== (.coins r) (+ (.coins w) 1))))


(lt/defn add-coin
  {:ensures {richer richer}}
  [w Wallet]
  Wallet
  (update w :coins inc))


(lean/deflean coin-models (clojure add-coin))


(t/deftest check-sees-structures-of-other-blocks
  (t/is (:pass? (lt/check-translation #'add-coin {:seed 1}))))


(lt/defn halve
  [n Nat]
  Nat
  (quot n 2))


(t/deftest malli-instrumentation-follows-the-signature
  (leanfran.malli/instrument! ['leanfran.typed-test])
  (try
    (t/is (= 2 (halve 4)))
    (t/is (thrown? Exception (halve -4)))
    (finally ((requiring-resolve 'malli.instrument/unstrument!)))))


(lt/defcheck add-coin-agrees add-coin {:seed 1})


(t/deftest check-translation-says-how-a-failure-is-reproduced
  (with-redefs [clamp (fn [_ _ x] x)]
    (let [check (fn [opts] (lt/check-translation #'clamp (merge {:num-tests 200 :seed 1} opts)))
          {:keys [message counterexample] :as r} (check {})
          {[lo hi x] :args} counterexample
          run (dec (:num-tests r))]
      (t/is (= 3 (:arity counterexample)))
      (t/is (not= (:clojure counterexample) (:model counterexample)))
      (t/is (= (str "leanfran.typed-test/clamp: mismatch (seed 1, run " run ")\n"
                    "  input: lo=" lo ", hi=" hi ", x=" x "\n"
                    "  expected: " (max lo (min hi x)) ", got: " x)
               message))
      (t/is (= message (:message (check {}))))
      (t/is (= message (:message (check {:num-tests (inc run)}))))
      (t/is (pos? run))
      (t/is (:pass? (check {:num-tests run}))))))


(lt/defn add-greatest
  [n Int]
  Int
  (+ 9223372036854775807 n))


(lean/deflean throwing-models (clojure add-greatest))


(t/deftest an-overflow-is-outside-the-model
  (t/is (:pass? (lt/check-translation #'add-greatest {:seed 1 :gens {'n (gen/return 1)}}))))


(t/deftest another-exception-is-a-mismatch
  (with-redefs [add-greatest (fn [n] (quot 1 n))]
    (t/is (= (str "leanfran.typed-test/add-greatest: mismatch (seed 1, run 0)\n"
                  "  input: n=0\n"
                  "  expected: 9223372036854775807, got: failed: java.lang.ArithmeticException: Divide by zero")
             (:message (lt/check-translation #'add-greatest {:seed 1 :gens {'n (gen/return 0)}}))))))


(t/deftest a-model-that-throws-is-the-model-that-failed
  (with-redefs-fn {#'lt/model-fns (fn [_ _] [{:model (fn [_] (throw (ex-info "no model" {})))}])}
    #(t/is (= (str "leanfran.typed-test/add-greatest: the model failed (seed 1, run 0)\n"
                   "  input: n=-2\n"
                   "  error: clojure.lang.ExceptionInfo: no model {}")
              (:message (lt/check-translation #'add-greatest {:seed 1 :gens {'n (gen/return -2)}}))))))
