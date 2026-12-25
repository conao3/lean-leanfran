(ns leanfran.malli-compat-test
  (:require
    [clojure.java.io :as io]
    [clojure.test :as t]
    [leanfran.fixture :as fixture]
    [leanfran.load :as load]
    [leanfran.malli :as malli]
    [leanfran.scan :as scan]
    [malli.core :as m]))


(defn- compare-schema
  [schema params ret]
  (malli/compatibility schema {:arities [{:binders (vec (interleave (map #(symbol (str "x" %)) (range)) params))
                                          :ret ret}]}))


(t/deftest value-sets
  (doseq [[s ty] '[[:boolean Bool] [boolean? Bool] [:double Float] [double? Float] [:nil Unit] [nil? Unit]
                   [[:vector :boolean] (Array Bool)] [[:set :double] (Set Float)]
                   [[:map-of :boolean :double] (Clj.Map Bool Float)]
                   [[:tuple :boolean :double] (Prod Bool Float)] [[:maybe :boolean] (Option Bool)]]]
    (t/is (empty? (compare-schema [:=> [:cat s] s] [ty] ty)) (pr-str s)))
  (let [diagnostics (compare-schema '[:=> [:cat [:vector :string] :int] nat-int?] '[(Array String) Int] 'Nat)]
    (t/is (= [:warning :warning :warning] (mapv :level diagnostics)))
    (t/is (re-find #"argument 1.1.*UTF-16" (:message (first diagnostics))))
    (t/is (re-find #"argument 2.*fixed-precision" (:message (second diagnostics))))
    (t/is (re-find #"result.*return arbitrary-precision" (:message (last diagnostics)))))
  (doseq [schema '[[:=> [:cat [:sequential :boolean]] :boolean]
                   [:=> [:cat [:ref :dependency/item]] :boolean]
                   [:=> [:cat [:maybe [:maybe :boolean]]] :boolean]
                   [:=> [:cat [:vector {:min 1} :boolean]] :boolean]
                   [:=> [:cat :boolean] :boolean some-guard]
                   [:function [:=> [:cat :boolean] :boolean]]
                   dynamic-schema]]
    (t/is (= [:error] (mapv :level (compare-schema schema '[(List Bool)] 'Bool))) (pr-str schema))))


(t/deftest reads-the-loaded-registration
  (let [root (io/file fixture/out "malli-compat")
        file (io/file root "src/malli_compat_fixture.clj")
        prefix (str "(ns malli-compat-fixture (:require [leanfran.typed :as lt] [malli.core :as m]))\n"
                    "(defn f [x] x)\n"
                    "(lt/verify f {:sig [[Bool] Bool] :ensures {same (= x %)}})\n")
        run (fn [body]
              (spit file (str prefix body))
              (with-redefs-fn {(ns-resolve 'malli.core '-function-schemas*) (atom {})}
                (fn []
                  (let [thread (Thread/currentThread)
                        loader (.getContextClassLoader thread)
                        test-loader (doto (clojure.lang.DynamicClassLoader. loader)
                                      (.addURL (.toURL (.toURI (io/file root "src")))))]
                    (try
                      (when (find-ns 'malli-compat-fixture) (remove-ns 'malli-compat-fixture))
                      (dosync (alter (var-get (ns-resolve 'clojure.core '*loaded-libs*)) disj 'malli-compat-fixture))
                      (let [scan (scan/scan (str root) {})
                            result (with-bindings {clojure.lang.Compiler/LOADER test-loader}
                                     (load/translate (str root) {} scan))]
                        {:result result :schema (m/form (get-in (m/function-schemas) ['malli-compat-fixture 'f :schema]))})
                      (finally
                        (.setContextClassLoader thread loader)
                        (when (find-ns 'malli-compat-fixture) (remove-ns 'malli-compat-fixture))))))))]
    (io/make-parents file)
    (let [schema '[:=> [:cat boolean?] :boolean]
          {:keys [result] loaded :schema} (run (str "(m/=> f " schema ")"))]
      (t/is (= loaded schema))
      (t/is (some #(re-find #"o_f$" (get % "module")) (get result "modules"))))
    (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #"malli_compat_fixture.clj:4:1.*does not match"
            (run "(m/=> f [:=> [:cat :double] :boolean])")))
    (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #"loaded registration differs"
            (run (str "(m/=> f [:=> [:cat :boolean] :boolean])\n"
                      "(when true (m/=> f [:=> [:cat :double] :boolean]))"))))
    (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #"expected literal"
            (run "(def schema [:=> [:cat :boolean] :boolean])\n(m/=> f schema)")))
    (t/is (thrown-with-msg? clojure.lang.ExceptionInfo #"same source file"
            (run "(when true (m/=> f [:=> [:cat :boolean] :boolean]))")))))
