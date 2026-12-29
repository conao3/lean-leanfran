(ns check
  (:require
    [compare.contract :as contract]
    [external.choice]
    [external.deep]
    [external.deep.inner]
    [external.settings]
    [generated.same :as same]
    [generated.flags]
    [generated.nested :as nested]
    [generated.report :as report]
    [generated.shapes :as shapes]
    [generated.shapes.area :as area]))


(defn check!
  [expected actual]
  (when (not= expected actual)
    (throw (ex-info "unexpected value" {:expected expected :actual actual}))))


(let [point {:x 1 :y 2}
      rect (area/place {:point point})]
  (check! {:origin point :width 3 :height 4} rect)
  (check! 12 (report/total [{:label "" :origin point :size rect}]))
  (check! 30 (area/area {:origin point :width 5 :height 6})))


(check! {:value 5} (area/count {:value 4}))
(check! 6 (area/shape-count {:count 6}))


(let [packet (area/packet :ready)]
  (check! {:payload :ready} packet)
  (check! :ready (report/status packet)))


(check! true (report/boolean {:payload true}))
(check! 0 (shapes/status-code :ready))
(check! 1 (shapes/status-code :busy))

(check! {:enabled true} (area/main-flag {:enabled true}))
(check! {:enabled false} (report/external-flag {:enabled false}))
(check! {:value 3} (report/setting {:value 3}))
(check! 7 (report/grams (area/weigh 7)))

(check! 2 (same/same 1))
(check! 3 (same/twice 1))
(check! {:y 2} (nested/into {:x 1}))
(check! {:x 3} (nested/out {:y 2}))

(assert (= 4 (contract/refined 4)))
(assert (= 0 (contract/finite 0)))
(assert (= 255 (contract/finite 255)))
(assert (= [0 255] (mapv #(bit-and % 0xff) (contract/binary (byte-array [0 -1])))))
(assert (= 9 (contract/basic 9)))
(doseq [n [1 7]]
  (let [ticket {:count n :label "猫猫猫"}]
    (assert (= ticket (contract/checked ticket)))))
(doseq [reject [#(contract/refined 5)
                #(contract/finite 256)
                #(contract/checked {:count 0 :label ""})
                #(contract/checked {:count 4 :label ""})
                #(contract/checked {:count 8 :label ""})
                #(contract/checked {:count 1 :label "abcd"})]]
  (assert (try (reject) false (catch Exception _ true))))
