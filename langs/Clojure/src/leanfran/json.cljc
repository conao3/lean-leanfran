(ns leanfran.json
  "JSON values and JSON Schema for Lean types. Requires Malli."
  (:require
    #?(:clj [clojure.data.json :as json])
    [clojure.walk :as walk]
    [leanfran.types :as types]
    [malli.json-schema :as schema]))


(defn write-str
  "Encode a JSON value, preserving arbitrary precision integers as JSON numbers."
  [value]
  (let [value (walk/postwalk
                (fn [x]
                  #?(:clj (if (bytes? x) (mapv #(bit-and 255 %) x) x)
                     :cljs (if (instance? js/Uint8Array x) (vec (js/Array.from x)) x)))
                value)]
    #?(:clj (json/write-str value)
       :cljs (js/JSON.stringify
               (clj->js value)
               (fn [_ v]
                 (if (= "bigint" (js* "typeof ~{}" v))
                   ((aget js/JSON "rawJSON") (str v))
                   v))))))


(defn read-str
  "Decode JSON with keyword keys. Large integers retain their exact decimal value."
  [s]
  #?(:clj (json/read-str s :key-fn keyword)
     :cljs (js->clj
             (js/JSON.parse
               s
               (fn [_ v context]
                 (if (and (number? v) (not (js/Number.isSafeInteger v))
                          (re-matches #"-?[0-9]+" (aget context "source")))
                   (js/BigInt (aget context "source"))
                   v)))
             :keywordize-keys true)))


(defn json-schema
  "JSON Schema of a Lean type written as a DSL term."
  [t]
  (schema/transform (types/malli-schema t)))
