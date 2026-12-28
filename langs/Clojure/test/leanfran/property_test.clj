(ns leanfran.property-test
  "`leanfran.typed/check`, and the values that shrinking tries."
  (:require
    [clojure.string :as str]
    [clojure.test :as t]
    [clojure.test.check.generators :as gen]
    [leanfran.core :as lean]
    [leanfran.property :as property]
    [leanfran.typed :as lt]
    [leanfran.types :as types]))


(lean/deflean specs
              "def succ (x : Int) : Int := x + 1
               def even (x : Int) : Bool := x % 2 == 0
               def never (_ : Int) : Bool := false
               def odd (b : Bool) : Bool := !b
               def A.atLeast (x r : Int) : Bool := x ≤ r
               def above (x r : Int) : Bool := x < r
               def panics (x : Int) : Int := if x > 5 then panic! \"big\" else x
               def fussy (x : Int) : Bool := if x > 5 then panic! \"big\" else true
               def total (xs : List Int) : Int := xs.foldl (· + ·) 0
               def ends (a : Int) (xs : List Int) : Int := a + xs.length
               def same (s : String) : String := s
               def characters (s : String) : Nat := s.length
               def minus (x : Float) : Float := -x
               def notBelow (a b : Float) : Bool := !(a < b)
               def unchanged (x : Int) : Int := x
               def word (x : UInt64) : UInt64 := x
               def size (xs : List String) : Nat := xs.length
               def differ (a b : String) : Bool := a != b"
              (structure Account [owner String balance Nat])
              (def credit [a Account n Nat] Account (with a {:balance (+ (.balance a) n)})))


(lt/defn half-wrong
  {:refines succ :requires even}
  [x Int]
  Int
  (if (> x 100) x (inc x)))


(lt/defn two-wrong
  {:requires even :ensures {above above at_least a-at-least}}
  [x Int]
  Int
  (if (> x 100) (dec x) (inc x)))


(lt/defn ordered-labels
  {:ensures [z_last above a_first above]}
  [x Int]
  Int
  x)


(lt/defn next-int
  {:refines succ :requires even}
  [x Int]
  Int
  (inc x))


(lt/defn greater-int
  {:ensures {above above}}
  [x Int]
  Int
  (inc x))


(lt/defn only-requires
  {:requires even}
  [x Int]
  Int
  x)


(lt/defn never-runs
  {:refines succ :requires never}
  [x Int]
  Int
  x)


(lt/defn negated
  {:refines odd}
  [b Bool]
  Bool
  (not b))


(lt/defn spec-panics
  {:refines panics}
  [x Int]
  Int
  x)


(lt/defn requires-panics
  {:refines panics :requires fussy}
  [x Int]
  Int
  x)


(lt/defn total-of
  {:refines total}
  [xs (List Int)]
  Int
  (reduce (fn [acc x] (+ acc x)) 0 (take 3 xs)))


(lt/defn rest-args
  {:refines ends}
  [a Int & xs (List Int)]
  Int
  (+ a (count xs)))


(lt/defn capped
  {:refines credit}
  [a Account n Nat]
  Account
  (assoc a :balance (min 100 (+ (:balance a) n))))


(lt/defn spoiled
  {:refines same}
  [s String]
  String
  (if (< (count s) 4) s ""))


(lt/defn units
  {:refines characters}
  [s String]
  Nat
  (count s))


(lt/defn subtracted
  {:refines minus}
  [x Float]
  Float
  (- 0.0 x))


(lt/defn at-least
  {:refines not-below}
  [a Float b Float]
  Bool
  (>= a b))


(lt/defn bounded
  {:refines unchanged}
  [x Int]
  Int
  (min x 2147483647))


(lt/defn wrapped
  {:refines word}
  [x UInt64]
  UInt64
  (if (= x 18446744073709551615) 0 x))


(lt/defn different
  {:refines size}
  [xs (List String)]
  Nat
  (count (distinct xs)))


(lt/defn unequal
  {:refines differ}
  [a String _b String]
  Bool
  (not= a a))


(lt/defn counted-up
  "The marks of the name."
  {:added "1.0"}
  [x Int]
  Int
  (inc x))


(defn- with-env
  [vars f]
  (with-redefs [property/env (fn [name] (get vars name (System/getenv name)))] (f)))


(def ^:private unset
  {"LEANFRAN_RUNS" nil "LEANFRAN_SEED" nil})


