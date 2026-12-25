(ns leanfran.core-test
  (:refer-clojure :exclude [double])
  (:require
    [clojure.java.io :as io]
    [clojure.java.shell]
    [clojure.string :as str]
    [clojure.test :as t]
    [leanfran.core :as lean]
    [leanfran.fixture :as fixture]))


(lean/deflean arith
              (def double
                [n Nat] Nat
                (+ n n))

              (theorem double_eq [n Nat] (= (double n) (* 2 n))
                       (by (unfold double) omega))

              (def is-prime
                [n Nat] Bool
                (&& (>= n 2)
                    (.all (List.range (- n 2)) (fn [i] (!= (% n (+ i 2)) 0)))))

              (structure Account [owner String balance Nat frozen Bool])

              (def deposit
                [a Account amount Nat] Account
                (if (.frozen a) a (with a {:balance (+ (.balance a) amount)})))

              (theorem deposit_frozen [a Account n Nat h (= (.frozen a) true)]
                       (= (deposit a n) a)
                       (by (simp [deposit h])))

              (inductive Suit hearts spades (deriving Repr))

              (def flip
                [s Suit] Suit
                (match s
                  .hearts .spades
                  .spades .hearts))

              (def primes-below
                [n Nat] (List Nat)
                (.filter (List.range n) is-prime)))


(lean/deflean collections
              {:imports ["Std.Data.HashMap"]}
              (def histogram
                [xs (List String)] (List (Prod String Nat))
                (let [m (the (Std.HashMap String Nat)
                             (.foldl xs (fn [m x] (.insert m x (+ (.getD m x 0) 1))) {}))]
                  (.toList (.qsort (.toArray m) (fn [a b] (< (.fst a) (.fst b)))))))

              "def safeDiv (a b : Nat) : Option Nat :=
     if b == 0 then none else some (a / b)")


(t/deftest deflean-defines-functions
  (t/is (= 42 (double 21)))
  (t/is (true? (is-prime 97)))
  (t/is (false? (is-prime 91)))
  (t/is (= '(2 3 5 7 11 13) (primes-below 15)))
  (t/is (= 123456789012345678901234567890N (double 61728394506172839450617283945N))))


(t/deftest deflean-marshals-structures-and-enums
  (t/is (= {:owner "ann" :balance 15 :frozen false}
           (deposit {:owner "ann" :balance 10 :frozen false} 5)))
  (t/is (= {:owner "bob" :balance 10 :frozen true}
           (deposit {:owner "bob" :balance 10 :frozen true} 5)))
  (t/is (= :spades (flip :hearts))))


(t/deftest deflean-rejects-invalid-public-inputs
  (t/is (thrown-with-msg? IllegalArgumentException #"not a natural number" (double -1)))
  (t/is (thrown-with-msg? IllegalArgumentException #"missing field :frozen"
          (deposit {:owner "ann" :balance 10} 5)))
  (t/is (thrown-with-msg? IllegalArgumentException #"expected a string"
          (deposit {:owner 1 :balance 10 :frozen false} 5))))


(t/deftest deflean-mixes-forms-and-lean-source
  (t/is (= [["a" 2] ["b" 1]] (vec (histogram ["b" "a" "a"]))))
  (t/is (= 3 (safe-div 7 2)))
  (t/is (nil? (safe-div 7 0))))


(t/deftest a-block-without-generated-code-stops-the-compilation
  (doseq [form '[(leanfran.core/deflean arith (def double [n Nat] Nat (* 2 n)))
                 (leanfran.core/deflean not-in-a-file (def k [] Nat 1))]]
    (let [e (try
              (binding [*ns* (the-ns 'leanfran.core-test)] (eval form))
              nil
              (catch clojure.lang.Compiler$CompilerException e (ex-cause e)))]
      (t/is (= (str "leanfran: the Lean block leanfran.core-test/" (second form)
                    " is out of date; run 'leanfran --lang clojure sync'")
               (ex-message e))))))


(t/deftest module-names-are-lean-module-names
  (t/is (= "LeanCljEmbed.Demo.WordCount.Arith" (lean/module-name 'demo.word-count 'arith)))
  (t/is (= "LeanCljEmbed.Check.SortedMemberQMARK" (lean/module-name 'check 'sorted-member?))))


(t/deftest module-names-keep-inner-capitals
  (t/is (= "LeanCljEmbed.My.FooBarNs.CacheB" (lean/module-name 'my.FooBar-ns 'cacheB))))


(lean/deflean shared-types
              (structure Point [x Int y Int]))


(lean/deflean uses-shared {:uses [shared-types]}
              (def norm1
                [p Point] Int
                (+ (.x p) (.y p))))


(t/deftest blocks-share-definitions-through-use
  (t/is (= 7 (norm1 {:x 3 :y 4})))
  (t/is (= "LeanCljEmbed.Leanfran.CoreTest.UsesShared.norm1" (:lean/name (meta #'norm1))))
  (t/is (= "LeanCljEmbed.Leanfran.CoreTest.UsesShared" (:lean/module (meta #'norm1)))))


(defn- leanfran
  [& args]
  (apply clojure.java.shell/sh (or (System/getenv "LEANFRAN_CLI") "leanfran") args))


(t/deftest the-library-and-the-compiler-have-the-same-generator-version
  (t/is (= (str lean/generator-version "\n") (:out (leanfran "--lang" "clojure" "--generator-version")))))


(t/deftest the-library-and-the-compiler-have-the-same-lean-version
  (t/is (str/ends-with? (:out (leanfran "--lang" "clojure" "--version")) (str " (Lean " lean/lean-version ")\n"))))


(t/deftest the-cli-generates-a-lake-project
  (let [out (io/file fixture/out "project")
        lean-dir (io/file out "lean")]
    (.mkdirs lean-dir)
    (doseq [file ["Roman.lean" "lake-manifest.json" "lakefile.toml" "lean-toolchain"]]
      (io/copy (io/file "samples/roman-numerals/lean" file) (io/file lean-dir file)))
    (spit (io/file out "leanfran.toml")
          (str "[[generate]]\nlang = \"clojure\"\nlake-dir = \"lean\"\n"
               "output-dir = \".\"\npath = \"gen\"\nmodules = [\"Roman\"]\n"))
    (let [{:keys [exit err]} (leanfran "generate" "--dir" (str out))]
      (t/is (zero? exit) err))
    (t/is (= (str ";; Code generated by leanfran --lang clojure (generator " lean/generator-version ") from Roman. DO NOT EDIT.")
             (first (str/split-lines (slurp (str out "/gen/roman.clj"))))))
    (load-file (str out "/gen/roman.clj"))
    (t/is (= "MCMXCIV" ((resolve 'gen.roman/to-roman) 1994)))))


(t/deftest unknown-options-are-rejected
  (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #"unknown deflean option :use; the options are :imports, :uses, :opens and :tag-key"
          (lean/options *ns* 'b '{:use [shared-types]} []))))


(t/deftest a-sorry-that-runs-stops
  (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #"executed 'sorry'"
          ((requiring-resolve 'leanfran.runtime/lean_sorry) 0))))


(t/deftest mix-hash
  (let [mix-hash (requiring-resolve 'leanfran.runtime/lean_uint64_mix_hash)]
    (t/is (= (unchecked-long 16582581243253999004N) (mix-hash 1 2)))
    (t/is (= 7213471192989788654 (mix-hash -1 (inc Long/MIN_VALUE))))))
