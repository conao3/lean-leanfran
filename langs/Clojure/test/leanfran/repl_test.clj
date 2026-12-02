(ns leanfran.repl-test
  (:require
    [clojure.data.json :as json]
    [clojure.java.io :as io]
    [clojure.test :as t]
    [leanfran.repl :as repl]
    [leanfran.typed :as typed])
  (:import
    (java.nio.file
      Files
      StandardCopyOption)
    (java.nio.file.attribute
      FileAttribute)))


(defn- subject
  []
  true)


(def ^:private id (str (symbol #'subject)))
(def ^:private proof {:label "ok" :status "proved" :file "lean/Proofs/Test.lean" :line 3 :axioms ["propext"]})


(defn- test-project
  [f]
  (let [root (.toFile (Files/createTempDirectory "leanfran-repl-test" (make-array FileAttribute 0)))]
    (try
      (spit (io/file root "deps.edn") "{}")
      (f root)
      (finally (doseq [p (reverse (file-seq root))] (io/delete-file p))))))


(defn- write-lock!
  [root obligation]
  (let [fp (io/file root "leanfran.lock")
        temp (io/file root "new-lock")]
    (spit temp (json/write-str {:format "leanfran-lock"
                                :languages {:clojure {:functions [{:id id :model "LeanCljModel.Leanfran.ReplTest.subject"
                                                                   :obligations [obligation]}]}}}))
    (Files/move (.toPath temp) (.toPath fp) (into-array StandardCopyOption [StandardCopyOption/REPLACE_EXISTING]))))


(t/deftest sync-and-check-only-report-a-new-lock
  (test-project
    (fn [root]
      (write-lock! root proof)
      (let [opts {:dir root :require-proved? true}
            cli (atom {:exit 0 :stdout "output" :stderr ""})
            write? (atom false)]
        (with-redefs [repl/run-cli (fn [dir op & args]
                                     (t/is (= root dir))
                                     (when (= op "check")
                                       (t/is (= ["--require" "proved"] args))
                                       (when @write? (write-lock! root proof)))
                                     @cli)
                      typed/check (fn [v opts]
                                    (t/is (= #'subject v))
                                    (t/is (= {:num-tests 2 :seed 19} opts))
                                    {:pass? true :num-tests 2 :seed 19})]
          (t/is (= {:ok? true :exit 0 :stdout "output" :stderr ""} (repl/sync! opts)))
          (t/is (nil? (:obligations (repl/check! #'subject opts))))
          (reset! cli {:exit 254 :stdout "" :stderr "syntax error"})
          (t/is (= {:exit 254 :require-proved? true :obligations nil :random nil :stderr "syntax error"}
                   (repl/check! #'subject opts)))
          (reset! write? true)
          (t/is (nil? (:obligations (repl/check! #'subject opts))))
          (reset! cli {:exit 0 :stdout "" :stderr ""})
          (let [result (repl/check! #'subject (assoc opts :random? true :num-tests 2 :seed 19))]
            (t/is (= {:ok (-> proof (dissoc :label) (assoc :status :proved))} (:obligations result)))
            (t/is (= {:pass? true :runs 2 :seed 19} (:random result)))))))))


(t/deftest status-enriches-only-fresh-rows
  (test-project
    (fn [root]
      (write-lock! root proof)
      (let [row (atom {:id id :label "ok" :status "proved"})
            cli (fn [_ command & args]
                  (t/is (= ["status" "--output" "json"] (into [command] args)))
                  {:exit (if (= "stale" (:status @row)) 1 0)
                   :stdout (json/write-str {:functions [@row {:id "other/no" :label "ok" :status "stale"}]})
                   :stderr ""})
            opts {:dir root}]
        (with-redefs [repl/run-cli cli]
          (t/is (= [(merge @row (select-keys proof [:file :line :axioms]) {:status :proved})]
                   (:functions (repl/status #'subject opts))))
          (t/is (nil? (repl/proof-stub #'subject opts)))
          (reset! row (assoc @row :status "stale"))
          (t/is (= [(assoc @row :status :stale)] (:functions (repl/status #'subject opts))))
          (t/is (nil? (repl/proof-stub #'subject (assoc opts :labels [:ok]))))
          (write-lock! root {:label "ok" :status "missing"})
          (reset! row (assoc @row :status "missing"))
          (t/is (= (str "import LeanCljModel.Leanfran.ReplTest\n\nopen Clj\n\n"
                        "namespace LeanCljModel.Leanfran.ReplTest\n\n"
                        "theorem subject.proof.ok : subject.obligation.ok := by\n  sorry\n\n"
                        "end LeanCljModel.Leanfran.ReplTest\n")
                   (repl/proof-stub #'subject opts)))
          (t/is (nil? (repl/proof-stub #'subject (assoc opts :labels [:nonexistent])))))))))


(t/deftest show-lean-finds-the-shared-model-of-a-mutual-component
  (test-project
    (fn [root]
      (write-lock! root proof)
      (let [opts {:dir root}
            workspace (io/file root ".leanfran/clojure/workspace/LeanCljModel/Leanfran")
            aggregate (io/file workspace "ReplTest.lean")
            model (io/file workspace "ReplTest/f_leader.lean")
            obligation (io/file workspace "ReplTest/o_subject.lean")
            model-text "@[clj_extern \"clj:leanfran.repl-test/subject\"] def subject : Bool := true\n"
            obligation-text "def subject.obligation.ok : Prop := True\n"]
        (t/is (= :not-generated (repl/show-lean #'subject opts)))
        (io/make-parents model)
        (spit aggregate "import LeanCljModel.Leanfran.ReplTest.f_leader\nimport LeanCljModel.Leanfran.ReplTest.o_subject\n")
        (spit model model-text)
        (spit obligation obligation-text)
        (t/is (= {:model-path (str model) :model model-text
                  :obligation-path (str obligation) :obligations obligation-text}
                 (repl/show-lean #'subject opts)))))))
