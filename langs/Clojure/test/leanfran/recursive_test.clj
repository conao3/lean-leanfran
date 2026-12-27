(ns leanfran.recursive-test
  "Recursive and mutually recursive inductive types, signed/unsigned fixed-width
  integers, Fin/Subtype/invariant boundary validation, configurable tag keys,
  optional struct fields, and Malli/clj-kondo derivation for generated functions."
  (:require
    [clojure.test :as t]
    [clojure.test.check.generators :as gen]
    [leanfran.core :as lean]
    [leanfran.malli :as lmalli]
    [leanfran.types :as types]
    [malli.core :as m]))


(lean/deflean gql
              "inductive TypeRef where
                 | named (name : String)
                 | list (inner : TypeRef)
                 | nonNull (inner : TypeRef)
                 deriving Repr, BEq

               inductive GqlVal where
                 | null
                 | int (n : Int32)
                 | str (s : String)
                 | list (items : Array GqlVal)
                 | obj (fields : Array (String × GqlVal))
                 deriving Repr, BEq

               structure RecTree where
                 children : Array RecTree

               mutual
                 inductive Selection where
                   | field (f : FieldSel)
                   | frag (name : String)
                 structure FieldSel where
                   name : String
                   alias : Option String
                   sub : Array Selection
               end

               inductive Mode where
                 | query | mutation | subscription
                 deriving Repr, BEq

               def typeDepth : TypeRef → Nat
                 | .named _ => 1
                 | .list inner => 1 + typeDepth inner
                 | .nonNull inner => 1 + typeDepth inner

               def wrapNonNull (r : TypeRef) : TypeRef := .nonNull r

               def sumInts : GqlVal → Int64
                 | .int n => n.toInt64
                 | .list items => items.attach.foldl (fun acc ⟨v, _⟩ => acc + sumInts v) 0
                 | .obj fields => fields.attach.foldl (fun acc ⟨(_, v), h⟩ =>
                     have : sizeOf v < sizeOf fields := by
                       have h1 := Array.sizeOf_lt_of_mem h
                       simp [Prod.mk.sizeOf_spec] at h1
                       omega
                     acc + sumInts v) 0
                 | _ => 0

               def treeNodes : RecTree → Nat
                 | ⟨cs⟩ => 1 + cs.attach.foldl (fun acc ⟨c, _⟩ => acc + treeNodes c) 0

               mutual
                 def countSelections : Selection → Nat
                   | .field f => 1 + countField f
                   | .frag _ => 1
                 def countField : FieldSel → Nat
                   | ⟨_, _, sub⟩ => sub.attach.foldl (fun acc ⟨s, _⟩ => acc + countSelections s) 0
               end

               def firstAlias (f : FieldSel) : Option String := f.alias

               def echoMode (m : Mode) : Mode := m

               def addI8 (a b : Int8) : Int8 := a + b
               def addI16 (a b : Int16) : Int16 := a + b
               def addI32 (a b : Int32) : Int32 := a + b
               def addI64 (a b : Int64) : Int64 := a + b
               def addIsize (a b : ISize) : ISize := a + b

               def echoU8 (x : UInt8) : UInt8 := x
               def echoU16 (x : UInt16) : UInt16 := x
               def echoU32 (x : UInt32) : UInt32 := x
               def echoU64 (x : UInt64) : UInt64 := x
               def echoFin10 (x : Fin 10) : Fin 10 := x

               abbrev PosNat := {n : Nat // n > 0}
               def posDouble (n : PosNat) : Nat := n.val * 2

               def nonEmptyLen (s : {s : String // s.length > 0}) : Nat := s.val.length

               def nonDecidableSub (n : {n : Nat // ∃ k : Nat, n = k}) : Nat := n.val

               structure PortRange where
                 lo : UInt16
                 hi : UInt16
                 ordered : lo ≤ hi

               def portSpan (r : PortRange) : Nat := r.hi.toNat - r.lo.toNat

               structure PosBox where
                 val : Nat
                 pos : val > 0

               def unboxPos (b : PosBox) : Nat := b.val

               inductive Discount where
                 | none
                 | percent (p : Nat) (h : p ≤ 100)
                 | fixed (amount : Nat)

               def applyDiscount (price : Nat) : Discount → Nat
                 | .none => price
                 | .percent p _ => price - (price * p) / 100
                 | .fixed a => price - a")


(lean/deflean custom-tag
              {:tag-key :kind}
              "inductive Op where
                 | query (name : String)
                 | mutation (name : String) (tag : String)
                 deriving Repr, BEq

               def opName : Op → String
                 | .query n => n
                 | .mutation n t => n ++ \":\" ++ t

               def echoOp (o : Op) : Op := o")


(t/deftest recursive-inductives-round-trip
  (let [tref {:tag :non-null
              :inner {:tag :list
                      :inner {:tag :named :name "User"}}}]
    (t/is (= 3 (type-depth tref)))
    (t/is (= {:tag :non-null :inner tref} (wrap-non-null tref))))
  (let [val {:tag :obj
             :fields [["a" {:tag :int :n -10}]
                      ["b" {:tag :list
                            :items [{:tag :int :n 25}
                                    {:tag :null}
                                    {:tag :str :s "ok"}]}]]}]
    (t/is (= 15 (sum-ints val)))))


(t/deftest recursive-one-field-structure-round-trip
  (let [tree {:children [{:children []}
                         {:children [{:children []}]}]}]
    (t/is (= 4 (tree-nodes tree)))))


(t/deftest mutually-recursive-types-and-optional-fields
  (let [sel {:tag :field
             :f {:name "user"
                 :sub [{:tag :field :f {:name "id" :alias "uid" :sub []}}
                       {:tag :frag :name "UserFields"}]}}]
    (t/is (= 3 (count-selections sel))))
  (t/is (nil? (first-alias {:name "id" :sub []})))
  (t/is (= "uid" (first-alias {:name "id" :alias "uid" :sub []}))))


(t/deftest signed-fixed-width-integers
  (t/is (= -128 (add-i8 127 1)))
  (t/is (= -32768 (add-i16 32767 1)))
  (t/is (= -2147483648 (add-i32 2147483647 1)))
  (t/is (= Long/MIN_VALUE (add-i64 Long/MAX_VALUE 1)))
  (t/is (= -50 (add-isize -42 -8)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside Int8" (add-i8 200 0)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside Int32" (add-i32 2147483648 0))))


(t/deftest path-annotated-marshalling-errors-and-enum-validation
  (t/is (= :query (echo-mode :query)))
  (t/is (thrown-with-msg? IllegalArgumentException #"no constructor :bogus"
          (echo-mode :bogus)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside Int32.*at \[:fields 0 1 :n\]"
          (sum-ints {:tag :obj :fields [["x" {:tag :int :n 3000000000}]]})))
  (t/is (thrown-with-msg? IllegalArgumentException #"missing field :name at \[:f :sub 0 :f\]"
          (count-selections {:tag :field :f {:name "root" :sub [{:tag :field :f {:sub []}}]}}))))


(t/deftest types-library-supports-recursive-and-signed-types
  (doseq [ty '[TypeRef GqlVal RecTree Selection FieldSel Int8 Int16 Int32 Int64 ISize]]
    (let [samples (gen/sample (types/gen ty) 25)
          schema (types/malli-schema ty)]
      (t/is (every? #(types/valid? ty %) samples) (str "valid? failed for " ty))
      (t/is (every? #(m/validate schema %) samples) (str "malli failed for " ty))))
  (t/is (= :map (types/kondo-type 'GqlVal)))
  (t/is (= :int (types/kondo-type 'Int32)))
  (t/is (m/validate (types/malli-schema '(Array GqlVal))
                    [{:tag :int :n 42} {:tag :list :items [{:tag :null}]}]))
  (t/is (m/validate (types/malli-schema 'FieldSel) {:name "id" :sub []}))
  (t/is (not (m/validate (types/malli-schema 'Int32) 2147483648))))


(t/deftest unsigned-fin-and-subtype-boundary-checks
  (t/is (= 255 (echo-u8 255)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside UInt8" (echo-u8 256)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside UInt8" (echo-u8 -1)))
  (t/is (= 65535 (echo-u16 65535)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside UInt16" (echo-u16 65536)))
  (t/is (= 4294967295 (echo-u32 4294967295)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside UInt32" (echo-u32 4294967296)))
  (t/is (= 18446744073709551615N (echo-u64 18446744073709551615N)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside UInt64" (echo-u64 18446744073709551616N)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside UInt64" (echo-u64 -1)))
  (t/is (= 9 (echo-fin10 9)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside Fin 10" (echo-fin10 10)))
  (t/is (thrown-with-msg? IllegalArgumentException #"outside Fin 10" (echo-fin10 -1)))
  (t/is (= 10 (pos-double 5)))
  (t/is (thrown-with-msg? IllegalArgumentException #"invariant violated" (pos-double 0)))
  (t/is (= 3 (non-empty-len "abc")))
  (t/is (thrown-with-msg? IllegalArgumentException #"invariant violated" (non-empty-len "")))
  (t/is (nil? (ns-resolve 'leanfran.recursive-test 'non-decidable-sub))
        "a definition whose subtype has no `Decidable` instance is skipped")
  (t/is (= 80 (port-span {:lo 8000 :hi 8080})))
  (t/is (thrown-with-msg? IllegalArgumentException #"invariant violated" (port-span {:lo 9000 :hi 8080})))
  (t/is (= 42 (unbox-pos {:val 42})))
  (t/is (thrown-with-msg? IllegalArgumentException #"invariant violated.*at \[:val\]" (unbox-pos {:val 0})))
  (t/is (= 80 (apply-discount 100 {:tag :percent :p 20})))
  (t/is (= 100 (apply-discount 100 {:tag :none})))
  (t/is (thrown-with-msg? IllegalArgumentException #"invariant violated"
          (apply-discount 100 {:tag :percent :p 101}))))


(t/deftest custom-tag-key-sum-types
  (t/is (= "GetUser" (op-name {:kind :query :name "GetUser"})))
  (t/is (= "Update:v1" (op-name {:kind :mutation :name "Update" :tag "v1"})))
  (t/is (= {:kind :mutation :name "Update" :tag "v1"}
           (echo-op {:kind :mutation :name "Update" :tag "v1"})))
  (t/is (thrown-with-msg? IllegalArgumentException #"no constructor nil.*at \[:kind\]"
          (op-name {:tag :query :name "GetUser"})))
  (let [samples (gen/sample (types/gen 'Op) 20)
        schema (types/malli-schema 'Op)]
    (t/is (every? #(contains? % :kind) samples))
    (t/is (every? #(types/valid? 'Op %) samples))
    (t/is (every? #(m/validate schema %) samples))
    (t/is (not (m/validate schema {:tag :query :name "GetUser"}))))
  (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #":tag-key"
          (lean/options *ns* 'bad {:tag-key :bad/ns} []))))


(t/deftest generated-functions-derive-malli-and-kondo-schemas
  (t/is (= [:=> [:cat [:and 'integer? [:>= -2147483648] [:<= 2147483647]]
                 [:and 'integer? [:>= -2147483648] [:<= 2147483647]]]
            [:and 'integer? [:>= -2147483648] [:<= 2147483647]]]
           (types/fn-schema #'add-i32)))
  (t/is (= [:=> [:cat [:and 'integer? [:>= 0] [:< 10]]]
            [:and 'integer? [:>= 0] [:< 10]]]
           (types/fn-schema #'echo-fin10)))
  (t/is (m/validate (nth (types/fn-schema #'pos-double) 1) [5]))
  (t/is (not (m/validate (nth (types/fn-schema #'pos-double) 1) [0])))
  (let [cfg (get-in (types/kondo-config [(the-ns 'leanfran.recursive-test)])
                    [:linters :type-mismatch :namespaces 'leanfran.recursive-test])]
    (t/is (= {:arities {1 {:args [:map] :ret :nat-int}}} (get cfg 'type-depth)))
    (t/is (= {:arities {1 {:args [:map] :ret :nilable/string}}} (get cfg 'first-alias)))
    (t/is (= {:arities {1 {:args [:keyword] :ret :keyword}}} (get cfg 'echo-mode)))
    (t/is (= {:arities {2 {:args [:int :int] :ret :int}}} (get cfg 'add-i32)))
    (t/is (= {:arities {1 {:args [:nat-int] :ret :nat-int}}} (get cfg 'pos-double)))
    (t/is (= {:arities {1 {:args [:map] :ret :string}}} (get cfg 'op-name))))
  (lmalli/instrument! ['leanfran.recursive-test])
  (try
    (t/is (= 10 (pos-double 5)))
    (t/is (= 3 (type-depth {:tag :non-null :inner {:tag :list :inner {:tag :named :name "Int"}}})))
    (t/is (thrown? clojure.lang.ExceptionInfo (add-i32 "not-an-int" 1)))
    (t/is (thrown? clojure.lang.ExceptionInfo (pos-double 0)))
    (t/is (thrown? clojure.lang.ExceptionInfo (echo-mode :bogus)))
    (finally ((requiring-resolve 'malli.instrument/unstrument!)))))
