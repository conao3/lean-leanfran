(ns leanfran.values-test
  "Sum types, Except, maps, sets, and Fin passed between Clojure and Lean,
  and translated Clojure code on maps and sets."
  (:require
    [clojure.string :as str]
    [clojure.test :as t]
    [clojure.test.check.generators :as gen]
    [leanfran.core :as lean]
    [leanfran.json :as json]
    [leanfran.runtime :as rt]
    [leanfran.typed :as lt]
    [leanfran.types :as types]
    [malli.core :as m]))


(lean/deflean shapes {:imports ["Clj"]}
              (inductive Shape (circle [r Nat]) (rect [w Nat h Nat]) dot (deriving Repr BEq))

              (def area
                [s Shape] Nat
                (match s
                  (.circle r) (* 3 (* r r))
                  (.rect w h) (* w h)
                  .dot 0))

              (def grow
                [s Shape] Shape
                (match s
                  (.circle r) (Shape.circle (+ r 1))
                  (.rect w h) (Shape.rect (+ w 1) (+ h 1))
                  .dot .dot))

              (def safe-div
                [a Nat b Nat] (Except String Nat)
                (if (= b 0) (Except.error "division by zero") (Except.ok (/ a b))))

              (def tally
                [xs (List String)] (Clj.Map String Nat)
                (Clj.frequencies xs))

              (def evens
                [xs (List Nat)] (Clj.Set Nat)
                (Clj.toSet (.filter xs (fn [x] (== (% x 2) 0)))))

              (def wrap
                [i (Fin 10)] Nat
                (.val i)))


(t/deftest sum-types-are-tagged-maps
  (t/is (= 12 (area {:tag :circle :r 2})))
  (t/is (= 6 (area {:tag :rect :w 2 :h 3})))
  (t/is (= 0 (area {:tag :dot})))
  (t/is (= {:tag :rect :w 3 :h 4} (grow {:tag :rect :w 2 :h 3})))
  (t/is (= {:tag :dot} (grow {:tag :dot})))
  (t/is (= {:tag :error :value "division by zero"} (safe-div 1 0)))
  (t/is (= {:tag :ok :value 3} (safe-div 7 2))))


(t/deftest maps-sets-and-fin
  (t/is (= {"a" 2 "b" 1} (tally ["a" "b" "a"])))
  (t/is (= #{0 2} (evens [0 1 2 3])))
  (t/is (= 7 (wrap 7))))


(t/deftest the-type-library-knows-sum-types
  (let [shapes (gen/sample (types/gen 'Shape) 40)]
    (t/is (every? #(types/valid? 'Shape %) shapes))
    (t/is (every? #(m/validate (types/malli-schema 'Shape) %) shapes))
    (t/is (= (map area shapes) (map area shapes))))
  (t/is (not (types/valid? 'Shape {:tag :circle})))
  (t/is (every? #(types/valid? '(Map String Nat) %) (gen/sample (types/gen '(Map String Nat)) 20)))
  (t/is (every? #(m/validate (types/malli-schema '(Set Int)) %) (gen/sample (types/gen '(Set Int)) 20)))
  (t/is (= :map (types/kondo-type 'Shape)))
  (t/is (every? #(< -1 % 10) (gen/sample (types/gen '(Fin 10)) 30))))


(lt/defn word-counts
  [words (List String)]
  (Map String Nat)
  (reduce (fn [acc w] (update acc w (fnil inc 0))) {} words))


(lt/defn add-tag
  [tags (Set String) t String]
  (Set String)
  (if (contains? tags t) tags (conj tags t)))


(lt/defn inventory-total
  [stock (Map String Nat) items (List String)]
  Nat
  (reduce + (map (fn [i] (get stock i 0)) items)))


(lean/deflean models
              (clojure word-counts add-tag inventory-total)

              (def different-words
                [words (List String)] Nat
                (Clj.count (word-counts words))))


(t/deftest translated-code-on-maps-and-sets
  (doseq [v [#'word-counts #'add-tag #'inventory-total]]
    (t/is (:pass? (lt/check-translation v {:seed 7})) (str v))))


(t/deftest a-function-of-maps-runs-as-its-model-in-lean
  (with-redefs [word-counts (fn [_] {})]
    (t/is (= 2 (different-words '("a" "b" "a"))))))


(lt/defn parcel-id
  [p Parcel]
  Parcel p)


(lean/deflean parcels
              (structure Parcel [label String weight Nat])
              (clojure parcel-id)
              (def ship [p Parcel] Parcel (parcel-id p)))


(lean/deflean boundaries
              "/-- Return the input bytes. -/
               def echoBytes (xs : ByteArray) : BaseIO ByteArray := pure xs

               def many (a b c d e f g h i j k l m n o p q r s t u : Nat) : Nat :=
                 a + b + c + d + e + f + g + h + i + j + k + l + m + n + o + p + q + r + s + t + u

               def twiceFn (f : Nat → Nat) (x : Nat) : Nat := f (f x)
               def nestedOption (x : Option (Option Nat)) := x")


(t/deftest public-boundaries
  (t/is (= 210 (apply many (range 21))))
  (t/is (thrown? IllegalArgumentException (apply many (range 20))))
  (t/is (nil? (ns-resolve 'leanfran.values-test 'twice-fn)))
  (t/is (nil? (ns-resolve 'leanfran.values-test 'nested-option)))
  (t/is (= "Return the input bytes." (str/trim (:doc (meta #'echo-bytes)))))
  (let [bs (echo-bytes [0 128 255])]
    (t/is (bytes? bs))
    (t/is (= "[0,128,255]" (json/write-str (echo-bytes bs))))
    (t/is (thrown? IllegalArgumentException (echo-bytes [256]))))
  (doseq [x ["" "ab" "😀a" "\ud800" (char 0xdfff) -1 0xd800 0x110000]]
    (t/is (thrown? IllegalArgumentException (rt/from-clj :char x))))
  (t/is (= 128512 (rt/from-clj :char "😀")))
  (doseq [d [[:list :nat] [:array :nat] [:prod :nat :nat]]
          x ["" {} #{} nil]]
    (t/is (thrown? IllegalArgumentException (rt/from-clj d x))))
  (doseq [x [[1] [1 2 3]]]
    (t/is (thrown? IllegalArgumentException (rt/from-clj [:prod :nat :nat] x)))))


(t/deftest direct-values
  (let [p (construct--ship--0 "blue" 4)
        rect (construct--grow--0 :rect 2 3)]
    (t/is (= {:label "blue" :weight 4} (ship {:label "blue" :weight 4})))
    (t/is (= 4 (rt/direct-field (direct--ship p) :weight)))
    (t/is (= 6 (direct--area rect)))
    (t/is (= 3 (rt/direct-field (direct--grow rect) :w)))
    (t/is (thrown? IllegalArgumentException (direct--ship rect)))
    (t/is (thrown? IllegalArgumentException (construct--ship--0 "blue" -1)))
    (t/is (thrown? IllegalArgumentException (rt/direct-field p :unknown)))))


(t/deftest clantic-data
  (t/is (= [:map [:label :string] [:weight [:and :int [:>= 0]]]]
           (types/clantic-schema 'Parcel)))
  (t/is (= [:tuple [:nullable :boolean] [:vector :double]]
           (types/clantic-schema [:prod [:option :bool] [:array :float]]))))
