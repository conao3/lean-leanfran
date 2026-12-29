(ns leanfran.runtime
  "Runtime for Clojure code generated from Lean IR.

  Functions named `lean_*` implement the C symbols of Lean's `@[extern]`
  declarations, so generated code calls `leanfran.runtime/<C symbol>`.
  On JavaScript, Nat, Int and 64-bit words use BigInt. Narrow words,
  code points, booleans and floats use Number. Strings use UTF-8 offsets.

  JVM value representation:

  - `Nat` / `Int`: `Long`, or `clojure.lang.BigInt` when it does not fit
  - `UInt8`..`UInt32`, `Char`, `Bool`, enumerations: `Long`
  - `UInt64` / `USize`: `Long` holding the 64-bit pattern
  - `Float`: `Double`
  - `String`: `java.lang.String` (positions are UTF-8 byte offsets)
  - `Array`: persistent vector
  - nullary constructors: `Long` (the constructor index)
  - other constructors: `Ctor`
  - closures: `Closure`"
  (:refer-clojure :exclude [apply trampoline])
  (:require
    [clojure.string :as str])
  #?(:cljs
     (:require-macros
       [leanfran.numeric :refer [fixed]]
       [leanfran.runtime :refer [check-symbols! bridge]]))
  #?(:clj
     (:import
       (clojure.lang
         BigInt)
       (java.nio.charset
         StandardCharsets))))


#?(:clj
   (do
     (set! *warn-on-reflection* true)


     ;; Objects

     (definterface ICtor
       (^long getTag [])
       (setTag [^long t])
       (objs [])
       (scalars []))


     (deftype Ctor
       [^:unsynchronized-mutable ^long tag os ss]

       ICtor

       (getTag [_] tag)


       (setTag [_ t] (set! tag t))


       (objs [_] os)


       (scalars [_] ss))


     (defmethod print-method Ctor [^Ctor c ^java.io.Writer w]
       (.write w "#lean/ctor ")
       (print-method (into [(.getTag c)] ^objects (.objs c)) w))


     (defn ctor
       [tag nobjs ssize & objs]
       (let [os (object-array nobjs)]
         (loop [i 0 xs objs]
           (when xs
             (aset os i (first xs))
             (recur (inc i) (next xs))))
         (Ctor. tag os (when (pos? (long ssize)) (object-array ssize)))))


     (defn tag
       ^long [x]
       (if (instance? Ctor x) (.getTag ^Ctor x) (long x)))


     (defn lean_obj_tag_nat
       [x]
       (tag x))


     (defn proj
       [^Ctor x i]
       (aget ^objects (.objs x) (int i)))


     (defn sproj
       [^Ctor x offset]
       (aget ^objects (.scalars x) (int offset)))


     (defn set-obj!
       [^Ctor x i v]
       (aset ^objects (.objs x) (int i) v)
       nil)


     (defn sset!
       [^Ctor x offset v]
       (aset ^objects (.scalars x) (int offset) v)
       nil)


     (defn set-tag!
       [^Ctor x t]
       (.setTag x t)
       nil))
   :cljs
   (do
     (deftype Ctor
       [^:mutable t os ss])
     (defn ctor
       [t n size & xs]
       (let [os (make-array n)]
         (doseq [[i x] (map-indexed vector xs)] (aset os i x))
         (Ctor. t os (make-array size))))
     (defn tag
       [x]
       (if (instance? Ctor x) (.-t x) (js/Number x)))
     (defn lean_obj_tag_nat
       [x]
       (js/BigInt (tag x)))
     (defn proj
       [x i]
       (aget (.-os x) i))
     (defn sproj
       [x i]
       (aget (.-ss x) i))
     (defn set-obj!
       [x i v]
       (aset (.-os x) i v) nil)
     (defn sset!
       [x i v]
       (aset (.-ss x) i v) nil)
     (defn set-tag!
       [x t]
       (set! (.-t x) t) nil)))


(defn unreachable
  []
  (throw (ex-info "leanfran: unreachable code" {})))


;; Closures and tail calls

(declare apply-v)


#?(:clj
   (do
     (deftype Closure
       [f ^long arity args]

       clojure.lang.IFn

       (invoke [this] (apply-v this []))


       (invoke [this a] (apply-v this [a]))


       (invoke [this a b] (apply-v this [a b]))


       (invoke [this a b c] (apply-v this [a b c]))


       (invoke [this a b c d] (apply-v this [a b c d]))


       (applyTo [this xs] (apply-v this (vec xs)))))
   :cljs
   (do
     (deftype Closure
       [f ^long arity args]

       IFn

       (-invoke [this] (apply-v this []))


       (-invoke [this a] (apply-v this [a]))


       (-invoke [this a b] (apply-v this [a b]))


       (-invoke [this a b c] (apply-v this [a b c]))


       (-invoke [this a b c d] (apply-v this [a b c d])))))


(defn closure
  [f arity args]
  (Closure. f arity args))


(deftype TailCall
  [f args])


(defn tail-call
  [f & args]
  (TailCall. f args))


(defn trampoline
  [r]
  (if (instance? TailCall r)
    (recur (clojure.core/apply (.-f ^TailCall r) (.-args ^TailCall r)))
    r))


(deftype Restart
  [args])


(defn restart
  [& args]
  (Restart. (vec args)))


(defn restart?
  [r]
  (instance? Restart r))


(defn restart-arg
  [^Restart r i]
  (nth (.-args r) i))


(defn apply-v
  [f args]
  (if (instance? Closure f)
    (let [^Closure c f
          have (.-args c)
          need (- (.-arity c) (count have))
          n (count args)]
      (cond
        (= n need) (clojure.core/apply (.-f c) (concat have args))
        (< n need) (Closure. (.-f c) (.-arity c) (into have args))
        :else (recur (clojure.core/apply (.-f c) (concat have (subvec args 0 need)))
                     (subvec args need))))
    (clojure.core/apply f args)))


(defn apply
  [f & args]
  (apply-v f (vec args)))


