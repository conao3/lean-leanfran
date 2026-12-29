(ns leanfran.types
  "Lean types written as `leanfran.dsl` terms, and what leanfran derives from
  them: test.check generators of the Clojure values that correspond to a type,
  a check of such values, malli schemas, and clj-kondo types.

  Structures and enumerations are known by the Lean name they are written
  with in a `deflean` block (`register-commands!`)."
  (:require
    #?(:clj [clojure.java.io :as io])
    #?(:clj [clojure.pprint :as pprint])
    [clojure.string :as str]
    [clojure.test.check.generators :as gen]
    [clojure.walk :as walk]
    [leanfran.dsl :as dsl]
    [leanfran.registry :as registry]
    [leanfran.runtime :as runtime]))


#?(:clj (set! *warn-on-reflection* true))


(def ^{:doc "Structures and enumerations by full Lean name:
  `{:kind :struct :module m :fields [[field type] ...]}` or
  `{:kind :enum :module m :ctors [ctor ...]}`."}
  types
  registry/types)


#?(:clj (defn kebab
          "Clojure name of a Lean name component, as the generated code writes it
  (`ownerName` → `owner-name`)."
          [^String s]
          (let [n (count s)]
            (loop [i 0 acc (StringBuilder.)]
              (if (= i n)
                (str acc)
                (let [c (.charAt s i)
                      prev (when (pos? i) (.charAt s (dec i)))
                      nxt (when (< (inc i) n) (.charAt s (inc i)))]
                  (if (Character/isUpperCase c)
                    (do (when (or (and prev (or (Character/isLowerCase (char prev)) (Character/isDigit (char prev))))
                                  (and prev nxt (Character/isLowerCase (char nxt)) (Character/isUpperCase (char prev))))
                          (.append acc \-))
                        (recur (inc i) (.append acc (Character/toLowerCase c))))
                    (recur (inc i) (.append acc c))))))))
   :cljs (defn kebab
           [s]
           (-> s (str/replace #"([a-z0-9])([A-Z])" "$1-$2")
               (str/replace #"([A-Z])([A-Z][a-z])" "$1-$2") str/lower-case)))


(defn- field-key
  [f]
  (keyword (kebab (dsl/ident f))))


(def register-commands!
  "Record the monomorphic structures and enumerations among the
  `leanfran.dsl` commands of the Lean module `module`."
  registry/register-commands!)


(def ^:private integer-value? #?(:clj integer? :cljs runtime/integer-value?))


(defn- desc-type
  "Lean type of a marshalling descriptor of the generated code, or nil for
  one without a Clojure value form here."
  [d]
  (if (keyword? d)
    ({:nat 'Nat :bytes 'ByteArray :int 'Int :bool 'Bool :string 'String :char 'Char :float 'Float
      :u8 'UInt8 :u16 'UInt16 :u32 'UInt32 :u64 'UInt64
      :i8 'Int8 :i16 'Int16 :i32 'Int32 :i64 'Int64 :unit 'Unit} d)
    (let [[k a b] d]
      (case k
        :list (when-let [ta (desc-type a)] (list 'List ta))
        :array (when-let [ta (desc-type a)] (list 'Array ta))
        :option (when-let [ta (desc-type a)] (list 'Option ta))
        :prod (when-let [ta (desc-type a)] (when-let [tb (desc-type b)] (list 'Prod ta tb)))
        :map (when-let [ta (desc-type a)] (when-let [tb (desc-type b)] (list 'Map ta tb)))
        :set (when-let [ta (desc-type a)] (list 'Set ta))
        :ref (when (string? a) (symbol a))
        :field1 (when-let [tb (desc-type b)] (list 'Field1 a tb))
        :fin (when (integer-value? a) (list 'Fin a))
        :subtype (list 'RuntimeSubtype a b (nth d 3 ""))
        :io (desc-type a)
        nil))))


(defn- runtime-types
  "Structures and enumerations that generated code registered at load time,
  including those written as Lean source and those of CLI-generated
  namespaces."
  []
  (into {}
        (for [[k {:keys [kind module fields ctors tag-key]}] (runtime/registered-types)]
          [k (case kind
               :struct {:kind :struct :module module
                        :fields (mapv (fn [[f _ d]] [(symbol (name f)) (desc-type d)]) fields)}
               :enum {:kind :enum :module module :ctors (mapv #(symbol (name %)) ctors)}
               :sum (cond-> {:kind :sum :module module
                             :ctors (mapv (fn [{:keys [name fields]}]
                                            {:name (symbol (clojure.core/name name))
                                             :fields (mapv (fn [[f _ d]] [(symbol (clojure.core/name f)) (desc-type d)]) fields)})
                                          ctors)}
                      tag-key (assoc :tag-key tag-key)))])))


(def ^:dynamic *preferred-module-prefix*
  "Among types of the same short name, the one whose module starts with this
  prefix (the deflean modules of one Clojure namespace)."
  nil)


(defn- resolve-entry
  "The `[full-name entry]` of the registered type named `t`, or nil."
  [t]
  (let [s (dsl/ident t)
        all (merge-with (fn [rt dsl]
                          (if-let [tk (:tag-key rt)]
                            (assoc dsl :tag-key tk)
                            dsl))
                        (runtime-types) @types)]
    (if-let [direct (get all s)]
      [s direct]
      (let [hits (distinct (keep (fn [[k v]] (when (str/ends-with? k (str "." s)) (assoc v :name k))) all))
            preferred (when *preferred-module-prefix*
                        (filter #(some-> (:module %) (str/starts-with? *preferred-module-prefix*)) hits))
            [hits names] (if (= 1 (count (set (map :name preferred))))
                           [preferred (set (map :name preferred))]
                           [hits (set (map :name hits))])]
        (case (count names)
          0 nil
          1 (let [hit (first hits)] [(:name hit) (dissoc hit :name)])
          (throw (ex-info (str "leanfran.types: type " t " is ambiguous among " (str/join ", " (sort names)))
                          {:type t :names names})))))))


(defn- entry
  "The registered type named `t`: by full Lean name, or by the last components
  when they name one type, or one type in modules under
  `*preferred-module-prefix*`."
  [t]
  (second (resolve-entry t)))


(defn module-of
  "Lean module that defines the structure or enumeration `t`, if registered."
  [t]
  (:module (entry t)))


(defn- lookup-with-name
  [t]
  (or (resolve-entry t)
      (throw (ex-info (str "leanfran.types: unknown type " t) {:type t}))))


(defn- lookup
  [t]
  (second (lookup-with-name t)))


(defn- head-of
  "The head of a type application, with `Clj.Map` and `Clj.Set` as `Map` and
  `Set`."
  [h]
  ({'Clj.Map 'Map 'Clj.Set 'Set} h h))


(defn- unsupported
  [t]
  (throw (ex-info (str "leanfran.types: type " (pr-str t) " has no Clojure value form") {:type t})))


#?(:clj (do (def ^:private big-nat
              (gen/one-of [(gen/fmap #(+ (bigint Long/MAX_VALUE) 1 %) gen/nat)
                           (gen/elements [2147483647 2147483648 4294967295 4294967296 9007199254740991 9007199254740992 9007199254740993
                                          9223372036854775806 9223372036854775807 9223372036854775808N 18446744073709551616N])]))


            (def ^:private big-neg
              (gen/one-of [(gen/fmap #(- (bigint Long/MIN_VALUE) 1 %) gen/nat)
                           (gen/elements [-2147483648 -2147483649 -4294967296 -9007199254740993 -9223372036854775807 -9223372036854775808
                                          -9223372036854775809N])]))


            (def ^:private gen-float
              (gen/frequency [[4 (gen/double* {:NaN? false :infinite? false})]
                              [1 (gen/elements [0.0 -0.0 1.0 -1.0 0.5 ##NaN ##Inf ##-Inf Double/MIN_VALUE Double/MAX_VALUE
                                                9007199254740991.0 9007199254740992.0 -9007199254740992.0 9007199254740994.0])]]))


            (defn- gen-uint
              [greatest]
              (gen/frequency [[4 (gen/fmap bigint (gen/large-integer* {:min 0 :max (min Long/MAX_VALUE greatest)}))]
                              [1 (gen/elements (map bigint [0 1 (quot greatest 2) (inc' (quot greatest 2)) (dec' greatest) greatest]))]])))
   :cljs (do
           (def ^:private big-nat (gen/elements [(js/BigInt "9007199254740993") (runtime/u64-lit -1)]))
           (def ^:private big-neg (gen/fmap - big-nat))
           (def ^:private gen-float (gen/double* {}))
           (defn- gen-uint
             [hi]
             (gen/one-of [(gen/choose 0 (min hi 2147483647)) (gen/elements [0 1 hi])]))))


(defn- gen-items
  "Vectors of the values of `g`, some of which hold few values several times."
  [g]
  (gen/frequency [[3 (gen/vector g)]
                  [1 (gen/bind (gen/vector g 1 3) #(gen/vector (gen/elements %)))]]))


(def ^:dynamic *big-ints*
  "Whether `gen` mixes in integers on the bounds of `Long`, and beyond."
  true)


#?(:clj (do (def ^:private uint-max
              '{UInt8 255 UInt16 65535 UInt32 4294967295 UInt64 18446744073709551615 USize 18446744073709551615})


            (def ^:private sint-bounds
              '{Int8 [-128 127]
                Int16 [-32768 32767]
                Int32 [-2147483648 2147483647]
                Int64 [-9223372036854775808 9223372036854775807]
                ISize [-9223372036854775808 9223372036854775807]})


            (defn- gen-sint
              [[lo hi]]
              (gen/frequency [[4 (gen/large-integer* {:min lo :max hi})]
                              [1 (gen/elements [lo (inc lo) -1 0 1 (dec hi) hi])]])))
   :cljs (do
           (def ^:private uint-max {'UInt8 255 'UInt16 65535 'UInt32 4294967295 'UInt64 (runtime/u64-lit -1) 'USize (runtime/u64-lit -1)})
           (def ^:private sint-bounds
             (let [wide [(js/BigInt "-9223372036854775808") (js/BigInt "9223372036854775807")]]
               {'Int8 [-128 127] 'Int16 [-32768 32767] 'Int32 [-2147483648 2147483647] 'Int64 wide 'ISize wide}))
           (defn- gen-sint
             [[lo hi]]
             (gen/one-of [(gen/choose (max lo -2147483648) (min hi 2147483647)) (gen/elements [lo -1 0 1 hi])]))))


(def ^:private builtin-types
  '#{Nat Int Bool String Char Float ByteArray Unit UInt8 UInt16 UInt32 UInt64 USize Int8 Int16 Int32 Int64 ISize _})


(defn- field-types
  [{:keys [kind fields ctors]}]
  (case kind
    :struct (map second fields)
    :sum (mapcat #(map second (:fields %)) ctors)
    :enum nil))


(defn- referenced-names
  "Full names of registered types referenced directly by Lean type expression `t`."
  [t]
  (cond
    (symbol? t)
    (if (contains? builtin-types t)
      #{}
      (if-let [[nm _] (resolve-entry t)] #{nm} #{}))

    (seq? t)
    (let [[head a b] t]
      (case (head-of head)
        (List Array Option Set) (referenced-names a)
        (Prod Map) (into (referenced-names a) (referenced-names b))
        Field1 (referenced-names b)
        RuntimeSubtype (referenced-names (desc-type a))
        #{}))

    :else #{}))


(defn- children-of
  [nm]
  (when-let [[_ e] (resolve-entry (symbol nm))]
    (into #{} (mapcat referenced-names) (field-types e))))


(defn- self-reachable?
  [start]
  (loop [todo (vec (children-of start)) seen #{}]
    (if-let [nm (peek todo)]
      (cond
        (= nm start) true
        (contains? seen nm) (recur (pop todo) seen)
        :else (recur (into (pop todo) (children-of nm)) (conj seen nm)))
      false)))


(defn- cyclic-names
  "Set of full names of registered types reachable from `t` that participate in
  a direct or mutual recursion cycle."
  [t]
  (let [reachable (loop [todo (vec (referenced-names t)) seen #{}]
                    (if-let [nm (peek todo)]
                      (if (contains? seen nm)
                        (recur (pop todo) seen)
                        (recur (into (pop todo) (children-of nm)) (conj seen nm)))
                      seen))]
    (into #{} (filter self-reachable?) reachable)))


(defn- reaches-any?
  "Whether Lean type `t` reaches any type in `targets` without stopping at containers."
  [t targets]
  (if (empty? targets)
    false
    (loop [todo (vec (referenced-names t)) seen #{}]
      (if-let [nm (peek todo)]
        (cond
          (contains? targets nm) true
          (contains? seen nm) (recur (pop todo) seen)
          :else (let [nexts (when-let [[_ e] (resolve-entry (symbol nm))]
                              (mapcat referenced-names (field-types e)))]
                  (recur (into (pop todo) nexts) (conj seen nm))))
        false))))


(defn- direct-reaches-any?
  "Whether Lean type `t` requires a value of any type in `targets` without
  passing through an emptyable container (`List`, `Array`, `Option`, `Map`, `Set`)."
  [t targets seen]
  (cond
    (symbol? t)
    (if (contains? builtin-types t)
      false
      (if-let [[nm e] (resolve-entry t)]
        (cond
          (contains? targets nm) true
          (contains? seen nm) false
          :else (case (:kind e)
                  :enum false
                  :struct (some #(direct-reaches-any? (second %) targets (conj seen nm)) (:fields e))
                  :sum (every? (fn [c] (some #(direct-reaches-any? (second %) targets (conj seen nm)) (:fields c)))
                               (:ctors e))))
        false))

    (seq? t)
    (let [[head a b] t]
      (case (head-of head)
        Prod (or (direct-reaches-any? a targets seen) (direct-reaches-any? b targets seen))
        Field1 (direct-reaches-any? b targets seen)
        RuntimeSubtype (direct-reaches-any? (desc-type a) targets seen)
        false))

    :else false))


(def ^:private gen-char
  "Characters that are one `char`: ASCII, and others of which a program may
  treat each in its own way."
  (gen/frequency [[9 gen/char-ascii]
                  [1 (gen/elements [\u0000 \newline \formfeed \u00DF \u00E9 \u0130 \u0301 \u3042 \u3000 \uFF61])]
                  [1 (gen/fmap char (gen/one-of [(gen/choose 0x80 0xD7FF) (gen/choose 0xE000 0xFFFF)]))]]))


(def ^:private gen-string
  "Strings of `gen-char` and of characters above U+FFFF, which are two `char`s."
  (gen/fmap #(apply str %)
            (gen/vector (gen/frequency [[9 gen-char]
                                        [1 (gen/fmap #?(:clj #(String. (Character/toChars (int %))) :cljs #(js/String.fromCodePoint %))
                                                     (gen/one-of [(gen/elements [0x1F600 0x10400])
                                                                  (gen/choose 0x10000 0x10FFFF)]))]]))))


(defn- fin-bound
  [t]
  (when (and (seq? t) (= 'Fin (first t)) (integer-value? (second t))) (second t)))


(defn- tagged
  "The map of a constructor of a sum type, as the generated code passes it."
  [ctor]
  (field-key ctor))


(defn- subtype-passes?
  [base-desc decider v]
  (try
    (not (zero? (long (decider (runtime/from-clj base-desc v)))))
    (catch #?(:clj IllegalArgumentException :cljs :default) _ false)))


(defn- gen*
  [t cyclic depth]
  (let [rec-arg? (fn [x] (reaches-any? x cyclic))
        bounded (fn [g] (gen/resize 3 g))]
    (cond
      (symbol? t)
      (case t
        Nat (if *big-ints* (gen/frequency [[9 gen/nat] [1 big-nat]]) gen/nat)
        Int (if *big-ints* (gen/frequency [[9 gen/small-integer] [1 big-nat] [1 big-neg]]) gen/small-integer)
        Bool gen/boolean
        String gen-string
        Char gen-char
        Float gen-float
        ByteArray (gen/fmap #(runtime/to-clj :bytes %) (gen/vector (gen/choose 0 255)))
        Unit (gen/return nil)
        (UInt8 UInt16 UInt32 UInt64 USize) (gen-uint (uint-max t))
        (Int8 Int16 Int32 Int64 ISize) (gen-sint (sint-bounds t))
        (let [[nm {:keys [kind fields ctors tag-key] :or {tag-key :tag}}] (lookup-with-name t)
              in-cycle? (contains? cyclic nm)
              next-depth (if in-cycle? (dec (long depth)) depth)
              gen-fields (fn [fs]
                           (apply gen/hash-map
                                  (mapcat (fn [[f ft]] [(field-key f) (gen* ft cyclic next-depth)]) fs)))]
          (case kind
            :struct (gen-fields fields)
            :enum (gen/elements (mapv field-key ctors))
            :sum (let [base (when (and in-cycle? (<= (long depth) 0))
                              (seq (remove (fn [c] (some #(direct-reaches-any? (second %) cyclic #{}) (:fields c))) ctors)))
                       choices (or base ctors)]
                   (gen/one-of (for [{:keys [name fields]} choices]
                                 (gen/fmap #(assoc % tag-key (tagged name)) (gen-fields fields))))))))

      (seq? t)
      (let [[head a b] t
            head (head-of head)]
        (case head
          List (if (and (<= (long depth) 0) (rec-arg? a))
                 (gen/return '())
                 (let [g (gen* a cyclic depth)]
                   (gen/fmap #(apply list %) (if (rec-arg? a) (bounded (gen/vector g)) (gen-items g)))))
          Array (if (and (<= (long depth) 0) (rec-arg? a))
                  (gen/return [])
                  (let [g (gen* a cyclic depth)]
                    (if (rec-arg? a) (bounded (gen/vector g)) (gen-items g))))
          Option (if (and (seq? a) (= 'Option (first a)))
                   (unsupported t)
                   (if (and (<= (long depth) 0) (rec-arg? a))
                     (gen/return nil)
                     (gen/one-of [(gen/return nil) (gen* a cyclic depth)])))
          Prod (gen/tuple (gen* a cyclic depth) (gen* b cyclic depth))
          Map (if (and (<= (long depth) 0) (or (rec-arg? a) (rec-arg? b)))
                (gen/return {})
                (let [g (gen/map (gen* a cyclic depth) (gen* b cyclic depth))]
                  (if (or (rec-arg? a) (rec-arg? b)) (bounded g) g)))
          Set (if (and (<= (long depth) 0) (rec-arg? a))
                (gen/return #{})
                (let [g (gen/set (gen* a cyclic depth))]
                  (if (rec-arg? a) (bounded g) g)))
          Fin (if-let [n (fin-bound t)] #?(:clj (gen/one-of [(gen/choose 0 (dec n)) (gen/elements [0 (dec n)])])
                                           :cljs (gen-uint (runtime/to-clj :nat (runtime/lean_nat_pred (js/BigInt n))))) (unsupported t))
          Field1 (gen/fmap (fn [v] {a v}) (gen* b cyclic depth))
          RuntimeSubtype (gen/such-that #(subtype-passes? a b %) (gen* (desc-type a) cyclic depth) 100)
          (unsupported t)))

      :else (unsupported t))))


(defn gen
  "test.check generator of the Clojure values of the Lean type `t`. Integers
  include values on the bounds of `Long` and beyond while `*big-ints*` is true."
  [t]
  (let [cyclic (cyclic-names t)]
    (if (empty? cyclic)
      (gen* t #{} 0)
      (gen/sized (fn [size] (gen* t cyclic (min 3 (quot (+ (long size) 2) 2))))))))


#?(:clj (defn- smaller-int
          "The integers nearer to 0 than `x`, the nearest to 0 first, then the first
  ones below it."
          [x]
          (when-not (zero? x)
            (let [toward (if (neg? x) + -)
                  magnitude (if (neg? x) (- (bigint x)) (bigint x))
                  sign (if (neg? x) - identity)
                  normal (if (instance? Long x) long identity)]
              (distinct
                (map normal
                     (concat (map #(toward (bigint x) (sign (sign %)))
                                  (take-while pos? (iterate #(quot % 2) magnitude)))
                             (map #(toward (bigint x) %) (filter #(< % magnitude) (range 2 17)))))))))
   :cljs (defn- smaller-int
           [x]
           (let [n (js/BigInt x)]
             (map #(runtime/to-clj :int (- n %))
                  (take-while #(not= (js/BigInt 0) %) (iterate #(/ % (js/BigInt 2)) n))))))


(defn- shorter
  "The vectors that `xs` without some of its items leaves, the shortest first."
  [xs]
  (let [n (count xs)]
    (for [size (take-while pos? (iterate #(quot % 2) n))
          i (range 0 n size)]
      (into (subvec xs 0 i) (subvec xs (min n (+ i size)))))))


(declare smaller)


(defn- smaller-at
  "The versions of the vector `xs` with one item replaced by a smaller one, given
  the type of each item."
  [ts xs]
  (for [[i t] (map-indexed vector ts) x (smaller t (xs i))]
    (assoc xs i x)))


(defn- smaller-items
  [t xs]
  (concat (shorter xs) (smaller-at (repeat (count xs) t) xs)))


(defn- smaller-fields
  [fields m]
  (for [[f ft] fields
        :let [k (field-key f)]
        x (smaller ft (get m k))]
    (assoc m k x)))


(defn smaller
  "The Clojure values of the Lean type `t` that are simpler than its value `x`,
  from which shrinking takes the first that fails: integers nearer to 0, shorter
  collections and strings, `false`, earlier constructors, and values with such
  parts."
  [t x]
  (cond
    (symbol? t)
    (case t
      (Nat Int UInt8 UInt16 UInt32 UInt64 USize Int8 Int16 Int32 Int64 ISize) (smaller-int x)
      Bool (when x [false])
      String (map #(apply str %)
                  (smaller-items 'Char #?(:clj (mapv #(let [s (String. (Character/toChars (int %)))]
                                                        (if (= 1 (count s)) (first s) s))
                                                     (iterator-seq (.iterator (.codePoints ^String x))))
                                          :cljs (vec (js/Array.from x)))))



      Char (when-not (= \a x) (if (or (char? x) (= "😀" x)) [\a] [\a "😀"]))
      Float #?(:clj (when (and (Double/isFinite x) (not (zero? (double x))))
                      (let [whole (bigint x)]
                        (map double (distinct (concat [0N] (when-not (== x whole) [whole]) (smaller-int whole))))))
               :cljs (when (and (js/Number.isFinite x) (not (zero? x))) (cons 0 (smaller-int (js/Math.trunc x)))))



      (ByteArray Unit) nil
      (let [{:keys [kind fields ctors tag-key] :or {tag-key :tag}} (lookup t)]
        (case kind
          :struct (smaller-fields fields x)
          :enum (take-while #(not= x %) (map field-key ctors))
          :sum (let [tags (map (comp tagged :name) ctors)
                     cur (get x tag-key)]
                 (concat (for [[tag ctor] (map vector tags ctors)
                               :while (not= tag cur)
                               :when (empty? (:fields ctor))]
                           {tag-key tag})
                         (smaller-fields (:fields (first (filter #(= cur (tagged (:name %))) ctors))) x))))))

    (seq? t)
    (let [[head a b] t]
      (case (head-of head)
        List (map #(apply list %) (smaller-items a (vec x)))
        Array (smaller-items a x)
        Option (when-not (nil? x) (cons nil (smaller a x)))
        Prod (smaller-at [a b] x)
        Map (map #(into {} %) (concat (shorter (vec x))
                                      (for [[k v] x v (smaller b v)] (assoc x k v))))
        Set (map set (shorter (vec x)))
        Fin (smaller-int x)
        Field1 (map (fn [v] {a v}) (smaller b (get x a)))
        RuntimeSubtype (filter #(subtype-passes? a b %) (smaller (desc-type a) x))
        nil))

    :else nil))


(defn- native-bytes?
  [x]
  #?(:clj (bytes? x) :cljs (instance? js/Uint8Array x)))


(defn valid?
  "Whether `x` is a Clojure value of the Lean type `t`, telling lists from
  vectors as the generated code does."
  [t x]
  (cond
    (symbol? t)
    (case t
      Nat (and (integer-value? x) (not (neg? x)))
      Int (integer-value? x)
      Bool (boolean? x)
      String (and (string? x) (dsl/unicode? x))
      Char (and #?(:clj (char? x) :cljs (and (string? x) (= 1 (.-length (js/Array.from x)))))
                (dsl/unicode? x))
      Float (double? x)
      ByteArray (or (native-bytes? x)
                    (and (vector? x) (every? #(valid? 'UInt8 %) x)))
      Unit (nil? x)
      (UInt8 UInt16 UInt32 UInt64 USize) (and (integer-value? x) (<= 0 x (uint-max t)))
      (Int8 Int16 Int32 Int64 ISize) (let [[lo hi] (sint-bounds t)] (and (integer-value? x) (<= lo x hi)))
      (let [{:keys [kind fields ctors tag-key] :or {tag-key :tag}} (lookup t)
            valid-fields (fn [fields m] (every? (fn [[f ft]] (valid? ft (get m (field-key f)))) fields))]
        (case kind
          :struct (and (map? x)
                       (not (record? x))
                       (= (set (map (comp field-key first) fields)) (set (keys x)))
                       (valid-fields fields x))
          :enum (contains? (set (map field-key ctors)) x)
          :sum (and (map? x)
                    (not (record? x))
                    (some (fn [{:keys [name fields]}]
                            (and (= (tagged name) (get x tag-key))
                                 (= (set (cons tag-key (map (comp field-key first) fields))) (set (keys x)))
                                 (valid-fields fields x)))
                          ctors)
                    true))))

    (seq? t)
    (let [[head a b] t
          head (head-of head)]
      (case head
        List (and (seq? x) (every? #(valid? a %) x))
        Array (and (vector? x) (every? #(valid? a %) x))
        Option (or (nil? x) (valid? a x))
        Prod (and (vector? x) (= 2 (count x)) (valid? a (first x)) (valid? b (second x)))
        Map (and (map? x) (every? (fn [[k v]] (and (valid? a k) (valid? b v))) x))
        Set (and (set? x) (every? #(valid? a %) x))
        Fin (if-let [n (fin-bound t)] (and (integer-value? x) (<= 0 x) (< x n)) (unsupported t))
        Field1 (and (map? x) (not (record? x)) (= #{a} (set (keys x))) (valid? b (get x a)))
        RuntimeSubtype (and (valid? (desc-type a) x) (subtype-passes? a b x))
        (unsupported t)))

    :else (unsupported t)))


(defn same?
  "Whether the Clojure values `a` and `b` stand for one Lean value: `=`, where
  `##NaN` is itself and `0.0` is not `-0.0`."
  [a b]
  (cond
    (and (or (native-bytes? a) (native-bytes? b)) (valid? 'ByteArray a) (valid? 'ByteArray b)) (= (runtime/from-clj :bytes a) (runtime/from-clj :bytes b))
    (and (double? a) (double? b)) #?(:clj (.equals ^Double a b) :cljs (js/Object.is a b))
    (and (sequential? a) (sequential? b)) (and (= (count a) (count b)) (every? true? (map same? a b)))
    (and (map? a) (map? b)) (or (and (= a b) (not-any? double? (tree-seq coll? seq a)))
                                (and (= (count a) (count b))
                                     (every? (fn [[k x]] (some (fn [[l y]] (and (same? k l) (same? x y))) b)) a)))
    (and (set? a) (set? b)) (and (= (count a) (count b)) (every? (fn [x] (some #(same? x %) b)) a))
    :else (= a b)))


(defn- option-type?
  [t]
  (and (seq? t) (= 'Option (head-of (first t)))))


(defn- malli-field-entry
  [schema-of k ft]
  (if (option-type? ft)
    [k {:optional true} (schema-of ft)]
    [k (schema-of ft)]))


(defn- malli-entry-schema
  [schema-of {:keys [kind fields ctors tag-key] :or {tag-key :tag}}]
  (let [entries (fn [fs] (map (fn [[f ft]] (malli-field-entry schema-of (field-key f) ft)) fs))]
    (case kind
      :struct (into [:map {:closed true}] (entries fields))
      :enum (into [:enum] (map field-key ctors))
      :sum (into [:multi {:dispatch tag-key}]
                 (for [{:keys [name fields]} ctors]
                   [(tagged name) (into [:map {:closed true} [tag-key [:= (tagged name)]]] (entries fields))])))))


(def ^:private integer-schema
  #?(:clj 'integer? :cljs [:fn {:json-schema {:type "integer"}} runtime/integer-value?]))


(defn- malli-schema*
  [t cyclic]
  (cond
    (= '_ t) :any

    (symbol? t)
    (case t
      Nat [:and integer-schema [:>= 0]]
      Int integer-schema
      Bool :boolean
      String #?(:clj [:and :string [:re #"\A\P{Cs}*\z"]] :cljs [:and :string [:fn dsl/unicode?]])
      Char #?(:clj [:and 'char? [:fn dsl/unicode?]]
              :cljs [:and :string [:fn #(valid? 'Char %)]])
      Float :double
      ByteArray [:fn {:json-schema {:type "array" :items {:type "integer" :minimum 0 :maximum 255}}}
                 #(valid? 'ByteArray %)]
      Unit :nil
      (UInt8 UInt16 UInt32 UInt64 USize) [:and integer-schema [:>= 0] [:<= (uint-max t)]]
      (Int8 Int16 Int32 Int64 ISize) (let [[lo hi] (sint-bounds t)] [:and integer-schema [:>= lo] [:<= hi]])
      (let [[nm e] (lookup-with-name t)]
        (if (contains? cyclic nm)
          [:ref nm]
          (malli-entry-schema #(malli-schema* % cyclic) e))))

    (seq? t)
    (let [[head a b] t
          head (head-of head)]
      (case head
        List [:and 'seq? [:sequential (malli-schema* a cyclic)]]
        Array [:vector (malli-schema* a cyclic)]
        Option (if (and (seq? a) (= 'Option (first a)))
                 (unsupported t)
                 [:maybe (malli-schema* a cyclic)])
        Prod [:tuple (malli-schema* a cyclic) (malli-schema* b cyclic)]
        Map [:map-of (malli-schema* a cyclic) (malli-schema* b cyclic)]
        Set [:set (malli-schema* a cyclic)]
        Fin (if-let [n (fin-bound t)] [:and integer-schema [:>= 0] [:< n]] (unsupported t))
        Field1 [:map {:closed true} (malli-field-entry #(malli-schema* % cyclic) a b)]
        RuntimeSubtype [:and (malli-schema* (desc-type a) cyclic)
                        [:fn {:error/message (str "invariant violated: " (nth t 3 ""))}
                         #(subtype-passes? a b %)]]
        (unsupported t)))

    :else (unsupported t)))


(defn clantic-schema
  "Clantic data schema for a Lean DSL type or generated descriptor.
  Runtime predicates remain checks of the generated function."
  [t]
  (letfn [(schema
            [t seen]
            (cond
              (or (keyword? t) (vector? t)) (schema (or (desc-type t) (unsupported t)) seen)
              (symbol? t)
              (case t
                Nat [:and :int [:>= 0]]
                Int :int
                Bool :boolean
                (String Char) :string
                Float :double
                Unit :nil
                ByteArray [:vector (schema 'UInt8 seen)]
                (UInt8 UInt16 UInt32 UInt64 USize) [:and :int [:>= 0] [:<= (uint-max t)]]
                (Int8 Int16 Int32 Int64 ISize) (let [[lo hi] (sint-bounds t)] [:and :int [:>= lo] [:<= hi]])
                (let [[nm {:keys [kind fields ctors tag-key] :or {tag-key :tag}}] (lookup-with-name t)
                      entries (fn [fs] (map (fn [[k ft]] [(field-key k) (schema ft (conj seen nm))]) fs))]
                  (when (contains? seen nm) (unsupported t))
                  (case kind
                    :struct (into [:map] (entries fields))
                    :enum (into [:enum] (map field-key ctors))
                    :sum (into [:or] (for [{:keys [name fields]} ctors]
                                       (into [:map [tag-key [:enum (tagged name)]]] (entries fields)))))))
              (seq? t)
              (let [[h a b] t
                    sub #(schema % seen)]
                (case (head-of h)
                  (List Array) [:vector (sub a)]
                  Option [:nullable (sub a)]
                  Prod [:tuple (sub a) (sub b)]
                  Map [:map-of (sub a) (sub b)]
                  Set [:set (sub a)]
                  Fin [:and :int [:>= 0] [:< (or (fin-bound t) (unsupported t))]]
                  Field1 [:map [a (sub b)]]
                  RuntimeSubtype (sub a)
                  (unsupported t)))
              :else (unsupported t)))]
    (schema t #{})))


(defn malli-schema
  "malli schema of the Clojure values of the Lean type `t`, as data."
  [t]
  (let [cyclic (cyclic-names t)]
    (if (empty? cyclic)
      (malli-schema* t #{})
      (let [registry (into {}
                           (for [nm cyclic
                                 :let [[_ e] (lookup-with-name (symbol nm))]]
                             [nm (malli-entry-schema #(malli-schema* % cyclic) e)]))]
        [:schema {:registry registry} (malli-schema* t cyclic)]))))


(def binder-parts
  "The parts of a `leanfran.typed` binder vector `[x T ... & xs (List T)]`:
  `:params`, the `[name type]` pairs of the fixed parameters, `:rest`, the pair
  after `&`, `:type-params`, the binder lists (`(implicit α Type)`,
  `(inst (BEq α))`) that are not Clojure parameters, `:type-vars`, the names
  they bind, and `:args`, the Clojure argument vector."
  registry/binder-parts)


(defn- with-vars
  "`f` of a type whose type variables `vars` stand for any value."
  [f vars _ t]
  (f (walk/postwalk #(if (and (symbol? %) (contains? vars %)) '_ %) t)))


(defn fn-schema
  "malli function schema of a `leanfran.typed/defn` or generated Lean var, for
  `malli.core/=>`: `[:=> [:cat T ...] R]`, or `[:function ...]` of one per
  arity. Type variables become `:any`."
  [v]
  (let [m #?(:clj (meta v) :cljs (runtime/descriptor v))]
    (if-let [arities (:arities (:lean/sig m))]
      (let [schemas (for [{:keys [binders ret]} arities
                          :let [{:keys [params rest type-vars]} (binder-parts binders)
                                s (partial with-vars malli-schema type-vars :any)]]
                      [:=> (cond-> (into [:cat] (map (comp s second) params))
                             rest (conj [:* (s (second (second rest)))]))
                       (s ret)])]
        (if (= 1 (count schemas)) (first schemas) (into [:function] schemas)))
      (if (contains? m :lean/params)
        [:=> (into [:cat] (map (comp malli-schema desc-type) (:lean/params m)))
         (malli-schema (desc-type (:lean/result m)))]
        [:function]))))


(defn kondo-type
  "clj-kondo type of the Clojure values of the Lean type `t`."
  [t]
  (cond
    (= '_ t) :any

    (symbol? t)
    (case t
      Nat :nat-int
      Int :int
      Bool :boolean
      String :string
      Char :char
      Float :double
      ByteArray :any
      Unit :nil
      (UInt8 UInt16 UInt32 UInt64 USize) :nat-int
      (Int8 Int16 Int32 Int64 ISize) :int
      (case (:kind (lookup t))
        (:struct :sum) :map
        :enum :keyword))

    (seq? t)
    (let [[head a] t
          head (head-of head)]
      (case head
        List :seq
        Array :vector
        Prod :vector
        Map :map
        Set :set
        Fin :nat-int
        Field1 :map
        RuntimeSubtype (kondo-type (desc-type a))
        Option (if (and (seq? a) (= 'Option (first a)))
                 (unsupported t)
                 (keyword "nilable" (name (kondo-type a))))
        (unsupported t)))

    :else (unsupported t)))


#?(:clj (do (defn kondo-config
              "clj-kondo `:type-mismatch` config of the `leanfran.typed/defn` and generated
  Lean functions in the namespaces `nss`."
              [nss]
              {:linters
               {:type-mismatch
                {:namespaces
                 (into (sorted-map)
                       (for [ns nss]
                         [(ns-name ns)
                          (into (sorted-map)
                                (for [[sym v] (ns-interns ns)
                                      :let [m (meta v)
                                            arities (:arities (:lean/sig m))
                                            gen-params (:lean/params m)]
                                      :when (or arities (some? gen-params))]
                                  [sym {:arities
                                        (if arities
                                          (into {}
                                                (for [{:keys [binders ret]} arities
                                                      :let [{:keys [params rest type-vars]} (binder-parts binders)
                                                            k (partial with-vars kondo-type type-vars :any)
                                                            args (mapv (comp k second) params)]]
                                                  (if rest
                                                    [:varargs {:args (conj args {:op :rest :spec (k (second (second rest)))})
                                                               :min-arity (count params)
                                                               :ret (k ret)}]
                                                    [(count params) {:args args :ret (k ret)}])))
                                          {(count gen-params)
                                           {:args (mapv (comp kondo-type desc-type) gen-params)
                                            :ret (kondo-type (desc-type (:lean/result m)))}})}]))]))}}})


            (defn write-kondo-config!
              "Write `kondo-config` of `nss` to `.clj-kondo/leanfran/types/config.edn`,
  where clj-kondo picks it up."
              [nss]
              (let [f (io/file ".clj-kondo" "leanfran" "types" "config.edn")]
                (io/make-parents f)
                (spit f (with-out-str (pprint/pprint (kondo-config nss))))
                (str f)))))
