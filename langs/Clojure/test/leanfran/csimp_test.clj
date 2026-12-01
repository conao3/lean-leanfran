(ns leanfran.csimp-test
  "The code of a block calls the Clojure functions that prove to refine its
  functions."
  (:require
    [clojure.java.io :as io]
    [clojure.java.shell :as sh]
    [clojure.string :as str]
    [clojure.test :as t]
    [leanfran.runtime :as runtime]))


(def ^:private spec-source
  "(ns app.spec
  (:require [leanfran.core :refer [deflean]]))

(deflean spec {:imports [\"Clj\"]}
  \"def sumTo : Nat → Nat
     | 0 => 0
     | n + 1 => sumTo n + (n + 1)

   theorem two_mul_sumTo (n : Nat) : 2 * sumTo n = n * (n + 1) := by
     induction n with
     | zero => rfl
     | succ n ih => simp only [sumTo, Nat.mul_add, Nat.add_mul] at *; omega

   def twice (n : Nat) : Nat := sumTo n + sumTo n
   def sums (ns : List Nat) : List Nat := ns.map sumTo
   @[noinline] def ten : Nat := 10
   def tenTwice (_ : Unit) : Nat := ten + ten
   @[noinline] def sameChar (c : Char) : Char := c
   def sameChars (cs : List Char) : List Char := cs.map sameChar
   @[noinline] def ends (a : Int) (xs : List Int) : Int := a + xs.length
   @[noinline] def shift (n : Nat) (k : Nat := 3) : Nat := n + k
   @[noinline] def headOr {α : Type} (xs : List α) (d : α) : α := xs.headD d
   @[noinline] def bump (x : Int) : Int := if x < 0 then 0 else x + 1
   @[noinline] def unwrap (x : Option (Option Int)) : Int := (x.getD none).getD 0
   def unwrapBoth (x : Int) : Int := unwrap (some (some x)) + unwrap none
   @[noinline] def addSelf (n : Nat) : Nat := n + n
   @[noinline] def negate (x : Int) : Int := -x
   @[noinline] def sameMap (m : Clj.Map String Nat) : Clj.Map String Nat := m\")

(def at-load (twice 5))
")


(defn- impl-source
  [offset]
  (str "(ns app.impl
  (:require [app.spec :as spec] [leanfran.typed :as lt]))

(lt/defn sum-all {:refines spec/sum-to} [n Nat] Nat (+ (quot (* n (inc n)) 2) " offset "))
(lt/defn ten-fast {:refines spec/ten} [] Nat (+ 10 " offset "))
(lt/defn same-char {:refines spec/same-char} [c Char] Char " (if (zero? offset) "c" "(if true \\z c)") ")
(lt/defn ends-fast {:refines spec/ends} [a Int & xs (List Int)] Int (+ a (count xs) " offset "))
(lt/defn shift-three {:refines spec/shift} [n Nat] Nat (+ n 3 " offset "))
(lt/defn head-or {:refines spec/head-or} [xs (List Int) d Int] Int (+ (or (first xs) d) " offset "))
(lt/defn bump-nat {:refines spec/bump} [n Nat] Int (+ n 1 " offset "))
(lt/defn unwrap-some {:refines spec/unwrap} [x (Option Int)] Int (+ (or x 0) " offset "))
(lt/defn double-int {:refines spec/add-self} [n Nat] Int (+ (* 2 n) " offset "))
(lt/defn negate-some {:refines spec/negate} [x Int] (Option Int) (if true (- 0 x " offset ") nil))
(lt/defn same-map {:refines spec/same-map} [m (Map String Nat)] (Map String Nat) " (if (zero? offset) "m" "(assoc m \"x\" 1)") ")
"))


(def ^:private same-source
  "(ns app.same
  (:require [leanfran.core :refer [deflean]] [leanfran.typed :as lt]))

(deflean spec
  \"@[noinline] def twofold (n : Nat) : Nat := n + n
   def quadruple (n : Nat) : Nat := twofold (twofold n)\")
(def at-load (quadruple 1))
(lt/defn twofold-fast {:refines twofold} [n Nat] Nat (+ (* 2 n) 0))
")


(def ^:private same-after-source
  "(ns app.same-after
  (:require [leanfran.core :refer [deflean]] [leanfran.typed :as lt]))

(lt/defn twofold-fast {:refines twofold} [n Nat] Nat (+ (* 2 n) 0))
(deflean spec
  \"@[noinline] def twofold (n : Nat) : Nat := n + n
   def quadruple (n : Nat) : Nat := twofold (twofold n)\")
")


(def ^:private proofs-source
  (str "import LeanCljModel.App.Impl
import LeanCljModel.App.Same
import LeanCljModel.App.SameAfter

namespace LeanCljModel.App.Impl
open LeanCljEmbed.App.Spec.Spec

theorem sumAll.proof.refines : sumAll.obligation.refines := by
  intro n
  simp only [sumAll, clj_simp]
  have := two_mul_sumTo n
  omega

theorem tenFast.proof.refines : tenFast.obligation.refines := rfl
theorem sameChar.proof.refines : sameChar.obligation.refines := fun _ => rfl
theorem endsFast.proof.refines : endsFast.obligation.refines := by
  intro a xs
  simp [endsFast, ends, clj_simp]
theorem shiftThree.proof.refines : shiftThree.obligation.refines := fun _ => rfl
theorem headOr.proof.refines : headOr.obligation.refines := by
  intro xs d
  cases xs <;> simp [headOr, LeanCljEmbed.App.Spec.Spec.headOr, clj_simp]
theorem bumpNat.proof.refines : bumpNat.obligation.refines := by
  intro n
  simp only [bumpNat, bump, clj_simp]
  split <;> omega
theorem unwrapSome.proof.refines : unwrapSome.obligation.refines := by
  intro x
  cases x <;> simp [unwrapSome, unwrap, clj_simp]
theorem doubleInt.proof.refines : doubleInt.obligation.refines := by
  intro n
  simp only [doubleInt, addSelf, clj_simp]
  omega
theorem negateSome.proof.refines : negateSome.obligation.refines := by
  intro x
  simp [negateSome, negate, clj_simp]
theorem sameMap.proof.refines : sameMap.obligation.refines := fun _ => rfl

end LeanCljModel.App.Impl
"
       (str/join
         (for [ns ["Same" "SameAfter"]]
           (str "
theorem LeanCljModel.App." ns ".twofoldFast.proof.refines : LeanCljModel.App." ns ".twofoldFast.obligation.refines := by
  intro n
  simp only [LeanCljModel.App." ns ".twofoldFast, LeanCljEmbed.App." ns ".Spec.twofold, clj_simp]
  omega
")))))


(defn- fresh-dir
  [name]
  (let [dir (io/file "test-out" name)]
    (run! io/delete-file (reverse (filter #(.exists ^java.io.File %) (file-seq dir))))
    (.mkdirs dir)
    (.getAbsoluteFile dir)))


(defn- write!
  [dir path text]
  (io/make-parents (io/file dir path))
  (spit (io/file dir path) text))


(defn- leanfran
  [dir & args]
  (apply sh/sh (concat [(or (System/getenv "LEANFRAN_CLI") "leanfran") "--lang" "clojure"] args [:dir (str dir)])))


(defn- run
  "The lines that the form `code` prints in `dir`."
  [dir code & options]
  (let [{:keys [out err]} (apply sh/sh (concat ["clojure"] options ["-M" "-e" (pr-str code) :dir (str dir)]))]
    (str/split-lines (str out err))))


(def ^:private calls
  '(prn (spec/sum-to 5) (spec/twice 5) (spec/sums '(1 2)) (spec/ten) (spec/ten-twice nil) spec/at-load))


(defn- load-in
  [& namespaces]
  (list 'do (list* 'require (for [n namespaces] (list 'quote n))) '(alias 'spec 'app.spec) (list 'eval (list 'quote calls))))


(t/deftest proved-functions-replace-their-specs
  (let [dir (fresh-dir "csimp")
        lean ["15 30 (1 3) 10 20 30"]
        clojure ["1015 2030 (1001 1003) 1010 2020 30"]]
    (write! dir "deps.edn"
            (str "{:paths [\"src\"]\n :deps {org.clojure/clojure {:mvn/version \"1.12.7\"}\n"
                 "        io.github.conao3/leanfran {:local/root " (pr-str (.getCanonicalPath (io/file "."))) "}}}\n"))
    (write! dir "src/app/spec.clj" spec-source)
    (write! dir "src/app/impl.clj" (impl-source 0))
    (write! dir "src/app/same.clj" same-source)
    (write! dir "src/app/same_after.clj" same-after-source)
    (write! dir "lean/Proofs/App.lean" proofs-source)
    (let [{:keys [exit err]} (leanfran dir "check" "--require" "proved")]
      (t/is (zero? exit) err))
    (t/is (= [0 ""] ((juxt :exit #(str/replace (:out %) #"(?m)^.*: proved\n" "")) (leanfran dir "status"))))
    (t/testing "the functions whose obligation states all of their specs, on values that come back as they are"
      (t/is (= #{"sumTo" "ten" "sameChar" "ends" "twofold" "addSelf"}
               (set (map second (re-seq #"\"spec\": \"LeanCljEmbed\.App\.\w+\.Spec\.(\w+)\"" (slurp (io/file dir "leanfran.lock"))))))))
    (t/is (= lean (run dir (load-in 'app.spec))))
    (write! dir "src/app/impl.clj" (impl-source 1000))
    (t/testing "the namespace of the block first, that of the functions first, and that of the functions not loaded"
      (t/is (= clojure (run dir (load-in 'app.spec 'app.impl))))
      (t/is (= clojure (run dir (load-in 'app.impl 'app.spec))))
      (t/is (= clojure (run dir (load-in 'app.spec)))))
    (t/testing "compiled ahead of time"
      (io/make-parents (io/file dir "classes/x"))
      (doseq [ns ['app.impl 'app.spec]]
        (t/is (= [(pr-str ns)] (run dir (list 'prn (list 'compile (list 'quote ns)))))))
      (doseq [order [['app.spec 'app.impl] ['app.impl 'app.spec] ['app.spec]]]
        (t/is (= clojure (run dir (apply load-in order) "-Sdeps" "{:paths [\"classes\"]}")))))
    (t/testing "values that the functions do not take, and the specs that are not replaced"
      (t/is (= ["\\z (\\z \\z) \"😀\" (\"😀\" \\z) 1003 8 7 0 5 1004 -4 {\"a\" 1}"]
               (run dir '(do (require '[app.spec :as spec])
                             (eval '(prn (spec/same-char \a) (spec/same-chars '(\a \b)) (spec/same-char "😀") (spec/same-chars '("😀" \b))
                                         (spec/ends 1 '(5 5)) (spec/shift 5 3) (spec/head-or '(7) 1) (spec/bump -1)
                                         (spec/unwrap-both 5) (spec/add-self 2) (spec/negate 4)
                                         (spec/same-map {"a" 1}))))))))
    (t/testing "lt/check compares with the Lean functions"
      (t/is (= ["app.impl/sum-all [refines]: mismatch (seed 1, run 0)" "app.impl/ends-fast [refines]: mismatch (seed 1, run 0)"]
               (run dir '(do (require '[app.impl :as impl] '[clojure.string :as str] '[leanfran.typed :as lt])
                             (eval '(doseq [v [#'impl/sum-all #'impl/ends-fast]]
                                      (println (first (str/split-lines (:message (lt/check v)))))))))))
      (t/is (= ["15 1015"]
               (run dir '(do (require '[app.impl :as impl] '[app.spec :as spec])
                             (eval '(prn (@(ns-resolve 'app.spec 'lean-spec--sum-to) 5) (spec/sum-to 5))))))))
    (t/testing "a block and a function of one namespace"
      (t/is (= ["4 8" "8"]
               (run dir '(do (require '[app.same :as same] '[app.same-after :as after])
                             (eval '(do (prn same/at-load (same/quadruple 2)) (prn (after/quadruple 2))))))))
      (t/is (= ["103 103"]
               (run dir '(do (require '[app.same :as same] '[app.same-after :as after])
                             (eval '(with-redefs [same/twofold-fast (fn [n] (if (= n 2) 100 103)) after/twofold-fast (fn [_] 103)]
                                      (prn (same/quadruple 2) (after/quadruple 2)))))))))
    (t/testing "the functions that cannot be found"
      (io/delete-file (io/file dir "src/app/impl.clj"))
      (t/is (= lean (run dir (load-in 'app.spec))))
      (write! dir "src/app/impl.clj" "(ns app.impl (:require [app.spec]))\n(declare sum-all)\n(throw (ex-info \"broken\" {}))\n")
      (t/is (= lean (run dir (load-in 'app.spec))))
      (t/is (= ["30 2030"]
               (run dir (list 'do '(require '[app.spec :as spec])
                              '(def before (eval '(spec/twice 5)))
                              (list 'spit "src/app/impl.clj" (impl-source 1000))
                              '(require 'app.impl)
                              '(prn before (eval '(spec/twice 5)))))))
      (write! dir "src/app/impl.clj" "(ns app.impl (:require [app.spec]))\n(declare sum-all)\n")
      (t/is (= lean (run dir (load-in 'app.spec)))))))


(runtime/register-type! "leanfran.csimp-test.Word"
                        {:kind :struct :tag 0 :size 2 :ssize 0
                         :fields [[:first [:obj 0] :char] [:rest [:obj 1] [:list :char]]]})


(t/deftest characters-beyond-u+ffff-come-back-from-clojure
  (doseq [[d v] [[:char "😀"] [:char \a] [:char "😀"] [[:list :char] '(\a "😀")] [[:option :char] "😀"]
                 [[:ref "leanfran.csimp-test.Word"] {:first "😀" :rest '(\a)}]]]
    (t/is (= v (runtime/to-clj d (runtime/from-clj d v))))))


(t/deftest characters-of-clojure
  (doseq [[chars? d v] [[true :char \a] [false :char "😀"] [true :nat 200000]
                        [true [:list :char] '(\a)] [false [:list :char] '(\a "😀")] [false [:array :char] ["😀"]]
                        [true [:option :char] nil] [false [:option :char] "😀"] [false [:prod :nat :char] [1 "😀"]]
                        [false [:field1 :c :char] {:c "😀"}] [false [:map :char :nat] {"😀" 1}] [true [:set :char] #{\a}]
                        [true [:ref "leanfran.csimp-test.Word"] {:first \a :rest '(\b)}]
                        [false [:ref "leanfran.csimp-test.Word"] {:first \a :rest '("😀")}]]]
    (t/is (= chars? (runtime/clj-chars? d (runtime/from-clj d v))) (pr-str d v))))
