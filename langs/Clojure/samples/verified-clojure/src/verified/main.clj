(ns verified.main
  (:require
    [leanfran.typed :as lt]
    [verified.sort :as sort]
    [verified.sum :as sum]))


(defn -main
  [& _]
  (prn (sort/sort-ints [5 3 9 1 3]))
  (prn (sum/sum-to 1000) (sum/sum-to-fast 1000000))
  (doseq [v [#'sort/sort-ints #'sum/sum-to-fast]]
    (println "check" (str (symbol v)) (:pass? (lt/check v))))
  (doseq [v [#'sort/insert-sorted #'sort/sort-ints #'sum/sum-to-fast]]
    (println "check-translation" (str (symbol v)) (:pass? (lt/check-translation v)))))
