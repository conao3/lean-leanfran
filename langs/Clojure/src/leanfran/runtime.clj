(ns leanfran.runtime
  "Runtime for Clojure code generated from Lean IR.

  Functions named `lean_*` implement the C symbols of Lean's `@[extern]`
  declarations, so generated code calls `leanfran.runtime/<C symbol>`.
  Value representation:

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
  (:import
    (clojure.lang
      BigInt)
    (java.nio.charset
      StandardCharsets)))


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
  nil)


(defn unreachable
  []
  (throw (ex-info "leanfran: unreachable code" {})))


;; Closures and tail calls

(declare apply-v)


(deftype Closure
  [f ^long arity args]

  clojure.lang.IFn

  (invoke [this] (apply-v this []))


  (invoke [this a] (apply-v this [a]))


  (invoke [this a b] (apply-v this [a b]))


  (invoke [this a b c] (apply-v this [a b c]))


  (invoke [this a b c d] (apply-v this [a b c d]))


  (applyTo [this xs] (apply-v this (vec xs))))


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


;; Link check

(defn check-symbols!
  [syms]
  (let [missing (remove #(ns-resolve 'leanfran.runtime (symbol %)) syms)]
    (when (seq missing)
      (throw (ex-info (str "leanfran: the runtime does not define " (vec missing))
                      {:missing (vec missing)})))))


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
  (unchecked-long (double (f32 a))))


;; Float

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
  (Math/pow (double a) (double b)))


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
  (reduce #(apply f %1 %2) init (.toArray (.codePoints s))))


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
  (count a))


(defn lean_array_size
  [a]
  (count a))


(defn lean_array_push
  [a v]
  (conj a v))


(defn lean_array_pop
  [a]
  (if (empty? a) a (pop a)))


(defn lean_array_fget
  [a i]
  (nth a i))


(defn lean_array_fget_borrowed
  [a i]
  (nth a i))


(defn lean_array_uget
  [a i]
  (nth a i))


(defn lean_array_uget_borrowed
  [a i]
  (nth a i))


(defn lean_array_fset
  [a i v]
  (assoc a i v))


(defn lean_array_uset
  [a i v]
  (assoc a i v))


(defn lean_mk_array
  [n v]
  (vec (repeat n v)))


(def ^:dynamic *raise-panics*
  "Whether a Lean panic throws an exception with `::panic` data instead of
  printing its message and returning the default value, as in a specification
  that `leanfran.typed/check` runs."
  false)


(defn lean_panic_fn
  [dflt msg]
  (if *raise-panics*
    (throw (ex-info (str/replace msg #"^PANIC at .*?:\d+:\d+: " "") {::panic true}))
    (binding [*out* *err*]
      (println msg)))
  dflt)


(defn lean_array_get_panic
  [dflt]
  (lean_panic_fn dflt "Error: index out of bounds"))


(defn lean_array_get
  [dflt a i]
  (if (< i (count a)) (nth a i) (lean_array_get_panic dflt)))


(defn lean_array_get_borrowed
  [dflt a i]
  (lean_array_get dflt a i))


(defn lean_array_set
  [a i v]
  (if (< i (count a)) (assoc a i v) a))


(defn lean_array_fswap
  [a i j]
  (assoc a i (nth a j) j (nth a i)))


(defn lean_array_swap
  [a i j]
  (if (and (< i (count a)) (< j (count a))) (lean_array_fswap a i j) a))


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
  (lean_float_to_string (double a)))


;; ByteArray and FloatArray: vectors of byte values (Long) and of doubles.

(defn lean_byte_array_mk
  [a]
  a)


(defn lean_mk_empty_byte_array
  [_]
  [])


(defn lean_byte_array_size
  [a]
  (count a))


(defn- compare-bytes
  ^long [a b]
  (let [n (min (count a) (count b))]
    (loop [i 0]
      (if (= i n)
        (Long/compare (count a) (count b))
        (let [c (Long/compare (nth a i) (nth b i))]
          (if (zero? c) (recur (inc i)) c))))))


(defn lean_byte_array_dec_lt
  [a b]
  (bool (neg? (compare-bytes a b))))


;; The result is the index of the constructor of Ordering.
(defn lean_byte_array_compare
  [a b]
  (inc (Integer/signum (compare-bytes a b))))


(defn lean_byte_array_push
  [a b]
  (conj a b))


(defn lean_byte_array_get
  [a i]
  (if (and (instance? Long i) (< (long i) (count a))) (nth a i) 0))


(defn lean_byte_array_set
  [a i b]
  (if (and (instance? Long i) (< (long i) (count a))) (assoc a i b) a))


(defn lean_byte_array_copy_slice
  [src src-off dest dest-off len _exact]
  (let [src-off (min src-off (count src))
        n (min len (- (count src) src-off))
        dest-off (min dest-off (count dest))]
    (vec (concat (subvec dest 0 dest-off)
                 (subvec src src-off (+ src-off n))
                 (subvec dest (min (count dest) (+ dest-off n)))))))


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
  (String. (utf8-bytes a) java.nio.charset.StandardCharsets/UTF_8))


(defn lean_float_array_mk
  [a]
  a)


(defn lean_float_array_size
  [a]
  (count a))


(defn lean_float_array_push
  [a d]
  (conj a d))


(defn lean_float_array_fget
  [a i]
  (nth a i))


(defn lean_float_array_get
  [a i]
  (if (and (instance? Long i) (< (long i) (count a))) (nth a i) 0.0))


(defn lean_float_array_set
  [a i d]
  (if (and (instance? Long i) (< (long i) (count a))) (assoc a i d) a))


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
  (future (apply c 0)))


