(ns leanfran.refused-test
  "Functions that have no model, since the one that Lean would make of them returns
  other values than Clojure, and functions next to them that have one."
  (:require
    [clojure.java.io :as io]
    [clojure.java.shell :as sh]
    [clojure.string :as str]
    [clojure.test :as t]
    [leanfran.translate :as translate]))


(def ^:private types-source
  "(ns app.types (:require [leanfran.core :refer [deflean]]))

(deflean types {:imports [\"Clj\"]}
  \"structure Account where
  owner : String
  balance : Nat
deriving BEq

structure Loose where
  x : Int
  y : Int

instance : BEq Loose := ⟨fun a b => a.x == b.x⟩

structure Filled where
  a : Int
  b : Int := 7
deriving DecidableEq

structure Base where
  id : Nat

structure Derived extends Base where
  extra : Nat

structure Point where
  x : Float
  y : Float
deriving DecidableEq

structure Camel where
  ownerName : Int
  age : Int
deriving DecidableEq

inductive Suit where
  | hearts | spades
deriving DecidableEq

inductive Shape where
  | unit
  | circle (r : Int)
deriving DecidableEq

inductive Tagged where
  | none
  | one (tag : Int)
deriving DecidableEq

inductive Tree where
  | leaf
  | node (l r : Tree)
deriving DecidableEq

inductive Indexed : Nat → Type where
  | zero : Indexed 0
deriving DecidableEq

def Flag := Bool
def Suit.best : Suit := .spades
def Account.total (a : Account) : Nat := a.balance + 1
def Account.twice (a : Account) : Nat := a.balance * 2
instance : Coe Suit Int := ⟨fun _ => 5⟩
instance : Coe Bool Int := ⟨fun b => if b then 1 else 0⟩
instance : OfNat Int 77 := ⟨78⟩
def yes (n : Nat) : Bool := n == n
def addK (x : Nat) (k : Nat := 10) : Nat := x + k
def ten (k : Nat := 10) : Nat := k
def uses (a : Loose) (_ : Filled) (_ : Point) (_ : Tree) (_ : Indexed 0) (_ : Camel) (_ : Derived) : Int := a.x
instance : Clj.Arith UInt8 where
  add := (· + ·); mul := (· * ·); inc x := x + 1; lt a b := a < b; le a b := a <= b; numEq a b := a == b
  zero? x := x == 0; pos? x := x != 0; neg? _ := false\")
")


(def ^:private head
  "(ns app.core
  (:require [app.later :as later] [app.types :as types :refer [suit-best account-twice add-k ten]] [app.unchecked :as unchecked] [clojure.set] [clojure.string :as str]
            [leanfran.typed :as lt]))

(defmacro local-macro [x] (if (contains? &env 'a) `(+ ~x 1) `(+ ~x 2)))
(defmacro late-macro [x] (let [y (gensym \"y\")] `(let [~y ~x z# ~y] (inc z#))))
(lt/defn total [acc Int & more (List Int)] Int (reduce + acc more))
(lt/defn choose [a Int b Int] Int (- a b))
(lt/defn ^:dynamic *shift* [a Int] Int (+ a 1))
(lt/defn ^{:inline (fn [a] `(- ~a))} inlined [a Int] Int a)
(lt/defn replaced [a Int] Int a)
(alter-var-root #'replaced (constantly (fn [_] 0)))
(lt/defn swapped2 [_a Int] Int 0)
(lt/defn swapped [a Int] Int a)
(alter-var-root #'swapped (constantly swapped2))
(lt/defn some-first [(implicit α Type) xs (List α)] Bool (if-some [_x (first xs)] true false))
(lt/defn equal [(implicit α Type) (inst (BEq α)) x α y α] Bool (= x y))
(lt/defn below [n Nat] (List Nat) (range n))
(lt/defn length [xs (List Nat)] Nat (count (rest xs)))
(lt/defn constant [] Int 7)
")


(def ^:private later-source
  "(ns app.later (:require [leanfran.typed :as lt]))
(lt/defn before [a Int b Int] Int (max a b))
(ns-unmap *ns* 'max)
(lt/defn max [a Int _b Int] Int a)
")


(def ^:private unchecked-source
  "(ns app.unchecked (:require [leanfran.typed :as lt]))
(set! *unchecked-math* true)
(lt/defn wraps [a Int] Int (+ a 1))
")


(def ^:private no-proof "cannot prove that this call of a Clojure function does not throw")


(def ^:private refused
  "Functions without a model: name, parameters, result, body, and why."
  [["quot-vars" "a Int b Int" "Int" "(quot a b)" no-proof]
   ["quot-minus" "a Int" "Int" "(quot a -1)" no-proof]
   ["rem-vars" "a Int b Int" "Int" "(rem a b)" no-proof]
   ["mod-nats" "a Nat b Nat" "Nat" "(mod a b)" no-proof]
   ["nth-any" "xs (List Int) i Nat" "Int" "(nth xs i)" no-proof]
   ["nth-default" "xs (Array Int) i Nat" "Int" "(nth xs i 9)" no-proof]
   ["assoc-any" "v (Array Int) i Nat" "(Array Int)" "(assoc v i 9)" no-proof]
   ["update-any" "v (Array Int) i Nat" "(Array Int)" "(update v i inc)" no-proof]
   ["subvec-any" "v (Array Int) a Nat b Nat" "(Array Int)" "(subvec v a b)" no-proof]
   ["drop-any" "n Nat xs (Array Int)" "(List Int)" "(drop n xs)" no-proof]
   ["split-any" "n Nat xs (List Int)" "(Prod (List Int) (List Int))" "(split-at n xs)" no-proof]
   ["nthrest-zero" "xs (Array Int)" "(List Int)" "(nthrest xs 0)" no-proof]
   ["nthnext-any" "xs (List Int) n Nat" "(Option (List Int))" "(nthnext xs n)" no-proof]
   ["partition-zero" "xs (List Int)" "Nat" "(count (partition 0 xs))" no-proof]
   ["partition-all-any" "xs (List Int) n Nat" "Nat" "(count (partition-all n xs))" no-proof]
   ["reduce-any" "xs (List Int)" "Int" "(reduce max xs)" no-proof]
   ["reduce-into" "xs (List (Array Int))" "(Array Int)" "(reduce into xs)" no-proof]
   ["apply-max" "xs (List Int)" "Int" "(apply max xs)" no-proof]
   ["unused-throw" "xs (List Int)" "Int" "(let [_x (nth xs 5)] 1)" no-proof]
   ["div-ints" "_x Float" "Float" "(/ 1 2)" "/ takes a number and floating-point literals that are not zero"]
   ["div-vars" "a Float b Float" "Float" "(/ a b)" "/ takes a number and floating-point literals that are not zero"]
   ["div-zero" "a Float" "Float" "(/ a 0.0)" "/ takes a number and floating-point literals that are not zero"]
   ["reciprocal" "a Float" "Float" "(/ a)" "/ takes a number and floating-point literals that are not zero"]
   ["eq-float" "a Float b Float" "Bool" "(= a b)" "Clj.Same Float"]
   ["eq-floats" "a (Array Float) b (Array Float)" "Bool" "(= a b)" "Clj.Same \\(Array Float\\)"]
   ["eq-point" "a Point b Point" "Bool" "(= a b)" "compares values of the type Point: = of two ##NaN"]
   ["equal-point" "a Point b Point" "Bool" "(equal a b)" "compares values of the type Point: = of two ##NaN"]
   ["set-points" "a (List Point)" "Nat" "(count (set a))" "compares values of the type Point: = of two ##NaN"]
   ["distinct-floats" "a (List Float)" "Nat" "(count (distinct a))" "Clj.Same Float"]
   ["eq-zero" "a Float" "Bool" "(= a 0)" "Clj.Same Float"]
   ["eq-loose" "a Loose b Loose" "Bool" "(= a b)" "Clj.Same Loose"]
   ["frequencies-loose" "a (List Loose)" "Nat" "(count (frequencies a))" "Clj.Same Loose"]
   ["eq-indexed" "a (Indexed 0) b (Indexed 0)" "Bool" "(= a b)" "Unknown identifier `Indexed`"]
   ["int-as-double" "_x Int" "Float" "0" "takes the integer 0 as a value of the type Float"]
   ["sum-as-double" "_x Int" "Float" "(+ 1 2)" "takes the integer 1 as a value of the type Float"]
   ["sum-of-doubles" "xs (List Float)" "Float" "(reduce + xs)" "takes the integer 0 as a value of the type Float"]
   ["apply-doubles" "xs (List Float)" "Float" "(apply + xs)" "takes the integer 0 as a value of the type Float"]
   ["max-float" "a Float b Float" "Float" "(max a b)" "Clj.Integral Float"]
   ["min-float" "a Float b Float" "Float" "(min a b)" "Clj.Integral Float"]
   ["quot-float" "a Float b Float" "Float" "(quot a b)" "Clj.Integral Float"]
   ["mod-float" "a Float b Float" "Float" "(mod a b)" "Clj.Integral Float"]
   ["even-float" "a Float" "Bool" "(even? a)" "Clj.Integral Float"]
   ["same-strings" "a String b String" "Bool" "(== a b)" "Clj.Arith String"]
   ["plus-string" "a String" "String" "(+ a)" "Clj.Arith String"]
   ["max-key-strings" "a String b String" "String" "(max-key identity a b)" "Clj.Arith String"]
   ["reduce-str-ints" "xs (List Int)" "String" "(reduce str xs)" "Clj.Seqable"]
   ["first-nil" "xs (List (Option Int))" "Bool" "(nil? (first xs))" "Clojure does not tell its two kinds of nil"]
   ["last-nil" "xs (List (Option Int))" "Bool" "(if-some [_x (last xs)] true false)" "Clojure does not tell its two kinds of nil"]
   ["element-nil" "xs (Array (Option Int))" "Bool" "(let [[a] xs] (nil? a))" "Clojure does not tell its two kinds of nil"]
   ["get-nil" "m (Map Int (Option Int)) k Int" "Bool" "(nil? (get m k))" "Clojure does not tell its two kinds of nil"]
   ["generic-nil" "xs (List (Option Int))" "Bool" "(some-first xs)" "can be nil or false, as one that cannot"]
   ["nested-option" "x (Option (Option Int))" "Bool" "(nil? x)" "Clojure does not tell its two kinds of nil"]
   ["flag" "x Flag" "Int" "(if x 1 2)" "Unknown identifier `Flag`"]
   ["unit-nil" "x Unit" "Bool" "(nil? x)" "can be nil or false, as one that cannot"]
   ["unit-test" "x Unit" "Int" "(if x 1 2)" "can be nil or false, as one that cannot"]
   ["field-function" "a Account" "Nat" "(:total a)" "takes total of a value of the type Account, which has no such field"]
   ["field-called" "a Account" "Nat" "(+ (account-twice a) (:twice a))" "takes twice of a value of the type Account, which has no such field"]
   ["field-list" "xs (List Int)" "Nat" "(:length xs)" "takes a value of the type List Int as a map"]
   ["field-pair" "p (Prod Int Int)" "Int" "(:fst p)" "takes a value of the type Int × Int as a map"]
   ["assoc-pair" "p (Prod Int Int)" "(Prod Int Int)" "(assoc p :fst 5)" "takes a value of the type Int × Int as a map"]
   ["field-map" "m (Map Int Int)" "Nat" "(count (:entries m))" "takes a value of the type Map Int Int as a map"]
   ["field-parent" "d Derived" "Nat" "(:id d)" "takes a value of the type Derived as a map"]
   ["keyword-best" "s Suit" "Bool" "(= s :best)" "takes the keyword best as a value of the type Suit"]
   ["case-best" "s Suit" "Int" "(case s :best 1 2)" "takes the keyword best as a value of the type Suit"]
   ["case-double" "a Float" "Int" "(case a 0.0 1 1.5 2 3)" "case takes constants of one kind"]
   ["keyword-none" "x (Option Int)" "Bool" "(= x :none)" "takes a keyword as a value of the type Int"]
   ["keyword-nil" "xs (List Int)" "Bool" "(= xs :nil)" "takes a keyword as a value of the type List Int"]
   ["keyword-sum" "s Shape" "Bool" "(= s :unit)" "takes a keyword as a value of the type Shape"]
   ["case-sum" "s Shape" "Int" "(case s :unit 1 2)" "takes a keyword as a value of the type Shape"]
   ["keyword-qualified" "s Suit" "Bool" "(= s :app/hearts)" "keywords in kebab-case without a namespace"]
   ["keyword-camel" "c Camel" "Int" "(:ownerName c)" "keywords in kebab-case without a namespace"]
   ["tag-field" "x Tagged" "Tagged" "x" "Unknown identifier `Tagged`"]
   ["default-field" "a Int" "Filled" "{:a a}" "makes a value of the type Filled without its field b"]
   ["coerced-suit" "s Suit" "Int" "(+ s 1)" "Application type mismatch"]
   ["coerced-bool" "b Bool _s Suit" "Int" "(+ b 1)" "Application type mismatch"]
   ["other-literal" "x Int _s Suit" "Int" "(+ x 77)" "uses the instance"]
   ["other-arithmetic" "x UInt8 _s Suit" "UInt8" "(+ x 1)" "uses the instance"]
   ["wide-literal" "x UInt8" "Bool" "(= x 300)" "takes the integer 300 as a value of the type UInt8"]
   ["wide-fin" "_x Int" "(Fin 5)" "7" "takes the integer 7 as a value of the type Fin 5"]
   ["default-argument" "x Nat" "Nat" "(add-k x)" "the function from Lean takes 2 arguments"]
   ["default-value" "x Nat" "Nat" "(let [t ten] (+ x t))" "which has default arguments, as a value"]
   ["constant-value" "s Suit" "Bool" "(= s suit-best)" "a value of a block is a function without parameters in Clojure"]
   ["typed-constant" "x Int" "Bool" "(= x constant)" "a function as a value has one arity, of fixed parameters"]
   ["variadic-value" "xss (List (List Int))" "Int" "(reduce total 0 xss)" "a function as a value has one arity, of fixed parameters"]
   ["curried" "xs (List Int)" "Int" "(reduce (fn [a] (fn [b] (+ a b))) 0 xs)" "has a function whose result is a function"]
   ["too-few" "x Int" "Int" "(let [_g ((fn [a b] (+ a b)) x)] 5)" "calls a function with too few arguments"]
   ["twice-called" "x Int" "Int" "(let [f (fn [a b] (+ a b))] ((f x) x))" "cannot translate the call"]
   ["list-of-functions" "xs (List Int)" "Nat" "(count (map (fn [a b] (+ a b)) xs))" "has a value of the type Int → Int"]
   ["rest-test" "& xs (List Int)" "Int" "(if xs 1 2)" "can be nil or false, as one that cannot"]
   ["rest-value" "& xs (List Int)" "(List Int)" "xs" "Type mismatch"]
   ["rest-argument" "& xs (List Int)" "Bool" "(some-first xs)" "Application type mismatch"]
   ["count-range" "n Nat" "Nat" "(count (range n))" "counts a list that can be longer"]
   ["count-concat" "xs (List Int) ys (List Int)" "Nat" "(count (filter pos? (concat xs ys)))" "counts a list that can be longer"]
   ["count-mapcat" "xs (List Int)" "Nat" "(count (mapcat (fn [_x] xs) xs))" "counts a list that can be longer"]
   ["count-result" "n Nat" "Nat" "(let [xs (below n)] (count xs))" "counts a list that can be longer"]
   ["count-argument" "n Nat" "Nat" "(length (range n))" "counts a list that can be longer"]
   ["count-elements" "ns (List Nat)" "(List Nat)" "(map count (map (fn [n] (range n)) ns))" "counts a list that can be longer"]
   ["count-doubled" "xs (List Int) n Nat" "Nat" "(count (reduce (fn [acc _i] (concat acc acc)) xs (range n)))" "counts a list that can be longer"]
   ["count-loop" "n Nat" "Nat" "(lt/loop ^{:termination-by (- 6 i)} [xs (List Nat) (range n) i Nat 0] (if (< i 5) (recur xs (inc i)) (count xs)))"
    "counts a list that can be longer"]
   ["count-local" "n Nat" "Nat" "(let [f (fn [xs] (length xs))] (f (range n)))" "counts a list that can be longer"]
   ["equal-keys" "a Int b Int" "Nat" "(count {a 1 b 2})" "a map literal with equal keys throws"]
   ["equal-elements" "a Int b Int" "Nat" "(count #{a b})" "a set literal with equal elements throws"]
   ["when-let-forms" "x (Option Int)" "(Option Int)" "(when-let [y x] y (inc y))" "with several body forms discards all but the last"]
   ["when-some-forms" "x (Option Int)" "(Option Int)" "(when-some [y x] y (inc y))" "with several body forms discards all but the last"]
   ["loop-forms" "_n Nat" "Nat" "(lt/loop [i Nat 0] i 7)" "a loop body with several forms"]
   ["letfn-forms" "n Nat" "Nat" "(lt/letfn [(g [x Nat] Nat x)] (g n) 7)" "a letfn body with several forms"]
   ["later-function" "n Int" "Int" "(let [g (fn [x] (+ x 100))] (lt/letfn [(f [x Int] Int (g x)) (g [y Int] Int (+ y 1))] (f n)))"
    "a letfn function may call itself and the ones before it"]
   ["other-keys" "a Int m Account" "Int" "(let [{:strs [a]} m] a)" "map destructuring takes :keys, :or and :as, not :strs"]
   ["qualified-keys" "m Account" "Nat" "(let [{:keys [app/balance]} m] balance)" "keywords in kebab-case without a namespace"]
   ["hint-long" "^long x Float" "Float" "(+ x 1.0)" "the type hint \\^long converts numbers"]
   ["hint-in-let" "x Float" "Float" "(let [^long y x] (+ y y))" "the type hint \\^long converts numbers"]
   ["wrapping" "a Int" "Int" "(unchecked/wraps a)" "unchecked-math\\* makes Long arithmetic wrap"]
   ["dynamic" "a Int" "Int" "(*shift* a)" "a dynamic var can be bound to another function"]
   ["inline" "a Int" "Int" "(inlined a)" ":inline replaces the calls of the function"]
   ["other-function" "a Int" "Int" "(replaced a)" "its var holds another function"]
   ["other-typed-function" "a Int" "Int" "(swapped a)" "its var holds another function"]
   ["local-dependent" "a Int" "Int" "(local-macro a)" "the macro depends on the locals of the compiler"]
   ["special-form" "a Int" "Int" "(let [throw (fn [_x] 5)] (throw a))" "cannot translate the call"]
   ["later-var" "a Int b Int" "Int" "(later/before a b)" "max was clojure.core/max when the function was defined, and is app.later/max now"]])


(def ^:private accepted
  "Functions with a model that agrees with Clojure at the arguments: name,
  parameters, result, body, and arguments."
  [["quot-literal" "a Int" "Int" "(quot a 2)" "[-9223372036854775808]"]
   ["quot-tested" "a Int b Int" "Int" "(if (pos? b) (quot a b) 0)" "[-7 2]" "[7 0]" "[-9223372036854775808 1]"]
   ["mod-tested" "a Nat b Nat" "Nat" "(if (zero? b) 0 (mod a b))" "[7 0]" "[7 2]"]
   ["nth-tested" "xs (Array Int) i Nat" "Int" "(if (< i (count xs)) (nth xs i) 0)" "[[1 2] 1]" "[[1 2] 4294967296]"]
   ["sum-loop" "xs (Array Int)" "Int"
    "(lt/loop ^{:termination-by (- (Clj.count xs) i)} [i Nat 0 acc Int 0] (if (< i (count xs)) (recur (inc i) (+ acc (nth xs i))) acc))"
    "[[1 2 3]]" "[[]]"]
   ["max-of" "xs (List Int)" "Int" "(if (seq xs) (reduce max xs) 0)" "[()]" "[(3 9223372036854775808 1)]"]
   ["drop-two" "xs (Array Int)" "(List Int)" "(drop 2 xs)" "[[1 2 3]]" "[[]]"]
   ["tail" "xs (List Int)" "(Option (List Int))" "(let [[_a & more] xs] more)" "[(1 2)]" "[(1)]" "[()]"]
   ["pairs" "xs (List Int)" "(List (List Int))" "(partition 2 xs)" "[(1 2 3)]"]
   ["assoc-first" "v (Array Int)" "(Array Int)" "(assoc v 0 9)" "[[]]" "[[1 2]]"]
   ["get-index" "v (Array Int) i Nat" "(Option Int)" "(get v i)" "[[1 2] 4294967297]" "[[1 2] 18446744073709551616]" "[[1 2] 2]"]
   ["half" "a Float" "Float" "(/ a 2.0)" "[##NaN]" "[-0.0]" "[4.9E-324]"]
   ["plus-one" "a Float" "Float" "(+ a 1)" "[##Inf]" "[9007199254740992.0]"]
   ["from-zero" "a Float" "Float" "(- 0 a)" "[0.0]" "[-0.0]"]
   ["same-number" "a Float b Float" "Bool" "(== a b)" "[##NaN ##NaN]" "[0.0 -0.0]"]
   ["at-least" "a Float" "Bool" "(>= a 0)" "[##NaN]" "[-0.0]"]
   ["case-int" "a Int" "Int" "(case a -1 1 99999999999999999999 2 3)" "[-1]" "[99999999999999999999]" "[0]"]
   ["tiny" "_a Int" "Float" "4.9E-324" "[1]"]
   ["negative-zero" "_a Int" "Float" "-0.0" "[1]"]
   ["negated-zero" "a Float" "Float" "(- (max-key identity -0.0 a))" "[-0.0]" "[1.0]"]
   ["sum-doubles" "xs (List Float)" "Float" "(reduce + 0.0 xs)" "[(-0.0)]" "[()]"]
   ["option-bool" "x (Option Bool)" "Int" "(if x 1 2)" "[nil]" "[false]" "[true]"]
   ["or-first" "xs (List Bool)" "Bool" "(or (first xs) true)" "[(false)]" "[()]" "[(true)]"]
   ["if-first" "xs (List Bool)" "Int" "(if-let [_x (first xs)] 1 2)" "[(false)]" "[(true)]"]
   ["get-default" "m (Map Int (Option Int)) k Int" "(Option Int)" "(get m k (first (list 5)))" "[{1 nil} 1]" "[{1 nil} 2]"]
   ["same-accounts" "a Account b Account" "Bool" "(= a b)" "[{:owner \"x\" :balance 1} {:owner \"x\" :balance 1}]" "[{:owner \"x\" :balance 1} {:owner \"x\" :balance 2}]"]
   ["same-trees" "a Tree b Tree" "Bool" "(= a b)" "[{:tag :leaf} {:tag :leaf}]" "[{:tag :node :l {:tag :leaf} :r {:tag :leaf}} {:tag :leaf}]"]
   ["same-camels" "a Camel b Camel" "Bool" "(= a b)" "[{:owner-name 1 :age 1} {:owner-name 1 :age 2}]"]
   ["all-fields" "a Int" "Filled" "{:a a :b 2}" "[1]"]
   ["optional-suit" "b Bool" "(Option Suit)" "(when b :hearts)" "[true]" "[false]"]
   ["case-suit" "s Suit" "Int" "(case s :hearts 1 :spades 2)" "[:hearts]" "[:spades]"]
   ["last-key" "a Int b Int" "(Map Int Nat)" "(hash-map a 1 b 2)" "[1 1]" "[1 2]"]
   ["either" "a Int b Int" "(Set Int)" "(hash-set a b)" "[1 1]"]
   ["min-of" "a Int b Int" "Int" "(clojure.core/min a b)" "[1 1]" "[-9223372036854775809 9223372036854775808]"]
   ["local-none" "n Int" "(Option Int)" "(let [none (first (list n))] (if (= none none) nil none))" "[1]"]
   ["local-plus" "a Int b Int" "Int" "(let [+ (fn [x y] (- x y))] (+ a b))" "[1 2]"]
   ["local-lean" "_a Int" "Int" "(let [lean (fn [_s] 5)] (lean \"0\"))" "[1]"]
   ["local-camel" "a Int" "Int" "(let [a-b a aB 2] (+ (* 10 a-b) aB))" "[1]"]
   ["local-fresh" "p (Prod Int Int) q (Prod Int Int)" "Int" "(let [d1 p [a b] q [c d] d1] (+ (* 100 c) (- (* 10 b) (* a d))))" "[[1 2] [3 4]]"]
   ["inner-fresh" "p (Prod Int (Prod Int Int))" "Int" "(let [[d1 [d2 d3]] p] (- (* 10 d1) (- d2 d3)))" "[[1 [2 3]]]"]
   ["local-wildcard" "_ Int" "Int" "(+ _ 1)" "[1]"]
   ["local-type" "Int Int" "Int" "(let [Clj Int match Clj] (+ match 1))" "[1]"]
   ["loop-order" "i Nat" "Nat" "(lt/loop [i Nat 1 j Nat (+ i 10)] (+ i j))" "[5]"]
   ["local-function" "n Int" "Int" "(let [total (fn [x] (+ x 1))] (total n))" "[1]"]
   ["call-choose" "a Int b Int" "Int" "(choose a b)" "[1 2]"]
   ["reduce-choose" "xs (List Int)" "Int" "(reduce choose 0 xs)" "[(1 2)]"]
   ["rest-arguments" "a Int & xs (List Int)" "Int" "(let [[b & more] xs] (+ a (or b 10) (count xs) (if more 100 200) (reduce + xs)))" "[1 ()]" "[1 (2)]" "[1 (2 3)]"]
   ["count-filtered" "xs (List Int)" "Nat" "(count (filter pos? (rest xs)))" "[(1 2 -3)]"]
   ["count-vector" "xs (List Int) ys (List Int)" "Nat" "(count (vec (concat xs ys)))" "[(1) (2 3)]"]
   ["count-rows" "xss (List (List Int))" "(List Nat)" "(map count xss)" "[((1) ())]"]
   ["count-bound" "xs (List Int)" "(List Nat)" "(map inc (range (count xs)))" "[(1 2)]"]
   ["loop-over-range" "n Nat" "Nat" "(lt/loop [xs (List Nat) (range n) acc Nat 0] (if-let [x (first xs)] (recur (rest xs) (+ acc x)) acc))" "[5]"]
   ["uses-constant" "a Int" "Int" "(+ a (constant))" "[1]"]
   ["uses-best" "s Suit" "Bool" "(= s (suit-best))" "[:spades]"]
   ["uses-macro" "a Int" "Int" "(late-macro a)" "[1]"]
   ["suits" "_a Int" "(Set Suit)" "#{:hearts :spades}" "[1]"]
   ["vectors" "_a Int" "(Set (Array Int))" "#{[1 2] [3 4]}" "[1]"]
   ["generic-first" "xs (List Int)" "Bool" "(some-first xs)" "[()]" "[(1)]"]
   ["generic-equal" "a Account b Account" "Bool" "(equal a b)" "[{:owner \"x\" :balance 1} {:owner \"x\" :balance 1}]"]
   ["not-all-same" "a Int b Int c Int" "Bool" "(not= a b c)" "[1 1 2]" "[1 1 1]"]
   ["found" "xs (List Int)" "(Option Int)" "(some (fn [x] (if (> x 0) (first (list x)) nil)) xs)" "[(-1 2)]" "[(-1)]"]
   ["big-range" "a Nat b Nat" "(List Nat)" "(range a b)" "[9223372036854775806 9223372036854775809]"]])


(defn- source
  [functions]
  (str head
       (str/join (for [[name parameters result body] functions]
                   (str "(lt/defn " name " {:ensures {ok types/yes}} [" parameters "] " result " " body ")\n")))
       "
(defn -main [& _]
  (doseq [[f & calls] (read-string (slurp \"calls.edn\")) args calls]
    (let [v (ns-resolve 'app.core f)
          args (map #(if (seq? %) (apply list %) %) args)
          real (apply @v (if (= f 'rest-arguments) (apply list* args) args))
          model (try (binding [leanfran.types/*preferred-module-prefix* \"LeanCljEmbed.App.Core.\"]
                       (apply (:model (first (#'lt/model-fns v nil))) args))
                     (catch Exception e e))]
      (when-not (leanfran.types/same? real model) (println f args real model))))
  (shutdown-agents))
"))


(defn- fresh-dir
  [name]
  (let [dir (io/file "test-out" name)]
    (run! io/delete-file (reverse (filter #(.exists ^java.io.File %) (file-seq dir))))
    (.mkdirs dir)
    (.getAbsoluteFile dir)))


(t/deftest functions-whose-models-would-return-other-values-have-none
  (let [dir (fresh-dir "refused")
        write! (fn [path text] (io/make-parents (io/file dir path)) (spit (io/file dir path) text))
        _ (write! "deps.edn" (str "{:paths [\"src\"]\n :deps {org.clojure/clojure {:mvn/version \"1.12.7\"}\n"
                                  "        io.github.conao3/leanfran {:local/root " (pr-str (.getCanonicalPath (io/file "."))) "}}}\n"))
        _ (write! "src/app/types.clj" types-source)
        _ (write! "src/app/unchecked.clj" unchecked-source)
        _ (write! "src/app/later.clj" later-source)
        _ (write! "src/app/core.clj" (source (concat refused accepted)))
        _ (write! "calls.edn" (str "[" (str/join "\n" (for [[name _ _ _ & calls] accepted] (str "[" name " " (str/join " " calls) "]"))) "]"))
        {:keys [exit out err]} (sh/sh (or (System/getenv "LEANFRAN_CLI") "leanfran") "--lang" "clojure" "check" :dir (str dir))
        reason-of (fn [name]
                    (let [file (str "f_" (munge name) ".lean:")
                          lines (str/split-lines err)]
                      (str/join "\n" (concat (filter #(str/includes? % (str "unextracted app.core/" name ": ")) lines)
                                             (take 4 (drop-while #(not (str/includes? % file)) lines))))))]
    (t/is (= 1 exit) err)
    (doseq [[name _ _ _ reason] refused]
      (t/is (str/includes? out (str "app.core/" name " [ok]: unextracted\n")) name)
      (t/is (re-find (re-pattern reason) (reason-of name)) (str name "\n" (reason-of name))))
    (let [{:keys [exit out err]} (sh/sh "clojure" "-M" "-m" "app.core" :dir (str dir))]
      (t/is (zero? exit) err)
      (t/is (= "" out)))))


(t/deftest names-of-functions-are-names-in-lean
  (doseq [nm '[match end a.b +]]
    (t/is (not (#'translate/plain-name? nm)) nm)))