(defn- message
  ([v] (message v {}))
  ([v opts] (:message (with-env unset #(lt/check v opts)))))


(defn- failure
  "The lines of the message of a failure with the run left out, which is checked
  to be a number, for both of two runs."
  [v]
  (let [text (message v)
        [_ head run lines] (re-matches #"(?s)(.*), run ([0-9]+)\)\n(.*)" text)]
    (t/is (= text (message v)))
    (t/is (some? run) text)
    (into [head] (map str/trim) (str/split-lines (str lines)))))


(t/deftest failures-name-the-label-the-seed-and-the-smallest-input
  (t/is (= ["leanfran.property-test/half-wrong [refines]: mismatch (seed 1" "input: x=102" "expected: 103, got: 102"]
           (failure #'half-wrong)))
  (t/is (= ["leanfran.property-test/two-wrong [above]: above does not hold (seed 1" "input: x=102" "result: 101"]
           (failure #'two-wrong)))
  (t/is (= ["leanfran.property-test/ordered-labels [z_last]: above does not hold (seed 1" "input: x=0" "result: 0"]
           (failure #'ordered-labels)))
  (t/is (= ["leanfran.property-test/total-of [refines]: mismatch (seed 1" "input: xs=(0 0 0 -1)" "expected: -1, got: 0"]
           (failure #'total-of)))
  (t/is (= ["leanfran.property-test/capped [refines]: mismatch (seed 1" "input: a={:owner \"\", :balance 34}, n=67"
            "expected: {:owner \"\", :balance 101}, got: {:owner \"\", :balance 100}"]
           (failure #'capped)))
  (t/is (= ["leanfran.property-test/spoiled [refines]: mismatch (seed 1" "input: s=\"aaaa\"" "expected: \"aaaa\", got: \"\""]
           (failure #'spoiled)))
  (t/is (= ["leanfran.property-test/units [refines]: mismatch (seed 1" "input: s=\"😀\"" "expected: 1, got: 2"]
           (failure #'units))))


(t/deftest values-on-the-bounds-of-the-types
  (t/is (= ["leanfran.property-test/subtracted [refines]: mismatch (seed 1" "input: x=0.0" "expected: -0.0, got: 0.0"]
           (failure #'subtracted)))
  (t/is (= ["leanfran.property-test/at-least [refines]: mismatch (seed 1" "input: a=##NaN, b=0.0" "expected: true, got: false"]
           (failure #'at-least)))
  (t/is (= ["leanfran.property-test/bounded [refines]: mismatch (seed 1" "input: x=2147483648N" "expected: 2147483648, got: 2147483647"]
           (let [[_ head lines] (re-matches #"(?s)(.*), run [0-9]+\)\n(.*)" (message #'bounded {:big-ints? true}))]
             (into [head] (map str/trim) (str/split-lines lines)))))
  (t/is (= ["leanfran.property-test/wrapped [refines]: mismatch (seed 1" "input: x=18446744073709551615N"
            "expected: 18446744073709551615N, got: 0"]
           (failure #'wrapped)))
  (t/is (= ["leanfran.property-test/different [refines]: mismatch (seed 1" "input: xs=(\"\" \"\")" "expected: 2, got: 1"]
           (failure #'different)))
  (t/is (= ["leanfran.property-test/unequal [refines]: mismatch (seed 1"] (take 1 (failure #'unequal))))
  (let [floats (gen/sample (types/gen 'Float) 3000)]
    (t/is (some #(Double/isNaN %) floats))
    (t/is (every? (fn [x] (some #(types/same? x %) floats)) [-0.0 0.0 ##Inf ##-Inf])))
  (doseq [x [Long/MIN_VALUE Long/MAX_VALUE 9223372036854775808N 9007199254740993 4294967296]]
    (t/is (some #{x} (gen/sample (types/gen 'Int) 5000)))))


(t/deftest values-that-stand-for-one-lean-value
  (t/is (types/same? ##NaN ##NaN))
  (t/is (not (types/same? 0.0 -0.0)))
  (t/is (types/same? ['(##NaN) {1 ##NaN} #{2.0}] ['(##NaN) {1 ##NaN} #{2.0}]))
  (t/is (not (types/same? {1 0.0} {1 -0.0})))
  (t/is (not (types/same? '(1 2) '(1))))
  (t/is (types/same? nil nil))
  (t/is (types/same? {:a 1} {:a 1N})))


(t/deftest strings-are-of-characters-of-one-and-of-two-units
  (let [strings (gen/sample (types/gen 'String) 200)
        chars (gen/sample (types/gen 'Char) 200)]
    (t/is (every? #(types/valid? 'String %) strings))
    (t/is (every? #(types/valid? 'Char %) chars))
    (t/is (some #(not= (count %) (.codePointCount ^String % 0 (count %))) strings))
    (t/is (some #(< 0x7F (int %)) chars)))
  (t/is (not (types/valid? 'String "\ud83d")))
  (t/is (not (types/valid? 'Char (char 0xD83D)))))


(t/deftest a-function-that-throws-fails
  (let [error "failed: java.lang.ArithmeticException: Divide by zero"
        throws (fn [x] (if (> x 100) (quot x 0) (inc x)))]
    (with-redefs [next-int throws greater-int throws only-requires throws]
      (t/is (= ["leanfran.property-test/next-int [refines]: mismatch (seed 1" "input: x=102" (str "expected: 103, got: " error)]
               (failure #'next-int)))
      (t/is (= ["leanfran.property-test/greater-int [above]: above does not hold (seed 1" "input: x=101" (str "result: " error)]
               (failure #'greater-int)))
      (t/is (= ["leanfran.property-test/only-requires: the function failed (seed 1" "input: x=102"
                "error: java.lang.ArithmeticException: Divide by zero"]
               (failure #'only-requires))))
    (with-redefs [negated (fn [_] (assert false))]
      (t/is (= "expected: true, got: failed: java.lang.AssertionError: Assert failed: false" (last (failure #'negated)))))
    (with-redefs [half-wrong (fn [x] (map inc x))]
      (t/is (str/starts-with? (last (failure #'half-wrong)) "expected: 1, got: failed: java.lang.IllegalArgumentException: ")))))


(t/deftest a-result-of-another-type-fails
  (with-redefs [half-wrong (fn [x] (str x))]
    (t/is (= "expected: 1, got: \"0\"" (last (failure #'half-wrong)))))
  (with-redefs [ordered-labels (fn [_] :none)]
    (t/is (= "result: :none" (last (failure #'ordered-labels))))))


(t/deftest a-spec-that-panics-is-the-spec-that-failed
  (t/is (= ["leanfran.property-test/spec-panics [refines]: the spec failed (seed 1" "input: x=6" "error: panic: big"]
           (failure #'spec-panics)))
  (t/is (= "leanfran.property-test/requires-panics [requires]: the spec failed (seed 1" (first (failure #'requires-panics)))))


(t/deftest the-runs-are-the-inputs-that-satisfy-requires
  (let [calls (atom [])]
    (with-redefs [half-wrong (fn [x] (swap! calls conj x) (inc x))]
      (t/is (= {:pass? true :num-tests 200 :seed 1} (with-env unset #(lt/check #'half-wrong))))
      (t/is (= 200 (count @calls)))
      (t/is (every? even? @calls))))
  (let [calls (atom 0)]
    (with-redefs [negated (fn [b] (swap! calls inc) (not b))]
      (t/is (:pass? (with-env unset #(lt/check #'negated))))
      (t/is (= 200 @calls))))
  (t/is (= "leanfran.property-test/never-runs: only 0 of 200 inputs satisfied requires (seed 1)" (message #'never-runs)))
  (let [run (parse-long (second (re-find #"run ([0-9]+)" (message #'half-wrong))))]
    (t/is (pos? run))
    (t/is (= (message #'half-wrong) (message #'half-wrong {:num-tests (inc run)})))
    (t/is (:pass? (with-env unset #(lt/check #'half-wrong {:num-tests run}))))))


(t/deftest sometimes-predicates-are-reached
  (let [check (fn [v sometimes] (with-env unset #(lt/check v {:sometimes sometimes})))]
    (t/is (= {:pass? true :num-tests 200 :seed 1} (check #'next-int {})))
    (let [{:keys [reached] :as r} (check #'next-int {:even (fn [x _] (even? x)) :large (fn [x y] (< 100 x y))})]
      (t/is (= {:pass? true :num-tests 200 :seed 1 :reached reached} r))
      (t/is (= 200 (:even reached)))
      (t/is (< 0 (:large reached) 200)))
    (t/is (= {:pass? false :num-tests 200 :seed 1 :verdict :unknown :reason :unreached-sometimes
              :unreached [:odd "same"] :reached {:odd 0 :even 200 "same" 0}
              :message "leanfran.property-test/next-int [odd]: sometimes predicate was not reached in 200 inputs (seed 1)"}
             (check #'next-int {:odd (fn [x _] (odd? x)) :even (fn [x _] (even? x)) "same" =})))
    (let [r (check #'next-int {:broken (fn [x _] (assert (< x 100)))})]
      (t/is (= [false :unknown :sometimes-failed] ((juxt :pass? :verdict :reason) r)))
      (t/is (re-find #"^leanfran\.property-test/next-int \[broken\]: the sometimes predicate failed \(seed 1, run [0-9]+\)\n  input: x=[0-9]+\n  error: java\.lang\.AssertionError: "
                     (:message r))))
    (t/is (= (message #'half-wrong) (:message (check #'half-wrong {:never (constantly false)}))))))


(t/deftest check-calls-a-function-with-its-rest-arguments
  (t/is (:pass? (lt/check #'rest-args))))


(t/deftest generators-of-parameters
  (t/is (= ["leanfran.property-test/half-wrong [refines]: mismatch (seed 1, run 0)" "  input: x=200" "  expected: 201, got: 200"]
           (str/split-lines (message #'half-wrong {:gens {'x (gen/return 200)}})))))


(t/deftest check-takes-the-runs-and-the-seed-from-the-environment
  (let [check (fn [vars opts]
                (select-keys (with-env (merge unset vars) #(lt/check #'negated opts)) [:num-tests :seed]))]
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


(t/deftest check-needs-marks
  (t/is (= {:added "1.0" :doc "The marks of the name."} (select-keys (meta #'counted-up) [:added :doc])))
  (t/is (= '{:refines succ :requires even :ensures []} (:marks (:lean/sig (meta #'half-wrong)))))
  (t/is (not (contains? (meta #'half-wrong) :refines)))
  (let [marked (fn [marks & args]
                 (binding [*ns* (the-ns 'leanfran.property-test)]
                   (try
                     (lt/check (eval (list* 'leanfran.typed/defn 'marked marks args)))
                     (catch clojure.lang.ExceptionInfo e (ex-message e))
                     (finally (ns-unmap 'leanfran.property-test 'marked)))))]
    (t/is (= (str "leanfran: leanfran.property-test/marked: check needs :refines, :requires or :ensures;"
                  " check-translation compares a function with its model")
             (marked {} '[x Int] 'Int 'x)))
    (t/is (= "leanfran: leanfran.property-test/marked: nowhere is not a function of a deflean block" (marked '{:refines nowhere} '[x Int] 'Int 'x)))
    (t/is (= "leanfran: leanfran.property-test/marked: no.such/f is not a function of a deflean block" (marked '{:refines no.such/f} '[x Int] 'Int 'x)))
    (t/is (= "leanfran: leanfran.property-test/marked: inc is not a function of a deflean block" (marked '{:refines inc} '[x Int] 'Int 'x)))
    (t/is (= "leanfran: leanfran.property-test/marked: a function with verification marks has one arity"
             (marked '{:refines succ} '([x Int] Int x) '([x Int y Int] Int x))))
    (t/is (= "leanfran: leanfran.property-test/marked: a function with verification marks has no type parameters"
             (marked '{:refines succ} '[(implicit α Type) x α] 'α 'x)))
    (t/is (= "leanfran: leanfran.property-test/marked: the ensures label 'refines' is reserved"
             (marked '{:ensures {refines succ}} '[x Int] 'Int 'x)))))


(t/deftest smaller-values
  (t/is (= [0 5 8 9] (take 4 (types/smaller 'Int 10))))
  (t/is (= [0 -3 -5 -4 -2 -1] (types/smaller 'Int -6)))
  (t/is (= [0] (types/smaller 'Nat 1)))
  (t/is (empty? (types/smaller 'Nat 0)))
  (t/is (every? #(< Long/MIN_VALUE % 1) (types/smaller 'Int Long/MIN_VALUE)))
  (t/is (= [false] (types/smaller 'Bool true)))
  (t/is (= ["" "b" "a" "aa"] (distinct (types/smaller 'String "ab"))))
  (t/is (= ["" "a"] (distinct (types/smaller 'String "😀"))))
  (t/is (= ["" "a" "😀"] (distinct (types/smaller 'String "\ud801\udc00"))))
  (t/is (= [[] [2] [1] [0 2] [1 0] [1 1]] (types/smaller '(Array Nat) [1 2])))
  (t/is (every? list? (types/smaller '(List Nat) '(1 2))))
  (t/is (= [nil 0] (types/smaller '(Option Nat) 1)))
  (t/is (= [[0 true] [1 false]] (types/smaller '(Prod Nat Bool) [1 true])))
  (t/is (= [{} {"a" 0}] (types/smaller '(Map String Nat) {"a" 1})))
  (t/is (= [#{}] (types/smaller '(Set Nat) #{1})))
  (t/is (= [0.0 1.0] (types/smaller 'Float 1.5)))
  (t/is (= [0.0] (types/smaller 'Float 0.25)))
  (types/register-commands! "LeanCljEmbed.Test.Smaller" '[(inductive Hue red green blue)
                                                          (inductive Form point (disc [size Nat]))])
  (t/is (= [:red :green] (types/smaller 'LeanCljEmbed.Test.Smaller.Hue :blue)))
  (t/is (= [{:tag :point} {:tag :disc :size 0}] (types/smaller 'LeanCljEmbed.Test.Smaller.Form {:tag :disc :size 1})))
  (t/is (= [{:owner "" :balance 0}] (types/smaller 'LeanCljEmbed.Leanfran.PropertyTest.Specs.Account {:owner "" :balance 1}))))