#?(:clj
   (do
     ;; Link check

     (defn check-runtime!
       [syms]
       (let [missing (remove #(ns-resolve 'leanfran.runtime (symbol %)) syms)]
         (when (seq missing)
           (throw (ex-info (str "leanfran: the runtime does not define " (vec missing))
                           {:missing (vec missing)})))))


     (defmacro check-symbols!
       [syms]
       (if (:ns &env)
         (let [resolve-var (requiring-resolve 'cljs.analyzer.api/resolve)
               missing (remove #(resolve-var &env (symbol "leanfran.runtime" %)) syms)]
           (when (seq missing)
             (throw (ex-info (str "leanfran: missing runtime functions " (vec missing)) {:missing missing}))))
         `(check-runtime! ~syms)))


     (defmacro bridge
       [[_ ns-name] [_ function] optional?]
       (if (:ns &env)
         (let [host (if (= ns-name 'clojure.core) 'cljs.core ns-name)
               sym (symbol (str host) (str function))]
           (if ((requiring-resolve 'cljs.analyzer.api/resolve) &env sym)
             sym
             (when-not optional?
               (throw (ex-info (str "leanfran: cannot resolve " sym) {:function sym})))))
         (list (if optional? 'leanfran.runtime/clj-var 'leanfran.runtime/clj-function)
               (list 'quote ns-name) (list 'quote function))))


     (defn case-tag
       [x]
       (long x))


     ;; Nat and Int

     (defn- norm
       [x]
       (if (instance? BigInt x)
         (let [^BigInt b x]
           (if (nil? (.-bipart b)) (.-lpart b) b))
         x))


     (defn- big
       ^java.math.BigInteger [x]
       (biginteger x))


     (defn- bool
       ^long [b]
       (if b 1 0))


     (defn lean_nat_add
       [a b]
       (+' a b))


     (defn lean_nat_sub
       [a b]
       (if (< a b) 0 (norm (-' a b))))


     (defn lean_nat_mul
       [a b]
       (*' a b))


     (defn lean_nat_div
       [a b]
       (if (zero? b) 0 (norm (quot a b))))


     (defn lean_nat_mod
       [a b]
       (if (zero? b) a (norm (rem a b))))


     (defn lean_nat_pow
       [a b]
       (norm (bigint (.pow (big a) (int b)))))


     (defn lean_nat_gcd
       [a b]
       (norm (bigint (.gcd (big a) (big b)))))


     (defn lean_nat_extended_gcd
       [a b]
       (loop [r (num a) s (num 1) t (num 0) last-r (num b) last-s (num 0) last-t (num 1)]
         (if (zero? r)
           (ctor 0 3 0 last-r last-s last-t)
           (let [q (lean_nat_div last-r r)
                 step (fn [last x] (norm (-' last (*' q x))))]
             (recur (step last-r r) (step last-s s) (step last-t t) r s t)))))


     (defn lean_nat_trailing_zeros
       [a]
       (if (zero? a) 0 (.getLowestSetBit (big a))))


     (defn lean_int_trailing_zeros
       [a]
       (lean_nat_trailing_zeros a))


     (defn lean_nat_lcm
       [a b]
       (if (or (zero? a) (zero? b)) 0 (norm (quot (*' a b) (lean_nat_gcd a b)))))


     (defn lean_nat_succ
       [a]
       (+' a 1))


     (defn lean_nat_pred
       [a]
       (if (zero? a) 0 (norm (-' a 1))))


     (defn lean_nat_dec_eq
       [a b]
       (bool (== a b)))


     (defn lean_nat_dec_lt
       [a b]
       (bool (< a b)))


     (defn lean_nat_dec_le
       [a b]
       (bool (<= a b)))


     (defn lean_nat_land
       [a b]
       (norm (bigint (.and (big a) (big b)))))


     (defn lean_nat_lor
       [a b]
       (norm (bigint (.or (big a) (big b)))))


     (defn lean_nat_lxor
       [a b]
       (norm (bigint (.xor (big a) (big b)))))


     (defn lean_nat_shiftl
       [a b]
       (norm (bigint (.shiftLeft (big a) (int b)))))


     (defn lean_nat_shiftr
       [a b]
       (norm (bigint (.shiftRight (big a) (int b)))))


     (defn lean_nat_log2
       [a]
       (if (zero? a) 0 (dec (.bitLength (big a)))))


     (defn lean_nat_to_int
       [a]
       a)


     (defn lean_nat_abs
       [a]
       (norm (if (neg? a) (-' a) a)))


     (defn lean_int_add
       [a b]
       (norm (+' a b)))


     (defn lean_int_sub
       [a b]
       (norm (-' a b)))


     (defn lean_int_mul
       [a b]
       (norm (*' a b)))


     (defn lean_int_neg
       [a]
       (norm (-' a)))


     (defn- int-quot
       "`quot`, which returns `Long/MIN_VALUE` for that by -1."
       [a b]
       (if (= -1 b) (-' a) (quot a b)))


     (defn lean_int_div
       [a b]
       (if (zero? b) 0 (norm (int-quot a b))))


     (defn lean_int_mod
       [a b]
       (if (zero? b) a (norm (rem a b))))


     (defn lean_int_emod
       [a b]
       (if (zero? b) a (norm (mod a (if (neg? b) (-' b) b)))))


     (defn lean_int_ediv
       [a b]
       (if (zero? b) 0 (norm (int-quot (-' a (lean_int_emod a b)) b))))


     (defn lean_int_dec_eq
       [a b]
       (bool (== a b)))


     (defn lean_int_dec_lt
       [a b]
       (bool (< a b)))


     (defn lean_int_dec_le
       [a b]
       (bool (<= a b)))


     (defn lean_int_dec_nonneg
       [a]
       (bool (not (neg? a))))


     (defn lean_int_to_nat
       [a]
       (if (neg? a) 0 a))


     (defn lean_int_neg_succ_of_nat
       [a]
       (norm (-' (-' a) 1)))


     (defn lean_int_to_int
       [a]
       a)


     ;; Fixed-width unsigned integers

     (defn- low64
       ^long [x]
       (if (instance? BigInt x) (.longValue (big x)) (long x)))


     (defn nat-lit
       [^String s]
       (norm (BigInt/fromBigInteger (java.math.BigInteger. s))))
     (def int-lit nat-lit)
     (defn u64-lit
       [^String s]
       (.longValue (java.math.BigInteger. s)))
     (def i64-lit u64-lit)


     (defmacro ^:private def-uint
       [n mask]
       (let [s (fn [op] (symbol (str "lean_uint" n "_" op)))
             m (long mask)]
         `(do
            (defn ~(s "add") [a# b#] (bit-and (unchecked-add (long a#) (long b#)) ~m))
            (defn ~(s "sub") [a# b#] (bit-and (unchecked-subtract (long a#) (long b#)) ~m))
            (defn ~(s "mul") [a# b#] (bit-and (unchecked-multiply (long a#) (long b#)) ~m))
            (defn ~(s "div") [a# b#] (if (zero? b#) 0 (quot (long a#) (long b#))))
            (defn ~(s "mod") [a# b#] (if (zero? b#) a# (rem (long a#) (long b#))))
            (defn ~(s "land") [a# b#] (bit-and (long a#) (long b#)))
            (defn ~(s "lor") [a# b#] (bit-or (long a#) (long b#)))
            (defn ~(s "xor") [a# b#] (bit-xor (long a#) (long b#)))
            (defn ~(s "complement") [a#] (bit-and (bit-not (long a#)) ~m))
            (defn ~(s "neg") [a#] (bit-and (unchecked-negate (long a#)) ~m))
            (defn ~(s "shift_left") [a# b#] (bit-and (bit-shift-left (long a#) (rem (long b#) ~n)) ~m))
            (defn ~(s "shift_right") [a# b#] (unsigned-bit-shift-right (long a#) (rem (long b#) ~n)))
            (defn ~(s "dec_eq") [a# b#] (bool (== (long a#) (long b#))))
            (defn ~(s "dec_lt") [a# b#] (bool (< (long a#) (long b#))))
            (defn ~(s "dec_le") [a# b#] (bool (<= (long a#) (long b#))))
            (defn ~(s "to_nat") [a#] (long a#))
            (defn ~(s "of_nat") [a#] (bit-and (low64 a#) ~m))
            (defn ~(s "to_uint8") [a#] (bit-and (long a#) 0xFF))
            (defn ~(s "to_uint16") [a#] (bit-and (long a#) 0xFFFF))
            (defn ~(s "to_uint32") [a#] (bit-and (long a#) 0xFFFFFFFF))
            (defn ~(s "to_uint64") [a#] (long a#))
            (defn ~(s "to_usize") [a#] (long a#))
            (defn ~(s "to_float") [a#] (double a#)))))


     (def-uint 8 0xFF)
     (def-uint 16 0xFFFF)
     (def-uint 32 0xFFFFFFFF)


     (defn- u64->nat
       [^long a]
       (if (neg? a) (+' (bigint a) 18446744073709551616N) a))


     (defmacro ^:private def-uint64
       [prefix]
       (let [s (fn [op] (symbol (str prefix "_" op)))]
         `(do
            (defn ~(s "add") [a# b#] (unchecked-add (long a#) (long b#)))
            (defn ~(s "sub") [a# b#] (unchecked-subtract (long a#) (long b#)))
            (defn ~(s "mul") [a# b#] (unchecked-multiply (long a#) (long b#)))
            (defn ~(s "div") [a# b#] (if (zero? b#) 0 (Long/divideUnsigned (long a#) (long b#))))
            (defn ~(s "mod") [a# b#] (if (zero? b#) a# (Long/remainderUnsigned (long a#) (long b#))))
            (defn ~(s "land") [a# b#] (bit-and (long a#) (long b#)))
            (defn ~(s "lor") [a# b#] (bit-or (long a#) (long b#)))
            (defn ~(s "xor") [a# b#] (bit-xor (long a#) (long b#)))
            (defn ~(s "complement") [a#] (bit-not (long a#)))
            (defn ~(s "neg") [a#] (unchecked-negate (long a#)))
            (defn ~(s "shift_left") [a# b#] (bit-shift-left (long a#) (Long/remainderUnsigned (long b#) 64)))
            (defn ~(s "shift_right") [a# b#] (unsigned-bit-shift-right (long a#) (Long/remainderUnsigned (long b#) 64)))
            (defn ~(s "dec_eq") [a# b#] (bool (== (long a#) (long b#))))
            (defn ~(s "dec_lt") [a# b#] (bool (neg? (Long/compareUnsigned (long a#) (long b#)))))
            (defn ~(s "dec_le") [a# b#] (bool (not (pos? (Long/compareUnsigned (long a#) (long b#))))))
            (defn ~(s "to_nat") [a#] (u64->nat a#))
            (defn ~(s "of_nat") [a#] (low64 a#))
            (defn ~(s "to_uint8") [a#] (bit-and (long a#) 0xFF))
            (defn ~(s "to_uint16") [a#] (bit-and (long a#) 0xFFFF))
            (defn ~(s "to_uint32") [a#] (bit-and (long a#) 0xFFFFFFFF))
            (defn ~(s "to_uint64") [a#] (long a#))
            (defn ~(s "to_usize") [a#] (long a#))
            (defn ~(s "to_float") [a#] (double (u64->nat a#))))))


     (def-uint64 "lean_uint64")
     (def-uint64 "lean_usize")


     (defn lean_usize_of_nat
       [a]
       (low64 a))


     (defn lean_system_platform_nbits
       [_]
       64)


     (defn lean_uint32_of_nat_mk
       [a]
       (bit-and (low64 a) 0xFFFFFFFF))


     ;; Fixed-width signed integers: Int8/16/32 hold the unsigned two's complement
     ;; bit pattern in a Long; Int64/ISize hold the signed 64-bit Long.

     (defn- f32
       [x]
       (.floatValue (Double/valueOf (double x))))


     (defn- s8
       ^long [a]
       (long (unchecked-byte (long a))))


     (defn- s16
       ^long [a]
       (long (unchecked-short (long a))))


     (defn- s32
       ^long [a]
       (long (unchecked-int (long a))))


     (defmacro ^:private def-sint
       [n mask sext]
       (let [s (fn [op] (symbol (str "lean_int" n "_" op)))
             m (long mask)
             sh (long (dec n))]
         `(do
            (defn ~(s "add") [a# b#] (bit-and (unchecked-add (long a#) (long b#)) ~m))
            (defn ~(s "sub") [a# b#] (bit-and (unchecked-subtract (long a#) (long b#)) ~m))
            (defn ~(s "mul") [a# b#] (bit-and (unchecked-multiply (~sext a#) (~sext b#)) ~m))
            (defn ~(s "div") [a# b#] (let [b# (~sext b#)] (if (zero? b#) 0 (bit-and (quot (~sext a#) b#) ~m))))
            (defn ~(s "mod") [a# b#] (let [a# (~sext a#) b# (~sext b#)] (if (zero? b#) (bit-and a# ~m) (bit-and (rem a# b#) ~m))))
            (defn ~(s "neg") [a#] (bit-and (unchecked-negate (~sext a#)) ~m))
            (defn ~(s "abs") [a#] (let [a# (~sext a#)] (bit-and (if (neg? a#) (unchecked-negate a#) a#) ~m)))
            (defn ~(s "land") [a# b#] (bit-and (long a#) (long b#)))
            (defn ~(s "lor") [a# b#] (bit-or (long a#) (long b#)))
            (defn ~(s "xor") [a# b#] (bit-xor (long a#) (long b#)))
            (defn ~(s "complement") [a#] (bit-and (bit-not (long a#)) ~m))
            (defn ~(s "shift_left") [a# b#] (bit-and (bit-shift-left (long a#) (bit-and (long b#) ~sh)) ~m))
            (defn ~(s "shift_right") [a# b#] (bit-and (bit-shift-right (~sext a#) (bit-and (long b#) ~sh)) ~m))
            (defn ~(s "dec_eq") [a# b#] (bool (== (~sext a#) (~sext b#))))
            (defn ~(s "dec_lt") [a# b#] (bool (< (~sext a#) (~sext b#))))
            (defn ~(s "dec_le") [a# b#] (bool (<= (~sext a#) (~sext b#))))
            (defn ~(s "of_nat") [a#] (bit-and (low64 a#) ~m))
            (defn ~(s "of_int") [a#] (bit-and (low64 a#) ~m))
            (defn ~(s "to_int") [a#] (~sext a#))
            (defn ~(s "to_int8") [a#] (bit-and (~sext a#) 0xFF))
            (defn ~(s "to_int16") [a#] (bit-and (~sext a#) 0xFFFF))
            (defn ~(s "to_int32") [a#] (bit-and (~sext a#) 0xFFFFFFFF))
            (defn ~(s "to_int64") [a#] (~sext a#))
            (defn ~(s "to_isize") [a#] (~sext a#))
            (defn ~(s "to_float") [a#] (double (~sext a#)))
            (defn ~(s "to_float32") [a#] (f32 (double (~sext a#)))))))


     (def-sint 8 0xFF s8)
     (def-sint 16 0xFFFF s16)
     (def-sint 32 0xFFFFFFFF s32)


     (defmacro ^:private def-sint64
       [prefix to-int-name]
       (let [s (fn [op] (symbol (str prefix "_" op)))]
         `(do
            (defn ~(s "add") [a# b#] (unchecked-add (long a#) (long b#)))
            (defn ~(s "sub") [a# b#] (unchecked-subtract (long a#) (long b#)))
            (defn ~(s "mul") [a# b#] (unchecked-multiply (long a#) (long b#)))
            (defn ~(s "div") [a# b#] (let [b# (long b#)] (if (zero? b#) 0 (quot (long a#) b#))))
            (defn ~(s "mod") [a# b#] (let [b# (long b#)] (if (zero? b#) (long a#) (rem (long a#) b#))))
            (defn ~(s "neg") [a#] (unchecked-negate (long a#)))
            (defn ~(s "abs") [a#] (let [a# (long a#)] (if (neg? a#) (unchecked-negate a#) a#)))
            (defn ~(s "land") [a# b#] (bit-and (long a#) (long b#)))
            (defn ~(s "lor") [a# b#] (bit-or (long a#) (long b#)))
            (defn ~(s "xor") [a# b#] (bit-xor (long a#) (long b#)))
            (defn ~(s "complement") [a#] (bit-not (long a#)))
            (defn ~(s "shift_left") [a# b#] (bit-shift-left (long a#) (bit-and (long b#) 63)))
            (defn ~(s "shift_right") [a# b#] (bit-shift-right (long a#) (bit-and (long b#) 63)))
            (defn ~(s "dec_eq") [a# b#] (bool (== (long a#) (long b#))))
            (defn ~(s "dec_lt") [a# b#] (bool (< (long a#) (long b#))))
            (defn ~(s "dec_le") [a# b#] (bool (<= (long a#) (long b#))))
            (defn ~(s "of_nat") [a#] (low64 a#))
            (defn ~(s "of_int") [a#] (low64 a#))
            (defn ~(s to-int-name) [a#] (long a#))
            (defn ~(s "to_int8") [a#] (bit-and (long a#) 0xFF))
            (defn ~(s "to_int16") [a#] (bit-and (long a#) 0xFFFF))
            (defn ~(s "to_int32") [a#] (bit-and (long a#) 0xFFFFFFFF))
            (defn ~(s "to_int64") [a#] (long a#))
            (defn ~(s "to_isize") [a#] (long a#))
            (defn ~(s "to_float") [a#] (double (long a#)))
            (defn ~(s "to_float32") [a#] (f32 (double (long a#)))))))


     (def-sint64 "lean_int64" "to_int_sint")
     (def-sint64 "lean_isize" "to_int")


     (defn lean_bool_to_int8
       [a]
       (long a))


     (defn lean_bool_to_int16
       [a]
       (long a))


     (defn lean_bool_to_int32
       [a]
       (long a))


     (defn lean_bool_to_int64
       [a]
       (long a))


     (defn lean_bool_to_isize
       [a]
       (long a))


     (defn- float->sint
       ^long [^double a ^long lo ^long hi ^long mask]
       (let [v (unchecked-long a)]
         (bit-and (cond (< v lo) lo (> v hi) hi :else v) mask)))


     (defn lean_float_to_int8
       [a]
       (float->sint (double a) -128 127 0xFF))


     (defn lean_float_to_int16
       [a]
       (float->sint (double a) -32768 32767 0xFFFF))


     (defn lean_float_to_int32
       [a]
       (float->sint (double a) -2147483648 2147483647 0xFFFFFFFF))


     (defn lean_float_to_int64
       [a]
       (unchecked-long (double a)))


     (defn lean_float_to_isize
       [a]
       (unchecked-long (double a)))


     (defn lean_float32_to_int8
       [a]
       (float->sint (double (f32 a)) -128 127 0xFF))


     (defn lean_float32_to_int16
       [a]
       (float->sint (double (f32 a)) -32768 32767 0xFFFF))


     (defn lean_float32_to_int32
       [a]
       (float->sint (double (f32 a)) -2147483648 2147483647 0xFFFFFFFF))


     (defn lean_float32_to_int64
       [a]
       (unchecked-long (double (f32 a))))


     (defn lean_float32_to_isize
       [a]
       (unchecked-long (double (f32 a)))))
   :cljs
   (do
     (defn- bool
       [x]
       (if x 1 0))
     (defn case-tag
       [x]
       (js/Number x))
     (defn nat-lit
       [s]
       (js/BigInt s))
     (def int-lit nat-lit)
     (defn u64-lit
       [s]
       (js/BigInt.asUintN 64 (js/BigInt s)))
     (defn i64-lit
       [s]
       (js/BigInt.asIntN 64 (js/BigInt s)))
     (defn- big?
       [x]
       (= "bigint" (js* "typeof ~{}" x)))
     (defn integer-value?
       [x]
       (or (big? x) (js/Number.isSafeInteger x)))
     (defn- external
       [x]
       (let [n (js/Number x)] (if (js/Number.isSafeInteger n) n x)))
     (defn- narrow
       [width x]
       (let [n (if (big? x) (js/Number (js/BigInt.asUintN width x)) x)]
         (if (= width 32) (unsigned-bit-shift-right n 0) (bit-and n (dec (bit-shift-left 1 width))))))
     (defn- signed
       [width x]
       (let [shift (- 32 width)] (bit-shift-right (bit-shift-left x shift) shift)))
     (defn- s8
       [x]
       (signed 8 x))
     (defn- s16
       [x]
       (signed 16 x))
     (defn- s32
       [x]
       (signed 32 x))
     (defn- f32
       [x]
       (js/Math.fround x))
     (defn- big-zero?
       [x]
       (= x (js/BigInt 0)))

     (defn lean_nat_add
       [a b]
       (+ a b))
     (defn lean_nat_sub
       [a b]
       (if (< a b) (js/BigInt 0) (- a b)))
     (defn lean_nat_mul
       [a b]
       (* a b))
     (defn lean_nat_div
       [a b]
       (if (big-zero? b) b (/ a b)))
     (defn lean_nat_mod
       [a b]
       (if (big-zero? b) a (js* "(~{} % ~{})" a b)))
     (defn lean_nat_pow
       [a b]
       (js* "(~{} ** ~{})" a b))
     (defn lean_nat_gcd
       [a b]
       (if (big-zero? b) a (recur b (lean_nat_mod a b))))
     (defn lean_nat_lcm
       [a b]
       (lean_nat_div (* a b) (lean_nat_gcd a b)))
     (defn lean_nat_extended_gcd
       [a b]
       (loop [r a s (js/BigInt 1) t (js/BigInt 0) lr b ls (js/BigInt 0) lt (js/BigInt 1)]
         (if (big-zero? r)
           (ctor 0 3 0 lr ls lt)
           (let [q (/ lr r)]
             (recur (- lr (* q r)) (- ls (* q s)) (- lt (* q t)) r s t)))))
     (defn lean_nat_trailing_zeros
       [a]
       (js/BigInt (dec (count (.toString (bit-and a (- a)) 2)))))
     (defn lean_int_trailing_zeros
       [a]
       (lean_nat_trailing_zeros a))
     (defn lean_nat_succ
       [a]
       (+ a (js/BigInt 1)))
     (defn lean_nat_pred
       [a]
       (lean_nat_sub a (js/BigInt 1)))
     (defn lean_nat_dec_eq
       [a b]
       (bool (= a b)))
     (defn lean_nat_dec_lt
       [a b]
       (bool (< a b)))
     (defn lean_nat_dec_le
       [a b]
       (bool (<= a b)))
     (defn lean_nat_land
       [a b]
       (bit-and a b))
     (defn lean_nat_lor
       [a b]
       (bit-or a b))
     (defn lean_nat_lxor
       [a b]
       (bit-xor a b))
     (defn lean_nat_shiftl
       [a b]
       (bit-shift-left a b))
     (defn lean_nat_shiftr
       [a b]
       (bit-shift-right a b))
     (defn lean_nat_log2
       [a]
       (js/BigInt (dec (count (.toString a 2)))))
     (defn lean_nat_to_int
       [a]
       a)
     (defn lean_nat_abs
       [a]
       (if (neg? a) (- a) a))
     (defn lean_int_add
       [a b]
       (+ a b))
     (defn lean_int_sub
       [a b]
       (- a b))
     (defn lean_int_mul
       [a b]
       (* a b))
     (defn lean_int_neg
       [a]
       (- a))
     (defn lean_int_div
       [a b]
       (lean_nat_div a b))
     (defn lean_int_mod
       [a b]
       (lean_nat_mod a b))
     (defn lean_int_emod
       [a b]
       (let [r (lean_int_mod a b)] (if (neg? r) (+ r (lean_nat_abs b)) r)))
     (defn lean_int_ediv
       [a b]
       (lean_int_div (- a (lean_int_emod a b)) b))
     (defn lean_int_dec_eq
       [a b]
       (bool (= a b)))
     (defn lean_int_dec_lt
       [a b]
       (bool (< a b)))
     (defn lean_int_dec_le
       [a b]
       (bool (<= a b)))
     (defn lean_int_dec_nonneg
       [a]
       (bool (>= a 0)))
     (defn lean_int_to_nat
       [a]
       (if (neg? a) (js/BigInt 0) a))
     (defn lean_int_neg_succ_of_nat
       [a]
       (- (lean_nat_succ a)))
     (defn lean_int_to_int
       [a]
       a)

     (fixed "uint8" 8 false)
     (fixed "uint16" 16 false)
     (fixed "uint32" 32 false)
     (fixed "uint64" 64 false)
     (fixed "usize" 64 false)
     (fixed "int8" 8 true)
     (fixed "int16" 16 true)
     (fixed "int32" 32 true)
     (fixed "int64" 64 true)
     (fixed "isize" 64 true)

     (defn lean_uint32_of_nat_mk
       [a]
       (narrow 32 a))
     (defn lean_uint64_of_nat_mk
       [a]
       (u64-lit a))
     (defn lean_system_platform_nbits
       [_]
       (js/BigInt 64))
     (defn lean_uint64_mul_mod
       [a b m]
       (u64-lit (lean_nat_mod (* a b) m)))
     (defn lean_bool_to_int8
       [a]
       a)
     (defn lean_bool_to_int16
       [a]
       a)
     (defn lean_bool_to_int32
       [a]
       a)
     (defn lean_bool_to_int64
       [a]
       (js/BigInt a))
     (defn lean_bool_to_isize
       [a]
       (js/BigInt a))

     (defn- bits
       []
       (js/DataView. (js/ArrayBuffer. 8)))
     (defn lean_float_of_bits
       [a]
       (let [v (bits)] (.setBigUint64 v 0 a) (.getFloat64 v 0)))
     (defn lean_float_to_bits
       [a]
       (let [v (bits)] (.setFloat64 v 0 a) (.getBigUint64 v 0)))
     (defn lean_float32_of_bits
       [a]
       (let [v (bits)] (.setUint32 v 0 a) (.getFloat32 v 0)))
     (defn lean_float32_to_bits
       [a]
       (let [v (bits)] (.setFloat32 v 0 a) (.getUint32 v 0)))
     (defn lean_float_to_uint64
       [x]
       (cond (not (pos? x)) (js/BigInt 0)
             (>= x 18446744073709551616.0) (u64-lit -1)
             :else (js/BigInt (js/Math.trunc x))))
     (defn lean_float_to_int64
       [x]
       (cond (js/Number.isNaN x) (js/BigInt 0)
             (>= x 9223372036854775808.0) (js/BigInt "9223372036854775807")
             (<= x -9223372036854775808.0) (js/BigInt "-9223372036854775808")
             :else (js/BigInt (js/Math.trunc x))))
     (defn lean_float_to_isize
       [x]
       (lean_float_to_int64 x))
     (defn- float->sint
       [x lo hi mask]
       (unsigned-bit-shift-right (bit-and mask (max lo (min hi x))) 0))
     (defn lean_float32_to_int64
       [x]
       (lean_float_to_int64 x))
     (defn lean_float32_to_isize
       [x]
       (lean_float_to_int64 x))
     (defn lean_float_of_nat
       [x]
       (js/Number x))
     (defn lean_float_of_scientific
       [m s e]
       (js/Number (str m "e" (when (= s 1) "-") e)))
     (defn round
       [a]
       (* (js/Math.sign a) (js/Math.round (js/Math.abs a))))

     ;; Scale the exact binary significand before rounding ties to even.
     (defn lean_float_to_string
       [a]
       (cond
         (js/Number.isNaN a) "NaN"
         (= a ##Inf) "inf"
         (= a ##-Inf) "-inf"
         :else
         (let [bits (lean_float_to_bits (js/Math.abs a))
               exp (js/Number (bit-shift-right bits (js/BigInt 52)))
               mantissa (js/BigInt.asUintN 52 bits)
               m (+ mantissa (js/BigInt (if (zero? exp) 0 4503599627370496)))
               shift (- (max 1 exp) 1075)
               n (bit-shift-left (* m (js/BigInt 1000000)) (js/BigInt (max 0 shift)))
               d (bit-shift-left (js/BigInt 1) (js/BigInt (max 0 (- shift))))
               q (/ n d)
               r (* (js/BigInt 2) (lean_nat_mod n d))
               up (or (> r d) (and (= r d) (not (big-zero? (bit-and q (js/BigInt 1))))))
               digits (.padStart (str (if up (lean_nat_succ q) q)) 7 "0")
               split (- (count digits) 6)]
           (str (when (or (neg? a) (js/Object.is a -0.0)) "-")
                (subs digits 0 split) "." (subs digits split)))))

     (defn lean_float_to_int8
       [a]
       (float->sint (double a) -128 127 0xFF))


     (defn lean_float_to_int16
       [a]
       (float->sint (double a) -32768 32767 0xFFFF))


     (defn lean_float_to_int32
       [a]
       (float->sint (double a) -2147483648 2147483647 0xFFFFFFFF))
     (defn lean_float32_to_int8
       [a]
       (float->sint (double (f32 a)) -128 127 0xFF))


     (defn lean_float32_to_int16
       [a]
       (float->sint (double (f32 a)) -32768 32767 0xFFFF))


     (defn lean_float32_to_int32
       [a]
       (float->sint (double (f32 a)) -2147483648 2147483647 0xFFFFFFFF))))


#?(:clj
   (do
     (defn lean_float_add
       [a b]
       (+ (double a) (double b)))


     (defn lean_float_sub
       [a b]
       (- (double a) (double b)))


     (defn lean_float_mul
       [a b]
       (* (double a) (double b)))


     (defn lean_float_div
       [a b]
       (/ (double a) (double b)))


     (defn lean_float_minimum
       [a b]
       (double (Math/min (double a) (double b))))


     (defn lean_float_minimum_number
       [a b]
       (cond
         (Double/isNaN (double a)) b
         (Double/isNaN (double b)) a
         :else (lean_float_minimum a b)))


     (defn lean_float_maximum
       [a b]
       (double (Math/max (double a) (double b))))


     (defn lean_float_maximum_number
       [a b]
       (cond
         (Double/isNaN (double a)) b
         (Double/isNaN (double b)) a
         :else (lean_float_maximum a b)))


     (defn lean_float_negate
       [a]
       (- (double a)))


     (defn lean_float_decLt
       [a b]
       (bool (< (double a) (double b))))


     (defn lean_float_decLe
       [a b]
       (bool (<= (double a) (double b))))


     (defn lean_float_beq
       [a b]
       (bool (== (double a) (double b))))


     (defn lean_float_of_nat
       [a]
       (double a))


     (defn lean_float_to_string
       [a]
       (let [a (double a)]
         (cond
           (Double/isNaN a) "NaN"
           (Double/isInfinite a) (if (pos? a) "inf" "-inf")
           :else (str (when (neg? (Math/copySign 1.0 a)) "-")
                      (.toPlainString (.setScale (BigDecimal. (Math/abs a)) 6 java.math.RoundingMode/HALF_EVEN))))))


     (defn lean_float_of_scientific
       [m s e]
       (double (if (= s 1) (/ (bigdec m) (.pow 10M (int e))) (* (bigdec m) (.pow 10M (int e))))))


     (defn sqrt
       [a]
       (Math/sqrt (double a)))


     (defn floor
       [a]
       (Math/floor (double a)))


     (defn ceil
       [a]
       (Math/ceil (double a)))


     (defn round
       [a]
       (let [a (double a)
             below (Math/floor (Math/abs a))]
         (Math/copySign (if (<= 0.5 (- (Math/abs a) below)) (+ below 1.0) below) a)))


     (defn exp
       [a]
       (Math/exp (double a)))


     (defn log
       [a]
       (Math/log (double a)))


     (defn sin
       [a]
       (Math/sin (double a)))


     (defn cos
       [a]
       (Math/cos (double a)))


     (defn tan
       [a]
       (Math/tan (double a)))


     (defn pow
       [a b]
       (Math/pow (double a) (double b))))
   :cljs
   (do
     (defn lean_float_add
       [a b]
       (+ a b))


     (defn lean_float_sub
       [a b]
       (- a b))


     (defn lean_float_mul
       [a b]
       (* a b))


     (defn lean_float_div
       [a b]
       (/ a b))


     (defn lean_float_minimum
       [a b]
       (double (js/Math.min a b)))


     (defn lean_float_minimum_number
       [a b]
       (cond
         (js/Number.isNaN a) b
         (js/Number.isNaN b) a
         :else (lean_float_minimum a b)))


     (defn lean_float_maximum
       [a b]
       (double (js/Math.max a b)))


     (defn lean_float_maximum_number
       [a b]
       (cond
         (js/Number.isNaN a) b
         (js/Number.isNaN b) a
         :else (lean_float_maximum a b)))


     (defn lean_float_negate
       [a]
       (- a))


     (defn lean_float_decLt
       [a b]
       (bool (< a b)))


     (defn lean_float_decLe
       [a b]
       (bool (<= a b)))


     (defn lean_float_beq
       [a b]
       (bool (== a b)))
     (defn sqrt
       [a]
       (js/Math.sqrt a))


     (defn floor
       [a]
       (js/Math.floor a))


     (defn ceil
       [a]
       (js/Math.ceil a))
     (defn exp
       [a]
       (js/Math.exp a))


     (defn log
       [a]
       (js/Math.log a))


     (defn sin
       [a]
       (js/Math.sin a))


     (defn cos
       [a]
       (js/Math.cos a))


     (defn tan
       [a]
       (js/Math.tan a))


     (defn pow
       [a b]
       (js/Math.pow a b))))


#?(:clj
   (do
     ;; Strings: positions are UTF-8 byte offsets

     (deftype Utf8Entry
       [^String s ^bytes bs ^boolean ascii])


     (def ^:private ^ThreadLocal utf8-cache
       (ThreadLocal/withInitial
         (reify java.util.function.Supplier
           (get
             [_]
             (let [empty-entry (Utf8Entry. "" (byte-array 0) true)]
               (object-array [empty-entry empty-entry]))))))


     (defn- utf8-entry
       ^Utf8Entry [^String s]
       (let [^objects slots (.get utf8-cache)
             ^Utf8Entry e0 (aget slots 0)]
         (if (or (identical? s (.-s e0)) (.equals s (.-s e0)))
           e0
           (let [^Utf8Entry e1 (aget slots 1)]
             (if (or (identical? s (.-s e1)) (.equals s (.-s e1)))
               (do (aset slots 1 e0)
                   (aset slots 0 e1)
                   e1)
               (let [bs (.getBytes s StandardCharsets/UTF_8)
                     entry (Utf8Entry. s bs (== (alength bs) (.length s)))]
                 (aset slots 1 e0)
                 (aset slots 0 entry)
                 entry))))))


     (defn- utf8
       ^bytes [^String s]
       (.-bs (utf8-entry s)))


     (defn- first-byte?
       [^long b]
       (not= (bit-and b 0xC0) 0x80))


     (defn- valid-pos?
       [^Utf8Entry v p]
       (let [^bytes bs (.-bs v)
             n (alength bs)]
         (and (not (neg? p))
              (<= p n)
              (let [i (int p)]
                (or (== i n)
                    (.-ascii v)
                    (first-byte? (aget bs i)))))))


     (defn- char-start
       ^long [^Utf8Entry v p]
       (let [^bytes bs (.-bs v)
             n (alength bs)]
         (if (and (not (neg? p)) (< p n))
           (let [i (int p)]
             (if (or (.-ascii v) (first-byte? (aget bs i)))
               (long i)
               -1))
           -1)))


     (defn- lead-width
       ^long [^long b]
       (cond
         (zero? (bit-and b 0x80)) 1
         (= (bit-and b 0xE0) 0xC0) 2
         (= (bit-and b 0xF0) 0xE0) 3
         :else 4))


     (defn- decode-at
       ^long [^bytes bs ^long i]
       (let [b0 (bit-and (aget bs i) 0xFF)
             n (alength bs)
             at (fn ^long [^long k] (if (< (+ i k) n) (bit-and (aget bs (+ i k)) 0x3F) 0))]
         (case (lead-width b0)
           1 b0
           2 (bit-or (bit-shift-left (bit-and b0 0x1F) 6) (at 1))
           3 (bit-or (bit-shift-left (bit-and b0 0x0F) 12) (bit-shift-left (at 1) 6) (at 2))
           (bit-or (bit-shift-left (bit-and b0 0x07) 18) (bit-shift-left (at 1) 12) (bit-shift-left (at 2) 6) (at 3)))))


     (defn lean_string_utf8_byte_size
       [^String s]
       (long (alength (utf8 s))))


     (defn lean_string_length
       [^String s]
       (.codePointCount s 0 (.length s)))


     (defn lean_string_append
       [^String a ^String b]
       (.concat a b))


     (defn lean_string_push
       [^String s c]
       (.toString (.appendCodePoint (StringBuilder. s) (int c))))


     (defn lean_string_dec_eq
       [a b]
       (bool (= a b)))


     (defn lean_string_dec_lt
       [^String a ^String b]
       (let [x (utf8 a) y (utf8 b)]
         (bool (neg? (java.util.Arrays/compareUnsigned x y)))))


     (defn lean_string_utf8_at_end
       [s i]
       (bool (>= i (lean_string_utf8_byte_size s))))


     (defn lean_string_utf8_get
       [^String s i]
       (let [v (utf8-entry s)
             idx (char-start v i)]
         (if (neg? idx)
           65
           (if (.-ascii v)
             (long (int (.charAt s (int idx))))
             (decode-at (.-bs v) idx)))))


     (defn lean_string_utf8_get_fast
       [s i]
       (lean_string_utf8_get s i))


     (defn lean_string_utf8_next
       [^String s i]
       (let [v (utf8-entry s)
             idx (char-start v i)]
         (if (neg? idx)
           (+' i 1)
           (if (.-ascii v)
             (+ idx 1)
             (let [^bytes bs (.-bs v)]
               (+ idx (lead-width (bit-and (aget bs (int idx)) 0xFF))))))))


     (defn lean_string_utf8_next_fast
       [s i]
       (lean_string_utf8_next s i))


     (defn lean_string_utf8_prev
       [^String s i]
       (if (<= i 0)
         0
         (let [v (utf8-entry s)
               ^bytes bs (.-bs v)
               n (alength bs)]
           (if (> i n)
             (lean_nat_pred i)
             (if (.-ascii v)
               (dec (long i))
               (loop [j (dec (long i))]
                 (if (and (pos? j) (not (first-byte? (aget bs j))))
                   (recur (dec j))
                   j)))))))


     (defn lean_string_utf8_extract
       [^String s b e]
       (if (>= b e)
         ""
         (let [v (utf8-entry s)]
           (if-not (valid-pos? v b)
             ""
             (let [^bytes bs (.-bs v)
                   n (alength bs)
                   from (long b)
                   to (if (valid-pos? v e) (long e) n)]
               (if (<= to from)
                 ""
                 (if (.-ascii v)
                   (.substring s (int from) (int to))
                   (String. bs (int from) (int (- to from)) StandardCharsets/UTF_8))))))))


     (defn lean_string_mk
       [cs]
       (let [sb (StringBuilder.)]
         (loop [l cs]
           (if (instance? Ctor l)
             (do (.appendCodePoint sb (int (proj l 0)))
                 (recur (proj l 1)))
             (.toString sb)))))


     (defn lean_string_data
       [^String s]
       (let [^ints cps (.toArray (.codePoints s))]
         (loop [i (dec (alength cps)) acc (identity 0)]
           (if (neg? i) acc (recur (dec i) (ctor 1 2 0 (long (aget cps i)) acc))))))


     (defn lean_string_of_usize
       [a]
       (Long/toUnsignedString (long a)))


     (defn lean_string_hash
       [^String s]
       (let [bs (utf8 s)
             m -4132994306676758123
             r 47
             n (alength bs)
             h0 (bit-xor 11 (unchecked-multiply n m))
             nblocks (quot n 8)
             h (loop [i 0 h h0]
                 (if (= i nblocks)
                   h
                   (let [k (loop [j 7 k 0]
                             (if (neg? j) k (recur (dec j) (bit-or (bit-shift-left k 8) (bit-and (aget bs (+ (* i 8) j)) 0xFF)))))
                         k (unchecked-multiply k m)
                         k (bit-xor k (unsigned-bit-shift-right k r))
                         k (unchecked-multiply k m)]
                     (recur (inc i) (unchecked-multiply (bit-xor h k) m)))))
             tail (* nblocks 8)
             rem (- n tail)
             h (if (pos? rem)
                 (unchecked-multiply
                   (loop [j (dec rem) h h]
                     (if (neg? j) h (recur (dec j) (bit-xor h (bit-shift-left (bit-and (aget bs (+ tail j)) 0xFF) (* 8 j))))))
                   m)
                 h)
             h (bit-xor h (unsigned-bit-shift-right h r))
             h (unchecked-multiply h m)]
         (bit-xor h (unsigned-bit-shift-right h r))))


     (defn lean_uint64_mul_mod
       [a b m]
       (let [product (*' (u64->nat a) (u64->nat b))]
         (low64 (lean_nat_mod product (u64->nat m)))))


     (defn lean_uint32_mix_hash
       [h k]
       (let [mask 0xffffffff
             k (bit-and mask (unchecked-multiply (long k) 0xcc9e2d51))
             k (bit-and mask (unchecked-multiply (bit-xor k (bit-shift-right k 15)) 0x1b873593))
             h (bit-xor (long h) k)
             h (bit-and mask (bit-or (bit-shift-left h 13) (bit-shift-right h 19)))]
         (bit-and mask (+ (* h 5) 0xe6546b64))))


     (defn lean_uint64_mix_hash
       [h k]
       (let [m -4132994306676758123
             k (unchecked-multiply (long k) m)
             k (bit-xor k (unsigned-bit-shift-right k 47) m)]
         (unchecked-multiply (bit-xor (long h) k) m)))


     (defn lean_string_isempty
       [^String s]
       (bool (.isEmpty s)))


     (defn lean_string_isprefixof
       [^String p ^String s]
       (bool (.startsWith s p)))


     (defn lean_string_pushn
       [^String s c n]
       (let [sb (StringBuilder. s)]
         (dotimes [_ n] (.appendCodePoint sb (int c)))
         (.toString sb)))


     (defn lean_string_posof
       [^String s c]
       (let [i (.indexOf s (int c))]
         (if (neg? i)
           (lean_string_utf8_byte_size s)
           (lean_string_utf8_byte_size (.substring s 0 i)))))


     (defn lean_string_offsetofpos
       [^String s pos]
       (let [v (utf8-entry s)
             ^bytes bs (.-bs v)
             len (alength bs)
             n (int (if (>= pos len) len (max 0 (long pos))))]
         (if (.-ascii v)
           (long n)
           (loop [i 0 k 0]
             (if (>= i n) k (recur (+ i (lead-width (bit-and (aget bs i) 0xFF))) (inc k)))))))


     (defn lean_string_get_byte_fast
       [^String s i]
       (let [^bytes bs (utf8 s)]
         (if (and (not (neg? i)) (< i (alength bs)))
           (bit-and (aget bs (int i)) 0xFF)
           0)))


     (defn lean_string_utf8_extract_fast
       [s b e]
       (lean_string_utf8_extract s b e))


     (defn lean_string_utf8_set
       [^String s i c]
       (let [v (utf8-entry s)
             idx (char-start v i)]
         (if (neg? idx)
           s
           (let [^bytes bs (.-bs v)
                 n (alength bs)
                 w (if (.-ascii v) 1 (lead-width (bit-and (aget bs (int idx)) 0xFF)))
                 end (+ idx w)]
             (str (if (.-ascii v) (.substring s 0 (int idx)) (String. bs 0 (int idx) StandardCharsets/UTF_8))
                  (String. (Character/toChars (int c)))
                  (if (.-ascii v) (.substring s (int end) n) (String. bs (int end) (int (- n end)) StandardCharsets/UTF_8)))))))


     (defn- compare-ranges
       [^String a ^String b ls rs len]
       (let [x (utf8 a) y (utf8 b) ls (long ls) rs (long rs) len (long len)]
         (java.util.Arrays/compareUnsigned x (int ls) (int (+ ls len)) y (int rs) (int (+ rs len)))))


     (defn lean_string_memcmp_lt
       [a b ls rs len]
       (bool (neg? (int (compare-ranges a b ls rs len)))))


     ;; The result is the index of the constructor of Ordering.
     (defn lean_string_memcmp_compare
       [a b ls rs len]
       (inc (Integer/signum (int (compare-ranges a b ls rs len)))))


     (defn lean_string_memcmp
       [^String a ^String b ls rs len]
       (let [x (utf8 a) y (utf8 b)]
         (bool (java.util.Arrays/equals x (int ls) (int (+ (long ls) (long len))) y (int rs) (int (+ (long rs) (long len)))))))


     (defn lean_string_any
       [^String s p]
       (let [^ints cps (.toArray (.codePoints s))]
         (bool (some #(not (zero? (long (apply p %)))) cps))))


     (defn lean_string_foldl
       [f init ^String s]
       (reduce #(apply f %1 %2) init (.toArray (.codePoints s)))))
   :cljs
   (do
     (def ^:private encoder (js/TextEncoder.))
     (def ^:private recent-utf8 (volatile! []))
     (defn- utf8
       [s]
       (or (some (fn [[k bs]] (when (= k s) bs)) @recent-utf8)
           (let [bs (.encode encoder s)]
             (vswap! recent-utf8 #(into [[s bs]] (take 3 %)))
             bs)))
     (defn- decode
       [bs]
       (.decode (js/TextDecoder. "utf-8" #js {:ignoreBOM true}) bs))
     (defn- chars-of
       [s]
       (map #(.codePointAt % 0) (js/Array.from s)))
     (defn- boundary?
       [bs i]
       (or (= i (.-length bs))
           (and (<= 0 i) (< i (.-length bs)) (not= 128 (bit-and 192 (aget bs i))))))
     (defn lean_string_utf8_byte_size
       [s]
       (js/BigInt (.-length (utf8 s))))
     (defn lean_string_length
       [s]
       (js/BigInt (.-length (js/Array.from s))))
     (defn lean_string_append
       [a b]
       (str a b))
     (defn lean_string_push
       [s c]
       (str s (js/String.fromCodePoint c)))
     (defn lean_string_dec_eq
       [a b]
       (bool (= a b)))
     (defn lean_string_isempty
       [s]
       (bool (= s "")))
     (defn lean_string_isprefixof
       [p s]
       (bool (.startsWith s p)))
     (defn lean_string_pushn
       [s c n]
       (str s (.repeat (js/String.fromCodePoint c) (js/Number n))))
     (defn lean_string_posof
       [s c]
       (let [i (.indexOf s (js/String.fromCodePoint c))]
         (lean_string_utf8_byte_size (if (neg? i) s (subs s 0 i)))))
     (defn lean_string_get_byte_fast
       [s i]
       (or (aget (utf8 s) (js/Number i)) 0))
     (defn lean_string_utf8_at_end
       [s i]
       (bool (>= i (lean_string_utf8_byte_size s))))
     (defn lean_string_utf8_next
       [s i]
       (let [b (lean_string_get_byte_fast s i)]
         (+ i (js/BigInt (cond (< b 192) 1 (< b 224) 2 (< b 240) 3 :else 4)))))
     (defn lean_string_utf8_next_fast
       [s i]
       (lean_string_utf8_next s i))
     (defn lean_string_utf8_prev
       [s i]
       (let [bs (utf8 s)]
         (loop [j (lean_nat_pred i)]
           (if (or (> j (.-length bs)) (boundary? bs (js/Number j))) j (recur (lean_nat_pred j))))))
     (defn lean_string_utf8_extract
       [s b e]
       (let [bs (utf8 s) b (js/Number b) e (js/Number e)]
         (if (and (< b e) (boundary? bs b))
           (decode (.subarray bs b (if (boundary? bs e) e (.-length bs))))
           "")))
     (defn lean_string_utf8_extract_fast
       [s b e]
       (lean_string_utf8_extract s b e))
     (defn lean_string_utf8_get
       [s i]
       (or (.codePointAt (lean_string_utf8_extract s i (lean_string_utf8_next s i)) 0) 65))
     (defn lean_string_utf8_get_fast
       [s i]
       (lean_string_utf8_get s i))
     (defn lean_string_utf8_set
       [s i c]
       (let [end (lean_string_utf8_byte_size s)]
         (if (and (< i end) (boundary? (utf8 s) (js/Number i)))
           (str (lean_string_utf8_extract s 0 i) (js/String.fromCodePoint c)
                (lean_string_utf8_extract s (lean_string_utf8_next s i) end))
           s)))
     (defn lean_string_offsetofpos
       [s i]
       (lean_string_length (decode (.subarray (utf8 s) 0 (js/Number i)))))
     (defn lean_string_data
       [s]
       (reduce #(ctor 1 2 0 %2 %1) 0 (reverse (chars-of s))))
     (defn lean_string_mk
       [cs]
       (loop [l cs out ""]
         (if (instance? Ctor l) (recur (proj l 1) (lean_string_push out (proj l 0))) out)))
     (defn lean_string_of_usize
       [a]
       (str a))
     (defn lean_string_any
       [s p]
       (bool (some #(pos? (apply p %)) (chars-of s))))
     (defn lean_string_foldl
       [f init s]
       (reduce #(apply f %1 %2) init (chars-of s)))
     (defn- compare-bytes
       [a b]
       (loop [i 0]
         (if (= i (min (count a) (count b)))
           (compare (count a) (count b))
           (let [c (compare (nth a i) (nth b i))]
             (if (zero? c) (recur (inc i)) c)))))
     (defn lean_string_to_utf8
       [s]
       (vec (js/Array.from (utf8 s))))
     (defn lean_string_validate_utf8
       [a]
       (try (.decode (js/TextDecoder. "utf-8" #js {:fatal true}) (js/Uint8Array. (to-array a)))
            1 (catch :default _ 0)))
     (defn lean_string_from_utf8_unchecked
       [a]
       (decode (js/Uint8Array. (to-array a))))
     (defn lean_string_dec_lt
       [a b]
       (bool (neg? (compare-bytes (lean_string_to_utf8 a) (lean_string_to_utf8 b)))))
     (defn- compare-ranges
       [a b ls rs len]
       (let [slice (fn [s i] (subvec (lean_string_to_utf8 s) (js/Number i) (+ (js/Number i) (js/Number len))))]
         (compare-bytes (slice a ls) (slice b rs))))
     (defn lean_string_memcmp_lt
       [a b ls rs len]
       (bool (neg? (compare-ranges a b ls rs len))))
     (defn lean_string_memcmp_compare
       [a b ls rs len]
       (inc (compare-ranges a b ls rs len)))
     (defn lean_string_memcmp
       [a b ls rs len]
       (bool (zero? (compare-ranges a b ls rs len))))

     (defn lean_uint32_mix_hash
       [h k]
       (let [k (js/Math.imul k 0xcc9e2d51)
             k (js/Math.imul (bit-xor k (unsigned-bit-shift-right k 15)) 0x1b873593)
             h (bit-xor h k)]
         (narrow 32 (+ (* 5 (bit-or (bit-shift-left h 13) (unsigned-bit-shift-right h 19))) 0xe6546b64))))
     (defn- murmur
       [x]
       (u64-lit (* x (js/BigInt "0xc6a4a7935bd1e995"))))
     (defn- mix
       [x]
       (bit-xor x (bit-shift-right x (js/BigInt 47))))
     (defn lean_uint64_mix_hash
       [h k]
       (murmur (bit-xor h (mix (murmur k)) (js/BigInt "0xc6a4a7935bd1e995"))))
     (defn lean_string_hash
       [s]
       (let [bs (utf8 s) n (.-length bs)
             v (js/DataView. (.-buffer bs))]
         (loop [i 0 h (bit-xor (js/BigInt 11) (murmur (js/BigInt n)))]
           (if (<= (+ i 8) n)
             (recur (+ i 8) (murmur (bit-xor h (murmur (mix (murmur (.getBigUint64 v i true)))))))
             (let [tail (reduce (fn [x j] (bit-xor x (bit-shift-left (js/BigInt (aget bs j)) (js/BigInt (* 8 (- j i))))))
                                h (range i n))]
               (mix (murmur (mix (if (= i n) h (murmur tail))))))))))))


(defn- size-of
  [a]
  #?(:clj (count a) :cljs (js/BigInt (count a))))


(defn- index-of
  [i]
  #?(:clj i :cljs (js/Number i)))


;; Arrays: persistent vectors

(defn lean_mk_empty_array_with_capacity
  [_]
  [])


(defn lean_array_mk
  [l]
  (loop [l l acc (transient [])] (if (instance? Ctor l) (recur (proj l 1) (conj! acc (proj l 0))) (persistent! acc))))


(defn lean_array_to_list
  [a]
  (reduce (fn [acc x] (ctor 1 2 0 x acc)) 0 (rseq (vec a))))


(defn lean_array_get_size
  [a]
  (size-of a))


(defn lean_array_size
  [a]
  (size-of a))


(defn lean_array_push
  [a v]
  (conj a v))


(defn lean_array_pop
  [a]
  (if (empty? a) a (pop a)))


(defn lean_array_fget
  [a i]
  (nth a (index-of i)))


(defn lean_array_fget_borrowed
  [a i]
  (nth a (index-of i)))


(defn lean_array_uget
  [a i]
  (nth a (index-of i)))


(defn lean_array_uget_borrowed
  [a i]
  (nth a (index-of i)))


(defn lean_array_fset
  [a i v]
  (assoc a (index-of i) v))


(defn lean_array_uset
  [a i v]
  (assoc a (index-of i) v))


(defn lean_mk_array
  [n v]
  (vec (repeat (index-of n) v)))


(def ^:dynamic *raise-panics*
  "Whether a Lean panic throws an exception with `::panic` data instead of
  printing its message and returning the default value, as in a specification
  that `leanfran.typed/check` runs."
  false)


(defn lean_panic_fn
  [dflt msg]
  (if *raise-panics*
    (throw (ex-info (str/replace msg #"^PANIC at .*?:\d+:\d+: " "") {::panic true}))
    #?(:clj (binding [*out* *err*] (println msg)) :cljs (js/console.error msg)))
  dflt)


(defn lean_array_get_panic
  [dflt]
  (lean_panic_fn dflt "Error: index out of bounds"))


(defn lean_array_get
  [dflt a i]
  (if (< i (count a)) (nth a (index-of i)) (lean_array_get_panic dflt)))


(defn lean_array_get_borrowed
  [dflt a i]
  (lean_array_get dflt a i))


(defn lean_array_set
  [a i v]
  (if (< i (count a)) (assoc a (index-of i) v) a))


(defn lean_array_fswap
  [a i j]
  (assoc a (index-of i) (nth a (index-of j)) (index-of j) (nth a (index-of i))))


(defn lean_array_swap
  [a i j]
  (if (and (< i (count a)) (< j (count a))) (lean_array_fswap a i j) a))


#?(:clj
   (do
     ;; Float32: Java floats. An operation on two floats computed in double and
     ;; rounded to float is the correctly rounded float operation.

     (defn lean_float32_of_bits
       [u]
       (Float/intBitsToFloat (unchecked-int (long u))))


     (defn lean_float_to_float32
       [a]
       (f32 a))


     (defn lean_float32_to_float
       [a]
       (double a))


     (defn lean_uint64_to_float32
       [a]
       (.floatValue (biginteger (u64->nat a))))


     (defn lean_float32_add
       [a b]
       (f32 (+ (double a) (double b))))


     (defn lean_float32_sub
       [a b]
       (f32 (- (double a) (double b))))


     (defn lean_float32_mul
       [a b]
       (f32 (* (double a) (double b))))


     (defn lean_float32_div
       [a b]
       (f32 (/ (double a) (double b))))


     (defn lean_float32_minimum
       [a b]
       (f32 (Math/min (double a) (double b))))


     (defn lean_float32_minimum_number
       [a b]
       (cond
         (Double/isNaN (double a)) b
         (Double/isNaN (double b)) a
         :else (lean_float32_minimum a b)))


     (defn lean_float32_maximum
       [a b]
       (f32 (Math/max (double a) (double b))))


     (defn lean_float32_maximum_number
       [a b]
       (cond
         (Double/isNaN (double a)) b
         (Double/isNaN (double b)) a
         :else (lean_float32_maximum a b)))


     (defn sqrtf
       [a]
       (f32 (Math/sqrt (double a))))


     (defn lean_float32_beq
       [a b]
       (if (== (double a) (double b)) 1 0))


     (defn lean_float32_decLt
       [a b]
       (if (< (double a) (double b)) 1 0))


     (declare lean_float_to_uint64)


     (defn lean_float32_to_uint64
       [a]
       (lean_float_to_uint64 (double a)))


     (defn lean_float32_to_string
       [a]
       (lean_float_to_string (double a))))
   :cljs
   (do
     (defn lean_float_to_float32
       [a]
       (f32 a))


     (defn lean_float32_to_float
       [a]
       a)
     (defn lean_float32_add
       [a b]
       (f32 (+ a b)))


     (defn lean_float32_sub
       [a b]
       (f32 (- a b)))


     (defn lean_float32_mul
       [a b]
       (f32 (* a b)))


     (defn lean_float32_div
       [a b]
       (f32 (/ a b)))


     (defn lean_float32_minimum
       [a b]
       (f32 (js/Math.min a b)))


     (defn lean_float32_minimum_number
       [a b]
       (cond
         (js/Number.isNaN a) b
         (js/Number.isNaN b) a
         :else (lean_float32_minimum a b)))


     (defn lean_float32_maximum
       [a b]
       (f32 (js/Math.max a b)))


     (defn lean_float32_maximum_number
       [a b]
       (cond
         (js/Number.isNaN a) b
         (js/Number.isNaN b) a
         :else (lean_float32_maximum a b)))


     (defn sqrtf
       [a]
       (f32 (js/Math.sqrt a)))


     (defn lean_float32_beq
       [a b]
       (if (== a b) 1 0))


     (defn lean_float32_decLt
       [a b]
       (if (< a b) 1 0))
     (defn lean_float32_to_uint64
       [a]
       (lean_float_to_uint64 a))


     (defn lean_float32_to_string
       [a]
       (lean_float_to_string a))))


;; ByteArray and FloatArray: vectors of byte values (Long) and of doubles.

(defn lean_byte_array_mk
  [a]
  a)


(defn lean_mk_empty_byte_array
  [_]
  [])


(defn lean_byte_array_size
  [a]
  (size-of a))


#?(:clj
   (do
     (defn- compare-bytes
       ^long [a b]
       (let [n (min (count a) (count b))]
         (loop [i 0]
           (if (= i n)
             (Long/compare (count a) (count b))
             (let [c (Long/compare (nth a i) (nth b i))]
               (if (zero? c) (recur (inc i)) c))))))))


(defn lean_byte_array_dec_lt
  [a b]
  (bool (neg? (compare-bytes a b))))


;; The result is the index of the constructor of Ordering.
(defn lean_byte_array_compare
  [a b]
  (inc (#?(:clj Integer/signum :cljs js/Math.sign) (compare-bytes a b))))


(defn lean_byte_array_push
  [a b]
  (conj a b))


(defn lean_byte_array_get
  [a i]
  (if (and #?(:clj (instance? Long i) :cljs true) (< i (count a))) (nth a (index-of i)) 0))


(defn lean_byte_array_set
  [a i b]
  (if (and #?(:clj (instance? Long i) :cljs true) (< i (count a))) (assoc a (index-of i) b) a))


(defn lean_byte_array_copy_slice
  [src src-off dest dest-off len _exact]
  (let [src-off (min (index-of src-off) (count src))
        n (min (index-of len) (- (count src) src-off))
        dest-off (min (index-of dest-off) (count dest))]
    (vec (concat (subvec dest 0 dest-off)
                 (subvec src src-off (+ src-off n))
                 (subvec dest (min (count dest) (+ dest-off n)))))))


#?(:clj
   (do
     (defn lean_string_to_utf8
       [^String s]
       (mapv #(bit-and (long %) 0xff) (.getBytes s java.nio.charset.StandardCharsets/UTF_8)))


     (defn- utf8-bytes
       ^bytes [a]
       (byte-array (map unchecked-byte a)))


     (defn lean_string_validate_utf8
       [a]
       (let [decoder (-> java.nio.charset.StandardCharsets/UTF_8
                         .newDecoder
                         (.onMalformedInput java.nio.charset.CodingErrorAction/REPORT)
                         (.onUnmappableCharacter java.nio.charset.CodingErrorAction/REPORT))]
         (try
           (.decode decoder (java.nio.ByteBuffer/wrap (utf8-bytes a)))
           1
           (catch java.nio.charset.CharacterCodingException _ 0))))


     (defn lean_string_from_utf8_unchecked
       [a]
       (String. (utf8-bytes a) java.nio.charset.StandardCharsets/UTF_8))))


(defn lean_float_array_mk
  [a]
  a)


(defn lean_float_array_size
  [a]
  (size-of a))


(defn lean_float_array_push
  [a d]
  (conj a d))


(defn lean_float_array_fget
  [a i]
  (nth a (index-of i)))


(defn lean_float_array_get
  [a i]
  (if (and #?(:clj (instance? Long i) :cljs true) (< i (count a))) (nth a (index-of i)) 0.0))


(defn lean_float_array_set
  [a i d]
  (if (and #?(:clj (instance? Long i) :cljs true) (< i (count a))) (assoc a (index-of i) d) a))


;; Thunk and Task: delays and futures over Lean closures of `Unit`.

(defn lean_mk_thunk
  [c]
  (delay (apply c 0)))


(defn lean_thunk_pure
  [v]
  (delay v))


(defn lean_thunk_get_own
  [t]
  @t)


(defn lean_task_pure
  [a]
  (delay a))


(defn lean_task_spawn
  [c _prio]
  (#?(:clj future :cljs delay) (apply c 0)))


(defn lean_task_map
  [f t _prio _sync]
  (#?(:clj future :cljs delay) (apply f @t)))


(defn lean_task_bind
  [x f _prio _sync]
  (#?(:clj future :cljs delay) @(apply f @x)))


(defn lean_task_get_own
  [t]
  @t)


(defn lean_dbg_trace
  [s f]
  #?(:clj (binding [*out* *err*] (println s)) :cljs (js/console.error s))
  (apply f 0))


;; IO: an `IO` action returns `EST.Out`, `ok` (tag 0) with the value or
;; `error` (tag 1) with the `IO.Error`. A `BaseIO` or `ST` action, which cannot
;; fail, returns the value itself. The world argument is erased.

(defn- io-ok
  [a]
  (ctor 0 1 0 a))


#?(:clj
   (do
     (defn- stream
       "An `IO.FS.Stream` over the writer and reader that `out` and `in` return at
  the time of each call: flush, read, write, getLine, putStr, isTty."
       [out in]
       (ctor 0 6 0
             (closure (fn [_] (.flush ^java.io.Writer (out)) (io-ok 0)) 1 [])
             (closure (fn [n _]
                        (let [buf (char-array (min (long n) 65536))
                              k (.read ^java.io.Reader (in) buf)]
                          (io-ok (if (pos? k) (lean_string_to_utf8 (String. buf 0 k)) []))))
                      2 [])
             (closure (fn [bs _] (.write ^java.io.Writer (out) ^String (lean_string_from_utf8_unchecked bs)) (io-ok 0)) 2 [])
             (closure (fn [_]
                        (io-ok (if-let [l (binding [*in* (in)] (read-line))] (str l "\n") "")))
                      1 [])
             (closure (fn [s _] (.write ^java.io.Writer (out) ^String s) (.flush ^java.io.Writer (out)) (io-ok 0)) 2 [])
             (closure (fn [_] 0) 1 [])))


     (defn lean_get_stdout
       []
       (stream (fn [] *out*) (fn [] *in*)))


     (defn lean_get_stderr
       []
       (stream (fn [] *err*) (fn [] *in*)))


     (defn lean_get_stdin
       []
       (stream (fn [] *out*) (fn [] *in*)))


     (defn lean_io_mono_ms_now
       []
       (quot (System/nanoTime) 1000000))


     (defn lean_io_mono_nanos_now
       []
       (norm (bigint (System/nanoTime)))))
   :cljs
   (do
     (defn- stream
       [out]
       (let [fs (delay (js/require "fs"))
             read-byte (fn []
                         (let [buf (js/Uint8Array. 1)]
                           (when (pos? ((aget @fs "readSync") 0 buf 0 1 nil)) (aget buf 0))))]
         (ctor 0 6 0
               (closure (fn [_] (io-ok 0)) 1 [])
               (closure (fn [n _] (io-ok (vec (take (js/Number n) (take-while some? (repeatedly read-byte)))))) 2 [])
               (closure (fn [bs _] (.call (aget out "write") out (js/Uint8Array. (to-array bs))) (io-ok 0)) 2 [])
               (closure (fn [_]
                          (loop [bs []]
                            (let [b (read-byte)]
                              (if (or (nil? b) (= b 10))
                                (io-ok (lean_string_from_utf8_unchecked (cond-> bs b (conj b))))
                                (recur (conj bs b)))))) 1 [])
               (closure (fn [s _] (.call (aget out "write") out s) (io-ok 0)) 2 [])
               (closure (fn [_] (if (aget out "isTTY") 1 0)) 1 []))))
     (defn lean_get_stdout
       []
       (stream (aget js/process "stdout")))
     (defn lean_get_stderr
       []
       (stream (aget js/process "stderr")))
     (defn lean_get_stdin
       []
       (stream (aget js/process "stdout")))
     (defn lean_io_mono_nanos_now
       []
       ((aget js/process "hrtime" "bigint")))
     (defn lean_io_mono_ms_now
       []
       (/ (lean_io_mono_nanos_now) (js/BigInt 1000000)))))


(defn lean_st_mk_ref
  [a]
  (atom a))


(defn lean_st_ref_get
  [r]
  @r)


(defn lean_st_ref_put
  [r a]
  (reset! r a)
  0)


(defn lean_st_ref_swap
  [r a]
  (first (swap-vals! r (constantly a))))


(defn lean_st_ref_take
  [r]
  (first (swap-vals! r (constantly 0))))


(defn lean_st_ref_ptr_eq
  [r1 r2]
  (if (identical? r1 r2) 1 0))


;; Marshalling between Clojure values and Lean values

(defonce ^:private types (atom {}))


(defn register-type!
  [k desc]
  (swap! types assoc k desc))


(defn registered-types
  "The structures and enumerations generated code has registered, by full
  Lean name."
  []
  @types)


(defn- lean-list->seq
  [l]
  (loop [l l acc (transient [])]
    (if (instance? Ctor l)
      (recur (proj l 1) (conj! acc (proj l 0)))
      (persistent! acc))))


(declare to-clj from-clj*)


(defn- bad-input
  [msg path]
  (#?(:clj IllegalArgumentException. :cljs js/Error.)
   (if (seq path)
     (str "leanfran: " msg " at " (pr-str path))
     (str "leanfran: " msg))))


(defn- option-desc?
  [d]
  (and (vector? d) (= :option (first d))))


(defn- field-value
  [m k d path]
  (if-not (map? m)
    (throw (bad-input "expected a map" path))
    (if (contains? m k)
      (get m k)
      (if (option-desc? d)
        nil
        (throw (bad-input (str "missing field " k) path))))))


#?(:clj
   (do
     (defn- from-sint
       [v lo hi mask label path]
       (when-not (integer? v)
         (throw (bad-input (str "expected an " label) path)))
       (when-not (<= lo v hi)
         (throw (bad-input (str v " is outside " label " [" lo ", " hi "]") path)))
       (if mask (bit-and (long v) (long mask)) (long v)))


     (defn- from-uint
       [v hi label path]
       (when-not (integer? v)
         (throw (bad-input (str "expected a " label) path)))
       (when-not (<= 0 v hi)
         (throw (bad-input (str v " is outside " label " [0, " hi "]") path)))
       (long v)))
   :cljs
   (do
     (defn- bounded
       [v lo hi label path]
       (when-not (and (integer-value? v) (<= lo v hi))
         (throw (bad-input (str "expected " label " in [" lo ", " hi "]") path)))
       (js/BigInt v))
     (defn- from-sint
       [v lo hi mask label path]
       (unsigned-bit-shift-right (bit-and mask (js/Number (bounded v lo hi label path))) 0))
     (defn- from-uint
       [v hi label path]
       (js/Number (bounded v 0 hi label path)))))


(defn- check-invariants!
  [invariants vals path]
  (doseq [[decider idxs prop] invariants]
    (when (zero? (long (clojure.core/apply decider (map vals idxs))))
      (throw (bad-input (str "invariant violated: " prop) path)))))


(defn- struct->map
  [{:keys [fields]} v]
  (into {}
        (for [[k [where i] d] fields]
          [k (to-clj d (if (= where :obj) (proj v i) (sproj v i)))])))


(defn- map->struct
  [{:keys [tag size ssize fields invariants]} m path]
  (when-not (map? m)
    (throw (bad-input "expected a map" path)))
  (let [c (ctor tag size ssize)
        vals (when (seq invariants) (transient []))]
    (doseq [[k [where i] d] fields]
      (let [x (from-clj* d (field-value m k d path) (conj path k))]
        (when vals (conj! vals x))
        (if (= where :obj) (set-obj! c i x) (sset! c i x))))
    (when vals (check-invariants! invariants (persistent! vals) path))
    c))


(defn- sum->map
  [{:keys [ctors tag-key] :or {tag-key :tag}} v]
  (let [t (if (instance? Ctor v) (tag v) v)
        {:keys [name fields]} (first (filter #(= t (:tag %)) ctors))]
    (into {tag-key name}
          (for [[k [where i] d] fields]
            [k (to-clj d (if (= where :obj) (proj v i) (sproj v i)))]))))


(defn- map->sum
  [{:keys [ctors tag-key] :or {tag-key :tag}} m path]
  (when-not (map? m)
    (throw (bad-input "expected a map" path)))
  (let [tag-val (get m tag-key)
        {:keys [tag size ssize fields invariants]}
        (or (first (filter #(= tag-val (:name %)) ctors))
            (throw (bad-input (str "no constructor " (pr-str tag-val)
                                   "; expected one of " (mapv :name ctors))
                              (conj path tag-key))))]
    (if (and (zero? size) (zero? ssize))
      tag
      (let [c (ctor tag size ssize)
            vals (when (seq invariants) (transient []))]
        (doseq [[k [where i] d] fields]
          (let [x (from-clj* d (field-value m k d path) (conj path k))]
            (when vals (conj! vals x))
            (if (= where :obj) (set-obj! c i x) (sset! c i x))))
        (when vals (check-invariants! invariants (persistent! vals) path))
        c))))


(defn to-clj
  [d v]
  (if (keyword? d)
    (case d
      (:nat :int) #?(:clj v :cljs (external v))
      :bool (not (zero? (long v)))
      :string v
      :bytes #?(:clj (utf8-bytes v) :cljs (js/Uint8Array. (to-array v)))
      :char #?(:cljs (js/String.fromCodePoint v) :clj (let [cp (long v)] (if (< cp 0x10000) (char cp) (String. (Character/toChars cp)))))
      (:u8 :u16 :u32) v
      :u64 #?(:clj (u64->nat v) :cljs (external (u64-lit v)))
      :i8 (s8 v)
      :i16 (s16 v)
      :i32 (s32 v)
      :i64 #?(:clj (long v) :cljs (external (i64-lit v)))
      :float v
      :unit nil)
    (case (first d)
      :list (clojure.core/apply list (map #(to-clj (second d) %) (lean-list->seq v)))
      :array (mapv #(to-clj (second d) %) v)
      :option (when (instance? Ctor v) (to-clj (second d) (proj v 0)))
      :prod [(to-clj (nth d 1) (proj v 0)) (to-clj (nth d 2) (proj v 1))]
      :field1 {(nth d 1) (to-clj (nth d 2) v)}
      :fin #?(:clj v :cljs (external v))
      :subtype (to-clj (nth d 1) v)
      :io (if (zero? (tag v))
            (to-clj (second d) (proj v 0))
            (let [e (proj v 0)
                  msg (when (instance? Ctor e) (some #(when (string? %) %) (seq ^objects #?(:clj (.objs ^Ctor e) :cljs (.-os e)))))]
              (throw (ex-info (str "leanfran: IO error" (when msg (str ": " msg))) {:error e}))))
      :map (into {} (map (fn [p] [(to-clj (nth d 1) (proj p 0)) (to-clj (nth d 2) (proj p 1))]) (lean-list->seq v)))
      :set (into #{} (map #(to-clj (second d) %) (lean-list->seq v)))
      :ref (let [t (get @types (second d))]
             (case (:kind t)
               :struct (struct->map t v)
               :enum (nth (:ctors t) (tag v))
               :sum (sum->map t v))))))


(defn- from-clj*
  [d v path]
  (when (vector? d)
    (case (first d)
      (:list :array) (when-not (sequential? v) (throw (bad-input "expected a sequence" path)))
      :prod (when-not (and (sequential? v) (= 2 (count v))) (throw (bad-input "expected a pair" path)))
      nil))
  (if (keyword? d)
    (case d
      :nat (do
             (when-not (#?(:clj integer? :cljs integer-value?) v) (throw (bad-input "expected a natural number" path)))
             (let [n #?(:clj (norm (bigint v)) :cljs (js/BigInt v))]
               (when (neg? n) (throw (bad-input (str n " is not a natural number") path)))
               n))
      :int (do
             (when-not (#?(:clj integer? :cljs integer-value?) v) (throw (bad-input "expected an integer" path)))
             #?(:clj (norm (bigint v)) :cljs (js/BigInt v)))
      :bool (case v true 1 false 0
                  (throw (bad-input "expected a boolean" path)))
      :string (if (string? v) v
                  (throw (bad-input "expected a string" path)))
      :char (let [cp (cond
                       #?@(:clj [(char? v) (int v)])
                       (and (string? v) (seq v)) (.codePointAt ^String v 0)
                       (#?(:clj integer? :cljs integer-value?) v) v)]
              (when-not (and cp (<= 0 cp 0x10ffff) (not (<= 0xd800 cp 0xdfff))
                             (or (not (string? v)) (= (count v) (if (> cp 65535) 2 1))))
                (throw (bad-input "expected a character" path)))
              #?(:clj (long cp) :cljs (js/Number cp)))
      :bytes (cond
               #?@(:clj [(bytes? v) (mapv #(bit-and 255 (long %)) v)]
                   :cljs [(instance? js/Uint8Array v) (vec (js/Array.from v))])
               (vector? v) (from-clj* [:array :u8] v path)
               :else (throw (bad-input "expected a byte array" path)))
      :u8 (from-uint v 255 "UInt8" path)
      :u16 (from-uint v 65535 "UInt16" path)
      :u32 (from-uint v 4294967295 "UInt32" path)
      :u64 #?(:cljs (bounded v 0 (u64-lit -1) "UInt64" path)
              :clj (do
                     (when-not (integer? v) (throw (bad-input "expected a UInt64" path)))
                     (let [n (bigint v)]
                       (when-not (<= 0N n 18446744073709551615N)
                         (throw (bad-input (str v " is outside UInt64 [0, 18446744073709551615]") path)))
                       (low64 n))))
      :i8 (from-sint v -128 127 0xFF "Int8" path)
      :i16 (from-sint v -32768 32767 0xFFFF "Int16" path)
      :i32 (from-sint v -2147483648 2147483647 0xFFFFFFFF "Int32" path)
      :i64 #?(:clj (from-sint v Long/MIN_VALUE Long/MAX_VALUE nil "Int64" path) :cljs (bounded v (js/BigInt "-9223372036854775808") (js/BigInt "9223372036854775807") "Int64" path))
      :float (if (number? v) (double v) (throw (bad-input "expected a number" path)))
      :unit 0)
    (case (first d)
      :list (let [item-d (second d)
                  xs (vec v)
                  n (count xs)]
              (loop [i (dec n) acc (identity 0)]
                (if (neg? i)
                  acc
                  (recur (dec i) (ctor 1 2 0 (from-clj* item-d (nth xs i) (conj path i)) acc)))))
      :array (let [item-d (second d)]
               (vec (map-indexed (fn [i x] (from-clj* item-d x (conj path i))) v)))
      :option (if (nil? v) 0 (ctor 1 1 0 (from-clj* (second d) v path)))
      :prod (ctor 0 2 0 (from-clj* (nth d 1) (nth v 0) (conj path 0)) (from-clj* (nth d 2) (nth v 1) (conj path 1)))
      :field1 (from-clj* (nth d 2) (field-value v (nth d 1) (nth d 2) path) (conj path (nth d 1)))
      :fin (let [bound (second d)]
             (when-not (#?(:clj integer? :cljs integer-value?) v)
               (throw (bad-input (str "expected Fin " bound) path)))
             (let [x #?(:clj (norm (bigint v)) :cljs (js/BigInt v))]
               (when-not (and (<= 0 x) (< x bound))
                 (throw (bad-input (str x " is outside Fin " bound) path)))
               x))
      :subtype (let [lv (from-clj* (nth d 1) v path)]
                 (when (zero? (long ((nth d 2) lv)))
                   (throw (bad-input (str "invariant violated: " (nth d 3)) path)))
                 lv)
      :map (let [kd (nth d 1) vd (nth d 2)]
             (reduce (fn [acc [k x]]
                       (ctor 1 2 0 (ctor 0 2 0 (from-clj* kd k (conj path k)) (from-clj* vd x (conj path k))) acc))
                     0 (reverse (seq v))))
      :set (let [item-d (second d)]
             (reduce (fn [acc x] (ctor 1 2 0 (from-clj* item-d x path) acc)) 0 (reverse (seq v))))
      :ref (let [t (get @types (second d))]
             (case (:kind t)
               :struct (map->struct t v path)
               :enum (let [i (.indexOf ^java.util.List (:ctors t) v)]
                       (if (neg? i)
                         (throw (bad-input (str "no constructor " (pr-str v)
                                                "; expected one of " (pr-str (:ctors t)))
                                           path))
                         (long i)))
               :sum (map->sum t v path))))))


(defn from-clj
  [d v]
  (from-clj* d v []))


(defn check-arity!
  [args n]
  (when-not (= n (count args))
    (throw (bad-input "wrong number of arguments" []))))


(deftype ^:private DirectValue
  [descriptor value])


(defn direct-in
  "Check a direct argument against the generated parameter descriptor."
  [d x]
  (if (instance? DirectValue x)
    (if (= d (.-descriptor ^DirectValue x))
      (.-value ^DirectValue x)
      (throw (bad-input "wrong direct value type" [])))
    (from-clj d x)))


(defn direct-out
  "Keep structures and constructors in their Lean representation."
  [d x]
  (case (when (vector? d) (first d))
    (:ref :field1) (DirectValue. d x)
    :io (if (zero? (tag x)) (direct-out (second d) (proj x 0)) (to-clj d x))
    (to-clj d x)))


(defn direct-constructor
  "Build a positional constructor for a parameter descriptor. A sum takes its tag first."
  [d]
  (if (= :field1 (first d))
    (fn [x] (DirectValue. d (direct-in (nth d 2) x)))
    (fn [& args]
      (let [{:keys [kind ctors] :as t} (get @types (second d))]
        (if (= :enum kind)
          (do (check-arity! args 1)
              (DirectValue. d (from-clj d (first args))))
          (let [{:keys [tag fields size ssize invariants]}
                (if (= :sum kind)
                  (or (some #(when (= (:name %) (first args)) %) ctors)
                      (throw (bad-input "unknown constructor" [])))
                  t)
                xs (if (= :sum kind) (rest args) args)]
            (when-not fields (throw (bad-input "unknown direct type" [])))
            (check-arity! xs (count fields))
            (let [vs (mapv (fn [[_ _ fd] x] (direct-in fd x)) fields xs)
                  c (if (and (zero? size) (zero? ssize)) tag (ctor tag size ssize))]
              (check-invariants! invariants vs [])
              (doseq [[[_ [where i]] v] (map vector fields vs)]
                (if (= :obj where) (set-obj! c i v) (sset! c i v)))
              (DirectValue. d c))))))))


(defn direct-field
  "Read a named field or the discriminant of a direct value."
  [x k]
  (when-not (instance? DirectValue x) (throw (bad-input "expected a direct value" [])))
  (let [[shape key inner] (.-descriptor ^DirectValue x)
        v (.-value ^DirectValue x)
        {:keys [kind fields ctors tag-key] :or {tag-key :tag}} (get @types key)
        variant (when (= :sum kind) (some #(when (= (tag v) (:tag %)) %) ctors))
        field (some #(when (= k (first %)) %) (or (:fields variant) fields))]
    (cond
      (and (= :field1 shape) (= k key)) (direct-out inner v)
      (and variant (= k tag-key)) (:name variant)
      (and (= :enum kind) (= k tag-key)) (nth ctors (tag v))
      field (let [[_ [where i] fd] field]
              (direct-out fd (if (= :obj where) (proj v i) (sproj v i))))
      :else (throw (bad-input "unknown direct field" [k])))))


#?(:clj
   (do
     ;; Calls of Clojure functions

     (def ^:private failed-loads
       "The namespaces that could not be loaded."
       (atom #{}))


     (defn- load-namespace!
       "Load the namespace `ns` of the var `sym`, unless that failed before or a
  namespace is being loaded, which may be one that `ns` needs."
       [ns sym]
       (when-not (or (seq @#'clojure.core/*pending-paths*) (contains? (loaded-libs) ns) (contains? @failed-loads ns))
         (let [undefined? (nil? (find-ns ns))
               failed (fn []
                        (swap! failed-loads conj ns)
                        (when undefined? (remove-ns ns))
                        (dosync (commute @#'clojure.core/*loaded-libs* disj ns)))]
           (try
             (requiring-resolve sym)
             (catch Exception _ (failed))
             (catch LinkageError _ (failed))))))


     (defn clj-var
       "The var `name` of the namespace `ns`, which the first call outside the load of
  a namespace loads. Nil when the namespace is not loaded, or when the var has no
  value yet."
       [ns name]
       (let [find (fn []
                    (when-let [^clojure.lang.Var v (some-> ^clojure.lang.Namespace (find-ns ns) (.findInternedVar name))]
                      (when (.isBound v) v)))]
         (or (find)
             (do (load-namespace! ns (symbol (str ns) (str name)))
                 (find)))))


     (defn clj-function
       "The var `name` of the namespace `ns`, as `clj-var`."
       [ns name]
       (or (clj-var ns name)
           (throw (ex-info (str "leanfran: cannot find the Clojure function " ns "/" name) {:function (symbol (str ns) (str name))}))))


     (defn clj-chars?
       "Whether every `Char` of the Lean value `v` is a Clojure character."
       [d v]
       (if (keyword? d)
         (or (not= :char d) (< (long v) 0x10000))
         (let [fields (fn [fields]
                        (every? (fn [[_ [where i] d]] (clj-chars? d (if (= where :obj) (proj v i) (sproj v i)))) fields))]
           (case (first d)
             (:list :set) (every? #(clj-chars? (second d) %) (lean-list->seq v))
             :array (every? #(clj-chars? (second d) %) v)
             :option (or (not (instance? Ctor v)) (clj-chars? (second d) (proj v 0)))
             :prod (and (clj-chars? (nth d 1) (proj v 0)) (clj-chars? (nth d 2) (proj v 1)))
             :field1 (clj-chars? (nth d 2) v)
             :fin true
             :subtype (clj-chars? (nth d 1) v)
             :io (clj-chars? (second d) v)
             :map (every? #(clj-chars? [:prod (nth d 1) (nth d 2)] %) (lean-list->seq v))
             :ref (let [t (get @types (second d))]
                    (case (:kind t)
                      :struct (fields (:fields t))
                      :enum true
                      :sum (let [tag (if (instance? Ctor v) (tag v) v)]
                             (fields (:fields (first (filter #(= tag (:tag %)) (:ctors t)))))))))))))
   :cljs
   (do
     (defn clj-chars?
       [_ _]
       true)))


(defn lean_panic_fn_borrowed
  [dflt msg]
  (lean_panic_fn dflt msg))


(defn lean_sorry
  [_synthetic]
  (throw (ex-info "leanfran: executed 'sorry'" {})))


(defn lean_array_propagate_mark
  [_ ys]
  ys)


#?(:clj
   (do
     (defn lean_uint64_of_nat_mk
       [a]
       (low64 a))


     (defn lean_float_of_bits
       [a]
       (Double/longBitsToDouble (long a)))


     (defn lean_float_to_bits
       [a]
       (Double/doubleToRawLongBits (double a)))


     (defn lean_float_to_uint64
       [a]
       (let [a (double a)]
         (cond
           (not (<= 0.0 a)) 0
           (>= a 1.8446744073709552E19) -1
           (< a 9.223372036854775807E18) (long a)
           :else (.longValue (.toBigInteger (bigdec a))))))))


#?(:clj
   (defmacro describe!
     [f data]
     (when (:ns &env) `(attach-descriptor! ~f ~data)))
   :cljs
   (do
     (defn attach-descriptor!
       [f data]
       (set! (.-leanfranDescriptor f) data)
       f)

     (defn descriptor
       [v]
       (.-leanfranDescriptor (if (var? v) @v v)))))
