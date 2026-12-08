(ns leanfran.recursive-test
  "Recursive and mutually recursive inductive types, signed fixed-width
  integers, optional struct fields, and path-annotated marshalling errors."
  (:require
    [clojure.test :as t]
    [clojure.test.check.generators :as gen]
    [leanfran.core :as lean]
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
               def addIsize (a b : ISize) : ISize := a + b")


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
  (t/is (not (m/validate (types/malli-schema 'Int32) 2147483648))))
