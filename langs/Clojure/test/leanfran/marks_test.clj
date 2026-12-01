(ns leanfran.marks-test
  (:require
    [clojure.test :as t]
    [leanfran.marks :as marks]))


(t/deftest marks-of-a-function
  (t/is (nil? (marks/of {:doc "f"})))
  (t/is (= {:refines 'a/f :requires 'p :ensures [["x" 'q] ["y_1" 'r]]}
           (marks/of '{:refines a/f :requires p :ensures {x q y_1 r}})))
  (t/is (= '{:ensures [["b" q] ["a" r]]} (marks/of '{:ensures [b q :a r]})))
  (t/is (= ["refines" "b" "a"] (marks/labels (marks/of '{:refines f :requires p :ensures [b q a r]}))))
  (t/is (= [] (marks/labels (marks/of '{:requires p}))))
  (t/is (= '[f p q] (marks/specs (marks/of '{:refines f :requires p :ensures {x q}})))))


(t/deftest mistakes-in-marks
  (let [mistake (fn [m] ((juxt :problem marks/labels) (marks/of m)))]
    (t/is (= ["invalid ensures label 'Bad-label'; expected lowercase letters, digits and underscores after a lowercase letter" ["model"]]
             (mistake '{:ensures {Bad-label q}})))
    (t/is (= ["the ensures label 'refines' is reserved" ["refines" "ok"]] (mistake '{:refines f :ensures [refines q ok r]})))
    (t/is (= ["duplicate ensures label 'a'" ["a"]] (mistake '{:ensures [a q a r]})))
    (t/is (= [":refines takes the name of a function of a deflean block, not \"f\"" ["model"]] (mistake '{:refines "f"})))
    (t/is (= [":ensures a takes the name of a function of a deflean block, not (fn [x] x)" ["model"]]
             (mistake '{:ensures {a (fn [x] x)}})))
    (t/is (= [":ensures takes a map from labels to functions of deflean blocks" ["model"]] (mistake '{:ensures q})))))


(t/deftest attributes-and-arities
  (t/is (= [{:doc "F." :refines 'g :private true} '([x Int] Int x)]
           (marks/attributes (list (with-meta 'f {:private true}) "F." '{:refines g} '[x Int] 'Int 'x))))
  (t/is (= [nil '(([] Int 1))] (marks/attributes '(f ([] Int 1))))))
