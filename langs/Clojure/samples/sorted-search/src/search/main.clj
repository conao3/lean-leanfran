(ns search.main
  (:require
    [clojure.test.check.generators :as gen]
    [leanfran.typed :as lt]
    [search.core :as search]))


(defn -main
  [& _]
  (prn (search/sorted-member? 5 '(1 3 5 7)))
  (prn (search/sorted-member? 4 '(1 3 5 7)))
  (prn (search/sorted-member? 1 '(2 1)))
  (println "check" (:pass? (lt/check #'search/sorted-member?
                                     {:gens {'xs (gen/fmap #(apply list (sort %)) (gen/vector gen/small-integer))}})))
  (println "check-translation" (:pass? (lt/check-translation #'search/sorted-member?))))