(defn lean_task_map
  [f t _prio _sync]
  (future (apply f @t)))


(defn lean_task_bind
  [x f _prio _sync]
  (future @(apply f @x)))


(defn lean_task_get_own
  [t]
  @t)


(defn lean_dbg_trace
  [s f]
  (binding [*out* *err*] (println s))
  (apply f 0))


;; IO: an `IO` action returns `EST.Out`, `ok` (tag 0) with the value or
;; `error` (tag 1) with the `IO.Error`. A `BaseIO` or `ST` action, which cannot
;; fail, returns the value itself. The world argument is erased.

(defn- io-ok
  [a]
  (ctor 0 1 0 a))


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
  (norm (bigint (System/nanoTime))))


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
  (IllegalArgumentException.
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
  (long v))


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
      :nat v
      :int v
      :bool (not (zero? (long v)))
      :string v
      :char (let [cp (long v)] (if (< cp 0x10000) (char cp) (String. (Character/toChars cp))))
      (:u8 :u16 :u32) v
      :u64 (u64->nat v)
      :i8 (s8 v)
      :i16 (s16 v)
      :i32 (s32 v)
      :i64 (long v)
      :float v
      :unit nil
      :raw v)
    (case (first d)
      :list (clojure.core/apply list (map #(to-clj (second d) %) (lean-list->seq v)))
      :array (mapv #(to-clj (second d) %) v)
      :option (when (instance? Ctor v) (to-clj (second d) (proj v 0)))
      :prod [(to-clj (nth d 1) (proj v 0)) (to-clj (nth d 2) (proj v 1))]
      :field1 {(nth d 1) (to-clj (nth d 2) v)}
      :fin v
      :subtype (to-clj (nth d 1) v)
      :io (if (zero? (tag v))
            (to-clj (second d) (proj v 0))
            (let [e (proj v 0)
                  msg (when (instance? Ctor e) (some #(when (string? %) %) (seq ^objects (.objs ^Ctor e))))]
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
  (if (keyword? d)
    (case d
      :nat (do
             (when-not (integer? v) (throw (bad-input "expected a natural number" path)))
             (let [n (norm (bigint v))]
               (when (neg? n) (throw (bad-input (str n " is not a natural number") path)))
               n))
      :int (do
             (when-not (integer? v) (throw (bad-input "expected an integer" path)))
             (norm (bigint v)))
      :bool (case v true 1 false 0
                  (throw (bad-input "expected a boolean" path)))
      :string (if (string? v) v
                  (throw (bad-input "expected a string" path)))
      :char (cond
              (char? v) (long (int v))
              (string? v) (long (.codePointAt ^String v 0))
              (integer? v) (long v)
              :else (throw (bad-input "expected a character" path)))
      :u8 (from-uint v 255 "UInt8" path)
      :u16 (from-uint v 65535 "UInt16" path)
      :u32 (from-uint v 4294967295 "UInt32" path)
      :u64 (do
             (when-not (integer? v) (throw (bad-input "expected a UInt64" path)))
             (let [n (bigint v)]
               (when-not (<= 0N n 18446744073709551615N)
                 (throw (bad-input (str v " is outside UInt64 [0, 18446744073709551615]") path)))
               (low64 n)))
      :i8 (from-sint v -128 127 0xFF "Int8" path)
      :i16 (from-sint v -32768 32767 0xFFFF "Int16" path)
      :i32 (from-sint v -2147483648 2147483647 0xFFFFFFFF "Int32" path)
      :i64 (from-sint v Long/MIN_VALUE Long/MAX_VALUE nil "Int64" path)
      :float (if (number? v) (double v) (throw (bad-input "expected a number" path)))
      :unit 0
      :raw v)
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
             (when-not (integer? v)
               (throw (bad-input (str "expected Fin " bound) path)))
             (let [x (norm (bigint v))]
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
                        (fields (:fields (first (filter #(= tag (:tag %)) (:ctors t))))))))))))


(defn lean_panic_fn_borrowed
  [dflt msg]
  (lean_panic_fn dflt msg))


(defn lean_sorry
  [_synthetic]
  (throw (ex-info "leanfran: executed 'sorry'" {})))


(defn lean_array_propagate_mark
  [_ ys]
  ys)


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
      :else (.longValue (.toBigInteger (bigdec a))))))
