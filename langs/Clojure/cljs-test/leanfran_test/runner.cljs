(ns leanfran-test.runner
  (:require
    [leanfran-test.contract :as contract]
    [leanfran-test.portable :as portable]
    [leanfran-test.vectors :as vectors]
    [leanfran.runtime :as rt]))


(defn check
  [ok]
  (when-not ok (throw (js/Error. "Lean contract mismatch"))))


(defn rejects
  [f]
  (check (try (f) false (catch :default _ true))))


(let [row {:label "😀" :active true :count (js/BigInt "9007199254740993") :delta -3}
      choice {:tag :row :value row}
      ticket {:count 7 :label "😀ab"}
      hi (js/BigInt "18446744073709551615")
      lo (js/BigInt "-9223372036854775808")
      payload [0 128 255]]
  (check (= 43 (portable/call-host 21)))
  (check (= (:count row) (portable/wide-nat nil) (portable/wide-size nil)))
  (check (= (- (:count row)) (portable/wide-int nil) (portable/signed-size nil)))
  (check (= hi (portable/wide-word nil)))
  (check (= lo (portable/signed-word nil)))
  (check (= row (contract/record row)))
  (check (= choice (contract/variant choice)))
  (check (= ticket (contract/checked ticket)))
  (doseq [bad [0 4 8]] (rejects #(contract/checked (assoc ticket :count bad))))
  (rejects #(contract/checked (assoc ticket :label "abcd")))
  (check (= '([nil 255]) (contract/containers '([nil 255]))))
  (check (= 255 (contract/finite 255)))
  (rejects #(contract/finite 256))
  (check (= 4 (contract/refined 4)))
  (rejects #(contract/refined 5))
  (check (= [255 [-128 [hi lo]]] (contract/widths 255 -128 hi lo)))
  (rejects #(contract/widths 0 0 9007199254740992.0 0))
  (check (= payload (vec (js/Array.from (contract/binary (js/Uint8Array. (to-array payload)))))))
  (rejects #(contract/binary [256]))
  (check (= 12 (rt/direct-field (contract/direct--record (contract/construct--record--0 "ok" true 12 0)) :count)))
  (doseq [bad ["" "ab" "\ud800" 55296 1114112]] (rejects #(rt/from-clj :char bad)))
  (check (= 42 (contract/basic 42)))
  (check (= 4 (rt/to-clj :nat (rt/lean_string_utf8_byte_size "😀"))))
  (check (= "NaN" (rt/lean_float_to_string ##NaN)))
  (check (= "-inf" (rt/lean_float_to_string ##-Inf)))
  (check (= "inf" (rt/lean_float_to_string ##Inf))))


(println (vectors/report nil))
