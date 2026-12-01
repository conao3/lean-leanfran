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


(t/deftest check-compares-the-function-with-its-model
  (t/is (:pass? (lt/check #'clamp {:seed 1})))
  (with-redefs [clamp (fn [_ _ x] x)]
    (t/is (not (:pass? (lt/check #'clamp {:seed 1})))))
  (t/is (thrown-with-msg? clojure.lang.ExceptionInfo
                          #"^leanfran: the Lean block leanfran\.typed-test/leanfran\.typed is out of date; run 'leanfran --lang clojure sync'$"
          (lt/check #'without-a-model))))


(t/deftest malli-schemas-accept-the-generated-values
  (types/register-commands! "LeanCljEmbed.Test.Types" '[(structure Account [owner String balance Nat])
                                                        (inductive Suit hearts spades)])
  (doseq [t '[Nat Int Bool String Char (List Int) (Array (Option Nat)) (Prod Int Bool) LeanCljEmbed.Test.Types.Account LeanCljEmbed.Test.Types.Suit]
          x (gen/sample (types/gen t) 50)]
    (t/is (m/validate (types/malli-schema t) x) (pr-str t x))
    (t/is (types/valid? t x) (pr-str t x)))
  (t/is (not (m/validate (types/malli-schema 'Nat) -1)))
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
              (structure Wallet [coins Nat]))


(lt/defn add-coin
  [w Wallet]
  Wallet
  (update w :coins inc))


(lean/deflean coin-models (clojure add-coin))


(t/deftest check-sees-structures-of-other-blocks
  (t/is (:pass? (lt/check #'add-coin {:seed 1}))))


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


(t/deftest check-reports-a-counterexample
  (with-redefs [clamp (fn [_ _ x] x)]
    (let [r (lt/check #'clamp {:seed 1})]
      (t/is (= 3 (get-in r [:counterexample :arity])))
      (t/is (not= (get-in r [:counterexample :clojure]) (get-in r [:counterexample :model]))))))


(defn- with-env
  [vars f]
  (with-redefs [lt/env (fn [name] (get vars name (System/getenv name)))] (f)))


(t/deftest check-takes-the-runs-and-the-seed-from-the-environment
  (let [unset {"LEANFRAN_RUNS" nil "LEANFRAN_SEED" nil}
        check (fn [vars opts]
                (select-keys (with-env (merge unset vars) #(lt/check #'clamp opts)) [:num-tests :seed]))]
    (t/is (= {:num-tests 200 :seed 1} (check {} {})))
    (t/is (= {:num-tests 200 :seed 1} (check {"LEANFRAN_RUNS" "" "LEANFRAN_SEED" ""} {})))
    (t/is (= {:num-tests 7 :seed 3} (check {"LEANFRAN_RUNS" "7" "LEANFRAN_SEED" "3"} {})))
    (t/is (= {:num-tests 5 :seed 4} (check {"LEANFRAN_RUNS" "7" "LEANFRAN_SEED" "3"} {:num-tests 5 :seed 4})))
    (t/is (= {:num-tests 7 :seed Long/MAX_VALUE} (check {"LEANFRAN_RUNS" "007" "LEANFRAN_SEED" "9223372036854775807"} {})))
    (doseq [[vars opts message] (concat
                                  (for [v ["many" "-1" "+5" " 5" "0" "2147483648"]]
                                    [{"LEANFRAN_RUNS" v} {}
                                     (str "leanfran: LEANFRAN_RUNS must be a decimal number between 1 and 2147483647 (got " (pr-str v) ")")])
                                  (for [v ["x" "-1" "1.5" "9223372036854775808"]]
                                    [{"LEANFRAN_SEED" v} {}
                                     (str "leanfran: LEANFRAN_SEED must be a decimal number between 0 and 9223372036854775807 (got " (pr-str v) ")")])
                                  [[{} {:num-tests 0} "leanfran: :num-tests must be a decimal number between 1 and 2147483647 (got 0)"]
                                   [{} {:seed -1} "leanfran: :seed must be a decimal number between 0 and 9223372036854775807 (got -1)"]])]
      (t/is (thrown-with-msg? clojure.lang.ExceptionInfo (re-pattern (java.util.regex.Pattern/quote message)) (check vars opts))))))


(t/deftest check-says-how-a-failure-is-reproduced
  (with-redefs [clamp (fn [_ _ x] x)]
    (let [unset {"LEANFRAN_RUNS" nil "LEANFRAN_SEED" nil}
          check (fn [vars] (with-env (merge unset vars) #(lt/check #'clamp)))
          {:keys [message counterexample] :as r} (check {})
          {[lo hi x] :args} counterexample
          run (dec (:num-tests r))]
      (t/is (= (str "leanfran.typed-test/clamp: mismatch (seed 1, run " run ")\n"
                    "  input: lo=" lo ", hi=" hi ", x=" x "\n"
                    "  expected: " (max lo (min hi x)) ", got: " x)
               message))
      (t/is (= message (:message (check {}))))
      (t/is (= message (:message (check {"LEANFRAN_RUNS" (str (inc run))}))))
      (t/is (pos? run))
      (t/is (:pass? (check {"LEANFRAN_RUNS" (str run)}))))))


(lt/defn throws-on-zero
  [n Int]
  Int
  (quot 10 n))


(lean/deflean throwing-models (clojure throws-on-zero))


(t/deftest throws-fail-counts-exceptions
  (t/is (:pass? (lt/check #'throws-on-zero {:seed 1})))
  (t/is (not (:pass? (lt/check #'throws-on-zero {:seed 1 :throws :fail :gens {'n (gen/return 0)}})))))


(t/deftest a-call-that-throws-is-shown-in-the-message
  (t/is (= (str "leanfran.typed-test/throws-on-zero: mismatch (seed 1, run 0)\n"
                "  input: n=0\n"
                "  expected: 0, got: failed: java.lang.ArithmeticException: Divide by zero")
           (:message (lt/check #'throws-on-zero {:throws :fail :gens {'n (gen/return 0)}})))))


(t/deftest a-model-that-throws-is-the-spec-that-failed
  (with-redefs-fn {#'lt/model-fns (fn [_ _] [(fn [_] (throw (ex-info "no model" {})))])}
    #(t/is (= (str "leanfran.typed-test/throws-on-zero: the spec failed (seed 1, run 0)\n"
                   "  input: n=2\n"
                   "  error: clojure.lang.ExceptionInfo: no model {}")
              (:message (lt/check #'throws-on-zero {:gens {'n (gen/return 2)}}))))))
