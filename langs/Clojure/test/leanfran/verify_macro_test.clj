(ns leanfran.verify-macro-test
  (:require
    [clojure.java.io :as io]
    [clojure.test :as t]
    [leanfran.fixture :as fixture]
    [leanfran.malli :as malli]
    [leanfran.scan :as scan]
    [malli.core :as m]))


(def ^:private source
  "(ns verify-fixture (:require [leanfran.typed :as lt] [malli.core :as m]))\n")


(def ^:private declaration
  "(lt/verify f {:sig [[Bool] Bool] :ensures {ok contract}})\n")


(defn- scan-file
  [body]
  (scan/verifications "src/verify_fixture.clj" (scan/read-source (str source body))))


(t/deftest rejects-unmatched-and-unsupported-declarations
  (doseq [[body line message] [[declaration 2 #"preceding clojure.core/defn"]
                               [(str declaration "(defn f [x] x)") 2 #"preceding"]
                               [(str "(defn f [x] x)\n" declaration declaration) 4 #"declared twice"]
                               [(str "(defn f [x] x)\n" declaration "(defn f [x] x)") 4 #"redefined"]
                               [(str "(defn f [x y] x)\n" declaration) 3 #"one type per parameter"]
                               ["(defn f [x] x)\n(lt/verify f {:ensures {ok contract}})" 3 #":sig must"]
                               ["(defn f [x] x)\n(lt/verify other/f {:sig [[Bool] Bool]})" 3 #"same-namespace"]
                               [(str "(defn f ([x] x) ([x y] x))\n" declaration) 2 #"fixed single arity"]
                               [(str "(defn f [& x] x)\n" declaration) 2 #"fixed single arity"]
                               [(str "(defn f [x] x x)\n" declaration) 2 #"one body form"]
                               [(str "(defn f [x] {:pre [x]} x)\n" declaration) 2 #":pre or :post"]
                               [(str "(defn f [^long x] x)\n" declaration) 2 #"primitive type"]
                               [(str "(defn ^long f [x] x)\n" declaration) 2 #"primitive type"]
                               [(str "(defn f {:inline identity} [x] x)\n" declaration) 2 #":inline"]
                               [(str "(set! *unchecked-math* :warn-on-boxed)\n(defn f [x] x)\n"
                                     "(set! *unchecked-math* false)\n" declaration) 3 #"unchecked-math"]
                               [(str "(defn f [x] x)\n" declaration "(alter-var-root #'f (constantly identity))") 4 #"root of"]
                               [(str "(defn f [x] (boolean x))\n(defn boolean [x] x)\n" declaration) 4 #"resolution of boolean"]]]
    (let [error (try (scan-file body) nil (catch clojure.lang.ExceptionInfo e (ex-message e)))]
      (t/is (and error (re-find message error)
                 (.startsWith ^String error (str "src/verify_fixture.clj:" line ":1: error:"))) body))))


(t/deftest keeps-the-ordinary-var-and-malli-registration
  (let [dir (doto (io/file fixture/out "verify-macro") .mkdirs)
        file (io/file dir "verify_fixture.clj")]
    (spit file (str source
                    "(clojure.core/defn f \"Identity.\" [[x]] x)\n"
                    "(def original @#'f)\n"
                    "(m/=> f [:=> [:cat [:tuple :boolean]] :boolean])\n"
                    declaration))
    (with-redefs-fn {(ns-resolve 'malli.core '-function-schemas*) (atom {})}
      (fn []
        (try
          (load-file (str file))
          (let [v (find-var 'verify-fixture/f)
                original @(find-var 'verify-fixture/original)
                schema (get-in (m/function-schemas) ['verify-fixture 'f :schema])]
            (t/is (identical? original @v))
            (t/is (true? (v [true])))
            (t/is (= "Identity." (:doc (meta v))))
            (t/is (= '[[x] Bool] (get-in (meta v) [:lean/sig :arities 0 :binders])))
            (t/is (some? schema))
            (t/is (empty? (malli/register! ['verify-fixture])))
            (t/is (identical? schema (get-in (m/function-schemas) ['verify-fixture 'f :schema])))
            (malli/instrument! ['verify-fixture])
            (t/is (true? (v [true])))
            (t/is (thrown? clojure.lang.ExceptionInfo (v true))))
          (finally (remove-ns 'verify-fixture)))))))


(t/deftest scans-the-definition-and-contract-but-not-same-name-calls
  (let [root (doto (io/file fixture/out "verify-macro" "project") .mkdirs)
        file (io/file root "src/verify_fixture.clj")
        scan! (fn [body]
                (spit file (str source body))
                (first (get (scan/scan (str root) {}) "functions")))
        definition "(defn f [x] (helper x))\n"
        helper "(defn helper [x] x)\n"
        before (str helper definition declaration)]
    (io/make-parents file)
    (let [{:strs [id labels hash]} (scan! before)]
      (t/is (= "verify-fixture/f" id))
      (t/is (= ["ok"] labels))
      (t/is (not= hash (get (scan! (str before "(m/=> f [:=> [:cat :boolean] :boolean])")) "hash")))
      (t/is (not= hash (get (scan! (str "(defn helper [_] false)\n" definition declaration)) "hash")))
      (t/is (not= hash (get (scan! (str helper "(defn f [x] x)\n" declaration)) "hash")))
      (t/is (not= hash (get (scan! (str helper definition "(lt/verify f {:sig [[Bool] Bool] :ensures {changed contract}})")) "hash"))))))
