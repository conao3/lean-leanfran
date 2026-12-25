(ns leanfran.fixture
  "The files that the tests write, and the record of the tests that run."
  (:require
    [clojure.java.io :as io]
    [clojure.string :as str]))


(def out
  "The directory of the files that the tests write. Each worker of
  `maint/Clojure/test-kaocha.sh` has its own."
  (io/file (System/getProperty "leanfran.test-out" "test-out")))


(defn fresh-dir
  "The empty directory `name` of `out`."
  [name]
  (let [dir (io/file out name)]
    (run! io/delete-file (reverse (filter #(.exists ^java.io.File %) (file-seq dir))))
    (.mkdirs dir)
    (.getAbsoluteFile dir)))


(def deps
  "The `deps.edn` of a project that uses the library of this checkout. The
  classes that `maint/Clojure/compile-cli.sh` compiles from its sources start
  faster; a source that is newer than its class is read instead."
  (str "{:paths [\"src\" " (pr-str (.getCanonicalPath (io/file "test-out/cli-classes"))) "]\n"
       " :deps {org.clojure/clojure {:mvn/version \"1.12.7\"}\n"
       "        io.github.conao3/leanfran {:local/root " (pr-str (.getCanonicalPath (io/file "."))) "}}}\n"))


(defn load-namespaces
  "The hook of `tests.edn` that limits the test namespaces that kaocha loads to
  those of the property `leanfran.test-namespaces`, separated by spaces."
  [config]
  (if-let [namespaces (System/getProperty "leanfran.test-namespaces")]
    (let [patterns (mapv #(str "^" (java.util.regex.Pattern/quote %) "$") (str/split namespaces #" "))]
      (update config :kaocha/tests (partial mapv #(assoc % :kaocha/ns-patterns patterns))))
    config))


(defn- tests
  "`run <test>` or `skipped <test>` for each test var of `testable`."
  [testable skipped?]
  (let [skipped? (or skipped? (:kaocha.testable/skip testable))]
    (if (= :kaocha.type/var (:kaocha.testable/type testable))
      [(str (if skipped? "skipped " "run ") (symbol (:kaocha.testable/id testable)))]
      (mapcat #(tests % skipped?)
              (some testable [:kaocha.result/tests :kaocha.test-plan/tests :kaocha/tests])))))


(defn record-tests
  "The hook of `tests.edn` that writes `tests.txt`, which
  `maint/Clojure/test-kaocha.sh --check` reads."
  [result]
  (let [file (io/file out "tests.txt")]
    (io/make-parents file)
    (spit file (str (str/join "\n" (tests result false)) "\n")))
  result)
