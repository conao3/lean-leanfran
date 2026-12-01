(ns leanfran.core-model-test
  "Each model in `Clj` against the `clojure.core` function it describes, on
  the same generated inputs. A call where Clojure throws is outside what the
  models describe and counts as agreeing."
  (:require
    [clojure.set]
    [clojure.string :as str]
    [clojure.test :as t]
    [clojure.test.check :as tc]
    [clojure.test.check.generators :as gen]
    [clojure.test.check.properties :as prop]
    [leanfran.core :as lean]
    [leanfran.types :as types]))


(def ^:private small-nat (gen/choose 0 40))


(def ^:private short-string
  "Strings that share parts with each other."
  (gen/fmap #(apply str %)
            (gen/vector (gen/elements ["a" "b" "," " " "\t" "\r" "\u0000" "\u001f" "\u0301" "\u00a0" "\u00df" "\u0130" "\u2028"
                                       "\u3000" "\uff61" "\uffff" "\ud801\udc00" "\ud83d\ude00"])
                        0 6)))


(def ^:private part
  (gen/one-of [short-string (gen/elements ["" "a" "a," "\u0301" "\ud83d\ude00"])]))


(lean/deflean core-model {:imports ["Clj"]}
              (def add-int
                [a Int b Int] Int
                (Clj.add a b))

              (def add-nat
                [a Nat b Nat] Nat
                (Clj.add a b))

              (def sub-int
                [a Int b Int] Int
                (Clj.sub a b))

              (def neg-int
                [a Int] Int
                (Clj.neg a))

              (def mul-int
                [a Int b Int] Int
                (Clj.mul a b))

              (def inc-nat
                [a Nat] Nat
                (Clj.inc a))

              (def dec-int
                [a Int] Int
                (Clj.dec a))

              (def quot-int
                [a Int b Int] Int
                (Clj.quot a b))

              (def rem-int
                [a Int b Int] Int
                (Clj.rem a b))

              (def mod-int
                [a Int b Int] Int
                (Clj.mod a b))

              (def quot-nat
                [a Nat b Nat] Nat
                (Clj.quot a b))

              (def mod-nat
                [a Nat b Nat] Nat
                (Clj.mod a b))

              (def lt-int
                [a Int b Int] Bool
                (Clj.lt a b))

              (def le-int
                [a Int b Int] Bool
                (Clj.le a b))

              (def gt-nat
                [a Nat b Nat] Bool
                (Clj.gt a b))

              (def ge-nat
                [a Nat b Nat] Bool
                (Clj.ge a b))

              (def max-int
                [a Int b Int] Int
                (Clj.max a b))

              (def min-nat
                [a Nat b Nat] Nat
                (Clj.min a b))

              (def zero-int
                [a Int] Bool
                (Clj.zero? a))

              (def pos-int
                [a Int] Bool
                (Clj.pos? a))

              (def negative-int
                [a Int] Bool
                (Clj.neg? a))

              (def pos-nat
                [a Nat] Bool
                (Clj.pos? a))

              (def even-int
                [a Int] Bool
                (Clj.even? a))

              (def odd-int
                [a Int] Bool
                (Clj.odd? a))

              (def eq-list
                [a (List Int) b (List Int)] Bool
                (Clj.eq a b))

              (def eq-string
                [a String b String] Bool
                (Clj.eq a b))

              (def not-eq-int
                [a Int b Int] Bool
                (Clj.notEq a b))

              (def not-option
                [a (Option Int)] Bool
                (Clj.not a))

              (def not-bool
                [a Bool] Bool
                (Clj.not a))

              (def not-int
                [a Int] Bool
                (Clj.not a))

              (def nil-option
                [a (Option Int)] Bool
                (Clj.nil? a))

              (def some-option
                [a (Option Int)] Bool
                (Clj.some? a))

              (def nil-int
                [a Int] Bool
                (Clj.nil? a))

              (def first-list
                [xs (List Int)] (Option Int)
                (Clj.first xs))

              (def first-array
                [xs (Array Int)] (Option Int)
                (Clj.first xs))

              (def rest-array
                [xs (Array Int)] (List Int)
                (Clj.rest xs))

              (def next-list
                [xs (List Int)] (Option (List Int))
                (Clj.next xs))

              (def seq-array
                [xs (Array Int)] (Option (List Int))
                (Clj.seq xs))

              (def count-array
                [xs (Array Int)] Nat
                (Clj.count xs))

              (def count-list
                [xs (List Bool)] Nat
                (Clj.count xs))

              (def empty-list
                [xs (List Int)] Bool
                (Clj.empty? xs))

              (def map-inc
                [xs (Array Int)] (List Int)
                (Clj.map (fn [x] (Clj.inc x)) xs))

              (def filter-even
                [xs (List Int)] (List Int)
                (Clj.filter (fn [x] (Clj.even? x)) xs))

              (def filter-option
                [xs (List (Option Int))] (List (Option Int))
                (Clj.filter (fn [x] x) xs))

              (def remove-even
                [xs (Array Int)] (List Int)
                (Clj.remove (fn [x] (Clj.even? x)) xs))

              (def reduce-add
                [xs (Array Int)] Int
                (Clj.reduce (fn [acc x] (Clj.add acc x)) 0 xs))

              (def take-list
                [n Nat xs (List Int)] (List Int)
                (Clj.take n xs))

              (def drop-array
                [n Nat xs (Array Int)] (List Int)
                (Clj.drop n xs))

              (def reverse-array
                [xs (Array Int)] (List Int)
                (Clj.reverse xs))

              (def vec-list
                [xs (List Int)] (Array Int)
                (Clj.vec xs))

              (def cons-array
                [x Int xs (Array Int)] (List Int)
                (Clj.cons x xs))

              (def concat-list-array
                [xs (List Int) ys (Array Int)] (List Int)
                (Clj.concat xs ys))

              (def nth-list
                [xs (List Int) i Nat] Int
                (Clj.nth xs i))

              (def nth3-array
                [xs (Array Int) i Nat d Int] Int
                (Clj.nth3 xs i d))

              (def range-nat
                [n Nat] (List Nat)
                (Clj.range n))

              (def range2-nat
                [a Nat b Nat] (List Nat)
                (Clj.range2 a b))

              (def conj-list
                [xs (List Int) x Int] (List Int)
                (Clj.conj xs x))

              (def conj-array
                [xs (Array Int) x Int] (Array Int)
                (Clj.conj xs x))

              (def into-vector
                [to (Array Int) xs (List Int)] (Array Int)
                (Clj.into to xs))

              (def into-list
                [to (List Int) xs (Array Int)] (List Int)
                (Clj.into to xs))

              (def get-array
                [xs (Array Int) i Nat] (Option Int)
                (Clj.get xs i))

              (def contains-array
                [xs (Array Int) i Nat] Bool
                (Clj.contains? xs i))

              (def str-int
                [a Int] String
                (Clj.str a))

              (def str-bool
                [a Bool] String
                (Clj.str a))

              (def str-char
                [a Char] String
                (Clj.str a))

              (def str-option
                [a (Option String)] String
                (Clj.str a))

              (def some-even
                [xs (List Int)] (Option Bool)
                (Clj.someBy (fn [x] (Clj.even? x)) xs))

              (def every-pos
                [xs (Array Int)] Bool
                (Clj.every? (fn [x] (Clj.pos? x)) xs))

              (def not-every-pos
                [xs (List Int)] Bool
                (Clj.notEvery? (fn [x] (Clj.pos? x)) xs))

              (def not-any-zero
                [xs (List Int)] Bool
                (Clj.notAny? (fn [x] (Clj.zero? x)) xs))

              (def mapcat-twice
                [xs (List Int)] (List Int)
                (Clj.mapcat (fn [x] [x x]) xs))

              (def keep-pos
                [xs (List Int)] (List Int)
                (Clj.keep (fn [x] (if (Clj.pos? x) (some x) none)) xs))

              (def keep-even
                [xs (List Int)] (List Bool)
                (Clj.keep (fn [x] (Clj.even? x)) xs))

              (def map-indexed-add
                [xs (List Int)] (List Int)
                (Clj.mapIndexed (fn [i x] (Clj.add (the Int i) x)) xs))

              (def keep-indexed-odd
                [xs (List Int)] (List Int)
                (Clj.keepIndexed (fn [i x] (if (Clj.odd? (the Int i)) (some x) none)) xs))

              (def last-array
                [xs (Array Int)] (Option Int)
                (Clj.last xs))

              (def butlast-list
                [xs (List Int)] (Option (List Int))
                (Clj.butlast xs))

              (def take-while-pos
                [xs (List Int)] (List Int)
                (Clj.takeWhile (fn [x] (Clj.pos? x)) xs))

              (def drop-while-pos
                [xs (Array Int)] (List Int)
                (Clj.dropWhile (fn [x] (Clj.pos? x)) xs))

              (def split-at-list
                [n Nat xs (List Int)] (Prod (List Int) (List Int))
                (Clj.splitAt n xs))

              (def interpose-list
                [x Int xs (List Int)] (List Int)
                (Clj.interpose x xs))

              (def interleave-list
                [xs (List Int) ys (Array Int)] (List Int)
                (Clj.interleave xs ys))

              (def distinct-list
                [xs (List Int)] (List Int)
                (Clj.distinct xs))

              (def mapv-inc
                [xs (List Int)] (Array Int)
                (Clj.mapv Clj.inc xs))

              (def filterv-even
                [xs (Array Int)] (Array Int)
                (Clj.filterv (fn [x] (Clj.even? x)) xs))

              (def partition-list
                [n Nat xs (List Int)] (List (List Int))
                (Clj.partition n xs))

              (def partition-all-list
                [n Nat xs (Array Int)] (List (List Int))
                (Clj.partitionAll n xs))

              (def sort-ints
                [xs (List Int)] (List Int)
                (Clj.sort xs))

              (def sort-strings
                [xs (Array String)] (List String)
                (Clj.sort xs))

              (def sort-by-neg
                [xs (List Int)] (List Int)
                (Clj.sortBy (fn [x] (Clj.neg x)) xs))

              (def sort-by-parity
                [xs (List Int)] (List Int)
                (Clj.sortBy (fn [x] (Clj.even? x)) xs))

              (def max-key-square
                [a Int b Int] Int
                (Clj.maxKey (fn [x] (Clj.mul x x)) a b))

              (def min-key-square
                [a Int b Int] Int
                (Clj.minKey (fn [x] (Clj.mul x x)) a b))

              (def not-empty-list
                [xs (List Int)] (Option (List Int))
                (Clj.notEmpty xs))

              (def empty-array
                [xs (Array Int)] (Array Int)
                (Clj.empty xs))

              (def subvec-array
                [xs (Array Int) a Nat b Nat] (Array Int)
                (Clj.subvec xs a b))

              (def reduce1-max
                [xs (List Int)] Int
                (Clj.reduce1 Clj.max xs))

              (def nthrest-list
                [xs (List Int) n Nat] (List Int)
                (Clj.nthrest xs n))

              (def nthnext-array
                [xs (Array Int) n Nat] (Option (List Int))
                (Clj.nthnext xs n))

              (def distinct-strings
                [xs (List String)] (List String)
                (Clj.distinct xs))

              (def sort-chars
                [xs (List Char)] (List Char)
                (Clj.sort xs))

              (def sort-by-string
                [xs (List (Prod String Int))] (List (Prod String Int))
                (Clj.sortBy (fn [x] (.fst x)) xs))

              (def not-empty-string
                [s String] (Option String)
                (Clj.notEmpty s))

              (def not-empty-map
                [m (Clj.Map Int Bool)] (Option (Clj.Map Int Bool))
                (Clj.notEmpty m))

              (def append
                [a String b String] String
                (++ a b))

              (def whitespace
                [n Nat] Bool
                (Clj.Str'.blank? (some (Char.toString (Char.ofNat n)))))

              (def count-string
                [s String] Nat
                (Clj.count s))

              (def empty-string
                [s String] Bool
                (Clj.empty? s))

              (def trim-string
                [s String] String
                (Clj.Str'.trim s))

              (def triml-string
                [s String] String
                (Clj.Str'.triml s))

              (def trimr-string
                [s String] String
                (Clj.Str'.trimr s))

              (def blank-string
                [s (Option String)] Bool
                (Clj.Str'.blank? s))

              (def starts-with
                [s String p String] Bool
                (Clj.Str'.startsWith? s p))

              (def ends-with
                [s String p String] Bool
                (Clj.Str'.endsWith? s p))

              (def includes
                [s String p String] Bool
                (Clj.Str'.includes? s p))

              (def join-sep
                [sep String xs (List Int)] String
                (Clj.Str'.join sep xs))

              (def join-all
                [xs (Array String)] String
                (Clj.Str'.join1 xs))

              (def join-chars
                [sep String cs (List Char)] String
                (Clj.Str'.join sep cs))

              (def join-options
                [xs (List (Option String))] String
                (Clj.Str'.join1 xs))

              (def split-comma
                [s String] (Array String)
                (Clj.Str'.split s ","))

              (def split-parts
                [s String] (Array String)
                (Clj.Str'.split s "ab"))

              (def split-emoji
                [s String] (Array String)
                (Clj.Str'.split s "\ud83d\ude00"))

              (def replace-string
                [s String r String] String
                (Clj.Str'.replace s "ab" r))

              (def replace-emoji
                [s String r String] String
                (Clj.Str'.replace s "\ud83d\ude00" r))

              (def replace-mark
                [s String r String] String
                (Clj.Str'.replace s "\u0301" r))

              (def add-float
                [a Float b Float] Float
                (Clj.add a b))

              (def mul-float
                [a Float b Float] Float
                (Clj.mul a b))

              (def sub-float
                [a Float b Float] Float
                (Clj.sub a b))

              (def div-float
                [a Float b Float] Float
                (Clj.div a b))

              (def quot-float
                [a Float b Float] Float
                (Clj.quot a b))

              (def rem-float
                [a Float b Float] Float
                (Clj.rem a b))

              (def mod-float
                [a Float b Float] Float
                (Clj.mod a b))

              (def lt-float
                [a Float b Float] Bool
                (Clj.lt a b))

              (def max-float
                [a Float b Float] Float
                (Clj.max a b))

              (def inc-float
                [a Float] Float
                (Clj.inc a))

              (def assoc-map
                [m (Clj.Map String Nat) k String v Nat] (Clj.Map String Nat)
                (Clj.assoc m k v))

              (def assoc-vec
                [v (Array Int) i Nat x Int] (Array Int)
                (Clj.assoc v i x))

              (def dissoc-map
                [m (Clj.Map Int String) k Int] (Clj.Map Int String)
                (Clj.dissoc m k))

              (def get-map
                [m (Clj.Map String Int) k String] (Option Int)
                (Clj.get m k))

              (def contains-map
                [m (Clj.Map Int Int) k Int] Bool
                (Clj.contains? m k))

              (def count-map
                [m (Clj.Map Int Bool)] Nat
                (Clj.count m))

              (def empty-map
                [m (Clj.Map Int Bool)] Bool
                (Clj.empty? m))

              (def update-map
                [m (Clj.Map String Nat) k String] (Clj.Map String Nat)
                (Clj.update m k (fn [x] (+ (Option.getD x 0) 1))))

              (def update-vec
                [v (Array Int) i Nat] (Array Int)
                (Clj.update v i Clj.inc))

              (def merge-maps
                [a (Clj.Map Int Int) b (Clj.Map Int Int)] (Clj.Map Int Int)
                (Clj.merge a b))

              (def select-keys-map
                [m (Clj.Map Int Int) ks (List Int)] (Clj.Map Int Int)
                (Clj.selectKeys m ks))

              (def eq-maps
                [a (Clj.Map Int Int) b (Clj.Map Int Int)] Bool
                (Clj.eq a b))

              (def conj-map
                [m (Clj.Map Int Int) e (Prod Int Int)] (Clj.Map Int Int)
                (Clj.conj m e))

              (def into-map
                [m (Clj.Map Int Int) es (List (Prod Int Int))] (Clj.Map Int Int)
                (Clj.into m es))

              (def frequencies-list
                [xs (List Int)] (Clj.Map Int Nat)
                (Clj.frequencies xs))

              (def group-by-parity
                [xs (List Int)] (Clj.Map Bool (Array Int))
                (Clj.groupBy (fn [x] (Clj.even? x)) xs))

              (def to-set
                [xs (List Int)] (Clj.Set Int)
                (Clj.toSet xs))

              (def conj-set
                [s (Clj.Set Int) x Int] (Clj.Set Int)
                (Clj.conj s x))

              (def disj-set
                [s (Clj.Set Int) x Int] (Clj.Set Int)
                (Clj.disj s x))

              (def contains-set
                [s (Clj.Set Int) x Int] Bool
                (Clj.contains? s x))

              (def get-set
                [s (Clj.Set Int) x Int] (Option Int)
                (Clj.get s x))

              (def eq-sets
                [a (Clj.Set Int) b (Clj.Set Int)] Bool
                (Clj.eq a b))

              (def union-sets
                [a (Clj.Set Int) b (Clj.Set Int)] (Clj.Set Int)
                (Clj.union a b))

              (def intersection-sets
                [a (Clj.Set Int) b (Clj.Set Int)] (Clj.Set Int)
                (Clj.intersection a b))

              (def difference-sets
                [a (Clj.Set Int) b (Clj.Set Int)] (Clj.Set Int)
                (Clj.difference a b)))


(def models
  "Each generated function next to the Clojure function that its model
  describes and the types of the arguments, or generators of them."
  [['add-int add-int + '[Int Int]]
   ['add-nat add-nat + '[Nat Nat]]
   ['sub-int sub-int - '[Int Int]]
   ['neg-int neg-int - '[Int]]
   ['mul-int mul-int * '[Int Int]]
   ['inc-nat inc-nat inc '[Nat]]
   ['dec-int dec-int dec '[Int]]
   ['quot-int quot-int quot '[Int Int]]
   ['rem-int rem-int rem '[Int Int]]
   ['mod-int mod-int mod '[Int Int]]
   ['quot-nat quot-nat quot '[Nat Nat]]
   ['mod-nat mod-nat mod '[Nat Nat]]
   ['lt-int lt-int < '[Int Int]]
   ['le-int le-int <= '[Int Int]]
   ['gt-nat gt-nat > '[Nat Nat]]
   ['ge-nat ge-nat >= '[Nat Nat]]
   ['max-int max-int max '[Int Int]]
   ['min-nat min-nat min '[Nat Nat]]
   ['zero-int zero-int zero? '[Int]]
   ['pos-int pos-int pos? '[Int]]
   ['negative-int negative-int neg? '[Int]]
   ['pos-nat pos-nat pos? '[Nat]]
   ['even-int even-int even? '[Int]]
   ['odd-int odd-int odd? '[Int]]
   ['eq-list eq-list = '[(List Int) (List Int)]]
   ['eq-string eq-string = '[String String]]
   ['not-eq-int not-eq-int not= '[Int Int]]
   ['not-option not-option not '[(Option Int)]]
   ['not-bool not-bool not '[Bool]]
   ['not-int not-int not '[Int]]
   ['nil-option nil-option nil? '[(Option Int)]]
   ['some-option some-option some? '[(Option Int)]]
   ['nil-int nil-int nil? '[Int]]
   ['first-list first-list first '[(List Int)]]
   ['first-array first-array first '[(Array Int)]]
   ['rest-array rest-array rest '[(Array Int)]]
   ['next-list next-list next '[(List Int)]]
   ['seq-array seq-array seq '[(Array Int)]]
   ['count-array count-array count '[(Array Int)]]
   ['count-list count-list count '[(List Bool)]]
   ['empty-list empty-list empty? '[(List Int)]]
   ['map-inc map-inc #(map inc %) '[(Array Int)]]
   ['filter-even filter-even #(filter even? %) '[(List Int)]]
   ['filter-option filter-option #(filter identity %) '[(List (Option Int))]]
   ['remove-even remove-even #(remove even? %) '[(Array Int)]]
   ['reduce-add reduce-add #(reduce + 0 %) '[(Array Int)]]
   ['take-list take-list take '[Nat (List Int)]]
   ['drop-array drop-array drop '[Nat (Array Int)]]
   ['reverse-array reverse-array reverse '[(Array Int)]]
   ['vec-list vec-list vec '[(List Int)]]
   ['cons-array cons-array cons '[Int (Array Int)]]
   ['concat-list-array concat-list-array concat '[(List Int) (Array Int)]]
   ['nth-list nth-list nth '[(List Int) Nat]]
   ['nth3-array nth3-array nth '[(Array Int) Nat Int]]
   ['range-nat range-nat range '[Nat] [small-nat]]
   ['range2-nat range2-nat range '[Nat Nat] [small-nat small-nat]]
   ['conj-list conj-list conj '[(List Int) Int]]
   ['conj-array conj-array conj '[(Array Int) Int]]
   ['into-vector into-vector into '[(Array Int) (List Int)]]
   ['into-list into-list into '[(List Int) (Array Int)]]
   ['get-array get-array get '[(Array Int) Nat]]
   ['contains-array contains-array contains? '[(Array Int) Nat]]
   ['str-int str-int str '[Int]]
   ['str-bool str-bool str '[Bool]]
   ['str-char str-char str '[Char]]
   ['str-option str-option str '[(Option String)]]
   ['some-even some-even #(some even? %) '[(List Int)]]
   ['every-pos every-pos #(every? pos? %) '[(Array Int)]]
   ['not-every-pos not-every-pos #(not-every? pos? %) '[(List Int)]]
   ['not-any-zero not-any-zero #(not-any? zero? %) '[(List Int)]]
   ['mapcat-twice mapcat-twice #(mapcat (fn [x] [x x]) %) '[(List Int)]]
   ['keep-pos keep-pos #(keep (fn [x] (when (pos? x) x)) %) '[(List Int)]]
   ['keep-even keep-even #(keep even? %) '[(List Int)]]
   ['map-indexed-add map-indexed-add #(map-indexed + %) '[(List Int)]]
   ['keep-indexed-odd keep-indexed-odd #(keep-indexed (fn [i x] (when (odd? i) x)) %) '[(List Int)]]
   ['last-array last-array last '[(Array Int)]]
   ['butlast-list butlast-list butlast '[(List Int)]]
   ['take-while-pos take-while-pos #(take-while pos? %) '[(List Int)]]
   ['drop-while-pos drop-while-pos #(drop-while pos? %) '[(Array Int)]]
   ['split-at-list split-at-list split-at '[Nat (List Int)]]
   ['interpose-list interpose-list interpose '[Int (List Int)]]
   ['interleave-list interleave-list interleave '[(List Int) (Array Int)]]
   ['distinct-list distinct-list distinct '[(List Int)] [(gen/fmap #(apply list %) (gen/vector (gen/choose 0 5)))]]
   ['mapv-inc mapv-inc #(mapv inc %) '[(List Int)]]
   ['filterv-even filterv-even #(filterv even? %) '[(Array Int)]]
   ['partition-list partition-list partition '[Nat (List Int)] [(gen/choose 1 5) (types/gen '(List Int))]]
   ['partition-all-list partition-all-list partition-all '[Nat (Array Int)] [(gen/choose 1 5) (types/gen '(Array Int))]]
   ['sort-ints sort-ints sort '[(List Int)]]
   ['sort-strings sort-strings sort '[(Array String)] [(gen/vector part)]]
   ['sort-by-neg sort-by-neg #(sort-by - %) '[(List Int)]]
   ['sort-by-parity sort-by-parity #(sort-by even? %) '[(List Int)]]
   ['max-key-square max-key-square #(max-key (fn [x] (* x x)) %1 %2) '[Int Int]]
   ['min-key-square min-key-square #(min-key (fn [x] (* x x)) %1 %2) '[Int Int]]
   ['not-empty-list not-empty-list not-empty '[(List Int)]]
   ['empty-array empty-array empty '[(Array Int)]]
   ['subvec-array subvec-array subvec '[(Array Int) Nat Nat]]
   ['reduce1-max reduce1-max #(reduce max %) '[(List Int)]]
   ['nthrest-list nthrest-list nthrest '[(List Int) Nat]]
   ['nthnext-array nthnext-array nthnext '[(Array Int) Nat]]
   ['distinct-strings distinct-strings distinct '[(List String)] [(gen/fmap #(apply list %) (gen/vector part))]]
   ['sort-chars sort-chars sort '[(List Char)]]
   ['sort-by-string sort-by-string #(sort-by first %) '[(List (Prod String Int))]
    [(gen/fmap #(apply list %) (gen/vector (gen/tuple part gen/small-integer)))]]
   ['not-empty-string not-empty-string not-empty '[String]]
   ['not-empty-map not-empty-map not-empty '[(Clj.Map Int Bool)]]
   ['append append str '[String String]]
   ['count-string count-string count '[String]]
   ['empty-string empty-string empty? '[String]]
   ['trim-string trim-string str/trim '[String] [short-string]]
   ['triml-string triml-string str/triml '[String] [short-string]]
   ['trimr-string trimr-string str/trimr '[String] [short-string]]
   ['blank-string blank-string str/blank? '[(Option String)] [(gen/one-of [(gen/return nil) short-string])]]
   ['starts-with starts-with str/starts-with? '[String String] [short-string part]]
   ['ends-with ends-with str/ends-with? '[String String] [short-string part]]
   ['includes includes str/includes? '[String String] [short-string part]]
   ['join-sep join-sep str/join '[String (List Int)]]
   ['join-chars join-chars str/join '[String (List Char)]]
   ['join-options join-options str/join '[(List (Option String))]]
   ['join-all join-all str/join '[(Array String)]]
   ['split-comma split-comma #(str/split % #",") '[String] [short-string]]
   ['split-parts split-parts #(str/split % #"ab") '[String] [(gen/fmap #(apply str %) (gen/vector (gen/elements ["a" "b" "ab" "\ud83d\ude00"])))]]
   ['split-emoji split-emoji #(str/split % #"😀") '[String] [short-string]]
   ['replace-string replace-string #(str/replace %1 "ab" %2) '[String String]
    [(gen/fmap #(apply str %) (gen/vector (gen/elements ["a" "b" "ab"]))) (gen/elements ["" "a" "b" "$1" "\\"])]]
   ['replace-emoji replace-emoji #(str/replace %1 "😀" %2) '[String String] [short-string part]]
   ['replace-mark replace-mark #(str/replace %1 "\u0301" %2) '[String String] [short-string part]]
   ['add-float add-float + '[Float Float]]
   ['mul-float mul-float * '[Float Float]]
   ['sub-float sub-float - '[Float Float]]
   ['div-float div-float / '[Float Float]]
   ['quot-float quot-float quot '[Float Float]]
   ['rem-float rem-float rem '[Float Float]]
   ['mod-float mod-float mod '[Float Float]]
   ['lt-float lt-float < '[Float Float]]
   ['max-float max-float max '[Float Float]]
   ['inc-float inc-float inc '[Float]]
   ['assoc-map assoc-map assoc '[(Clj.Map String Nat) String Nat]]
   ['assoc-vec assoc-vec assoc '[(Array Int) Nat Int] [(types/gen '(Array Int)) (gen/choose 0 6) gen/small-integer]]
   ['dissoc-map dissoc-map dissoc '[(Clj.Map Int String) Int]]
   ['get-map get-map get '[(Clj.Map String Int) String] [(gen/map (gen/elements ["a" "b" "c"]) gen/small-integer) (gen/elements ["a" "b" "d"])]]
   ['contains-map contains-map contains? '[(Clj.Map Int Int) Int]]
   ['count-map count-map count '[(Clj.Map Int Bool)]]
   ['empty-map empty-map empty? '[(Clj.Map Int Bool)]]
   ['update-map update-map #(update %1 %2 (fnil inc 0)) '[(Clj.Map String Nat) String] [(gen/map (gen/elements ["a" "b"]) gen/nat) (gen/elements ["a" "c"])]]
   ['update-vec update-vec #(update %1 %2 inc) '[(Array Int) Nat] [(types/gen '(Array Int)) (gen/choose 0 4)]]
   ['merge-maps merge-maps merge '[(Clj.Map Int Int) (Clj.Map Int Int)]]
   ['select-keys-map select-keys-map select-keys '[(Clj.Map Int Int) (List Int)]]
   ['eq-maps eq-maps = '[(Clj.Map Int Int) (Clj.Map Int Int)] [(gen/map (gen/choose 0 2) (gen/choose 0 1)) (gen/map (gen/choose 0 2) (gen/choose 0 1))]]
   ['conj-map conj-map conj '[(Clj.Map Int Int) (Prod Int Int)]]
   ['into-map into-map into '[(Clj.Map Int Int) (List (Prod Int Int))]]
   ['frequencies-list frequencies-list frequencies '[(List Int)] [(gen/fmap #(apply list %) (gen/vector (gen/choose 0 3)))]]
   ['group-by-parity group-by-parity #(group-by even? %) '[(List Int)]]
   ['to-set to-set set '[(List Int)] [(gen/fmap #(apply list %) (gen/vector (gen/choose 0 3)))]]
   ['conj-set conj-set conj '[(Clj.Set Int) Int]]
   ['disj-set disj-set disj '[(Clj.Set Int) Int] [(gen/set (gen/choose 0 3)) (gen/choose 0 3)]]
   ['contains-set contains-set contains? '[(Clj.Set Int) Int] [(gen/set (gen/choose 0 3)) (gen/choose 0 3)]]
   ['get-set get-set get '[(Clj.Set Int) Int] [(gen/set (gen/choose 0 3)) (gen/choose 0 3)]]
   ['eq-sets eq-sets = '[(Clj.Set Int) (Clj.Set Int)] [(gen/set (gen/choose 0 2)) (gen/set (gen/choose 0 2))]]
   ['union-sets union-sets clojure.set/union '[(Clj.Set Int) (Clj.Set Int)]]
   ['intersection-sets intersection-sets clojure.set/intersection '[(Clj.Set Int) (Clj.Set Int)] [(gen/set (gen/choose 0 4)) (gen/set (gen/choose 0 4))]]
   ['difference-sets difference-sets clojure.set/difference '[(Clj.Set Int) (Clj.Set Int)] [(gen/set (gen/choose 0 4)) (gen/set (gen/choose 0 4))]]])


(defn- agrees?
  [model clj args]
  (let [expected (apply model args)]
    (try
      (= (apply clj args) expected)
      (catch Exception _ true))))


(t/deftest count-of-a-string-is-that-of-its-utf-16-units
  (t/is (= 2 (count-string "😀") (count "😀"))))


(t/deftest whitespace-is-that-of-java
  (t/is (empty? (remove #(= (whitespace %) (Character/isWhitespace (int %)))
                        (concat (range 0xD800) (range 0xE000 0x11000) [0x1F600 0xE0020 0x10FFFF])))))


(t/deftest strings-are-ordered-by-their-utf-16-units
  (t/is (= ["\ud83d\ude00" "\uff61"] (sort-strings ["\uff61" "\ud83d\ude00"]) (sort ["\uff61" "\ud83d\ude00"]))))


(t/deftest models-agree-with-clojure-core
  (doseq [[name model clj types gens] models]
    (let [g (apply gen/tuple (or gens (map types/gen types)))
          r (tc/quick-check 200 (prop/for-all [args g] (agrees? model clj args)) :seed 42)]
      (t/is (:pass? r) (str name " disagrees on " (pr-str (-> r :shrunk :smallest)))))))
