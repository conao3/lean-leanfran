(ns leanfran.translate-test
  (:require
    [clojure.string :as str]
    [clojure.test :as t]
    [leanfran.translate :as tr]
    [leanfran.typed :as lt]))


(lt/defn grade
  [s Int]
  String
  (cond
    (>= s 90) "A"
    (< 50 s 90) (str "B" s)
    :else (-> s (- 3) str)))


(lt/defn first-or
  [xs (Array Int) d Int]
  Int
  (if-some [x (first xs)] x d))


(lt/defn deposit
  [a Account n Nat]
  Account
  (if (:frozen a) a (update a :balance + n)))


(lt/defn count-up
  [n Nat]
  Nat
  (lt/loop ^{:termination-by (- n i)} [i Nat 0 acc Nat 0]
    (if (< i n) (recur (inc i) (+ acc i)) acc)))


(lt/defn suit-name
  [s Suit]
  String
  (case s :hearts "hearts" "other"))


(lt/defn uses-interop
  [s String]
  Nat
  (.length s))


(lt/defn units-from
  [s String]
  String
  (subs s 1))


(lt/defn upper
  [s String]
  String
  (str/upper-case s))


(lt/defn lower-each
  [xs (List String)]
  (List String)
  (map str/lower-case xs))


(lt/defn without
  [s String m String]
  String
  (str/replace s m ""))


(lt/defn between-units
  [s String]
  String
  (str/replace s "" "-"))


(lt/defn split-units
  [s String]
  (Array String)
  (str/split s #""))


(lt/defn half
  [s String]
  Bool
  (= s "\ud83d"))


(lt/defn with-controls
  [s String]
  String
  (str s "\u0000\r\n\u007f\"\\" \return))


(lt/defn with-invented-names
  [xs (List Nat) n Nat]
  (List Nat)
  (cond-> xs (pos? n) rest))


(defn- render
  [& syms]
  (tr/source (tr/components (map #(ns-resolve 'leanfran.translate-test %) syms) true)))


(t/deftest translates-clojure-to-models
  (t/is (= (str "@[clj_extern \"clj:leanfran.translate-test/grade\"] def grade (s : Int) : String := (clj_body [] "
                "(if _h1 : ((Clj.truthy (Clj.ge s 90)) = true) then \"A\" else "
                "(if _h2 : ((Clj.truthy ((Clj.lt 50 s) && (Clj.lt s 90))) = true) then "
                "((Clj.str \"B\") ++ (Clj.str s)) else (Clj.str (Clj.sub s 3)))))")
           (render 'grade)))
  (t/is (str/includes? (render 'first-or)
                       "(match _h1 : (Clj.first xs) with | (some x) => x | none => d)"))
  (t/is (str/includes? (render 'deposit)
                       (str "(if _h1 : ((Clj.truthy (clj_field a frozen)) = true) then a "
                            "else { (clj_with [balance] a) with balance := (Clj.add (clj_field a balance) n) })")))
  (t/is (= (str "@[clj_extern \"clj:leanfran.translate-test/count-up\"] def countUp (n : Nat) : Nat := (clj_body [] "
                "(let rec loop1 (i : Nat) (acc : Nat) : Nat := (clj_body [] "
                "(if _h2 : ((Clj.truthy (Clj.lt i n)) = true) then (loop1 (Clj.inc i) (Clj.add acc i)) else acc))\n"
                "  termination_by (n - i)\n"
                "  ; (loop1 0 0)))")
           (render 'count-up)))
  (t/is (str/includes? (render 'suit-name) "(match (clj_case [hearts] s) with | .hearts => \"hearts\" | _ => \"other\")")))


(t/deftest rejects-what-it-cannot-model
  (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #"has no model in Clj|outside|cannot translate"
          (render 'uses-interop)))
  (doseq [[f message] {'units-from #"clojure.core/subs has no model in Clj: it takes UTF-16 code units"
                       'upper #"clojure.string/upper-case has no model in Clj: it depends on the locale"
                       'lower-each #"clojure.string/lower-case has no model in Clj: it depends on the locale"
                       'without #"replace takes a string, a string literal that is not empty, and a string"
                       'between-units #"replace takes a string, a string literal that is not empty, and a string"
                       'split-units #"split takes a regular expression literal of plain characters"
                       'half #"half of a character above U\+FFFF has no Lean value"}]
    (t/is (thrown-with-msg? clojure.lang.ExceptionInfo message (render f)))))


(t/deftest literals-are-escaped
  (t/is (str/includes? (render 'with-controls) "\"\\x00\\r\\n\\x7f\\\"\\\\\")) ++ (Clj.str '\\r')")))


(t/deftest models-have-the-same-names-in-every-process
  (let [text (render 'with-invented-names)]
    (t/is (str/includes? text "(let g_1 := xs; "))
    (t/is (not (re-find #"__\d" text)))))
