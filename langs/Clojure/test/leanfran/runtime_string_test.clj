(ns leanfran.runtime-string-test
  (:require
    [clojure.test :as t]
    [leanfran.runtime :as rt]))


(t/deftest utf8-extract-enforces-boundary-rules-and-bignums
  (let [huge (apply *' (repeat 100 2))]
    (t/is (= "aéb" (rt/lean_string_utf8_extract "aéb" 0 2)))
    (t/is (= "éb" (rt/lean_string_utf8_extract "aéb" 1 2)))
    (t/is (= "" (rt/lean_string_utf8_extract "aéb" 2 3)))
    (t/is (= "" (rt/lean_string_utf8_extract "aéb" 2 4)))
    (t/is (= "" (rt/lean_string_utf8_extract "aéb" 3 2)))
    (t/is (= "éb" (rt/lean_string_utf8_extract "aéb" 1 huge)))
    (t/is (= "" (rt/lean_string_utf8_extract "aéb" huge (+' huge 1))))
    (t/is (= 65 (rt/lean_string_utf8_get "aéb" 2)))
    (t/is (= 3 (rt/lean_string_utf8_next "aéb" 2)))
    (t/is (= (-' huge 1) (rt/lean_string_utf8_prev "aéb" huge)))
    (t/is (= "aéb" (rt/lean_string_utf8_set "aéb" 2 (int \X))))))


(t/deftest utf8-position-scan-runs-in-linear-time
  (let [big (apply str (repeat 7500 "aé日本"))
        t0 (System/nanoTime)
        cnt (loop [pos 0 acc 0]
              (if (zero? (rt/lean_string_utf8_at_end big pos))
                (do (rt/lean_string_utf8_get big pos)
                    (recur (rt/lean_string_utf8_next big pos) (inc acc)))
                acc))
        elapsed-ms (/ (- (System/nanoTime) t0) 1e6)]
    (t/is (= 30000 cnt))
    (t/is (< elapsed-ms 1500.0))))
