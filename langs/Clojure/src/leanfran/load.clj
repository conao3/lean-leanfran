(ns leanfran.load
  "The command `translate` of `leanfran.cli`: the models of the functions of a
  project, whose namespaces it loads."
  (:require
    [clojure.java.io :as io]
    [clojure.string :as str]
    [leanfran.core :as core]
    [leanfran.models :as models]
    [leanfran.scan :as scan]
    [leanfran.typed :as typed])
  (:import
    (clojure.lang
      DynamicClassLoader)))


(set! *warn-on-reflection* true)


(defn- causes
  [e]
  (take-while some? (iterate ex-cause e)))


(defn- stopped?
  "Whether `e` is the stop of a namespace whose block has no code yet."
  [e]
  (some #(contains? (ex-data %) ::core/stopped) (causes e)))


(defn- load-failure
  "The error of the project for the failure `e` to load the namespace `ns`."
  [files ns e]
  (when-let [position (some #(when (::scan/position (ex-data %)) %) (causes e))]
    (throw position))
  (let [{:clojure.error/keys [source line column]} (some #(when (:clojure.error/line (ex-data %)) (ex-data %))
                                                         (reverse (causes e)))
        file (some #(when (and source (str/ends-with? (str "/" (:file %)) (str "/" source))) (:file %)) files)
        cause (last (causes e))
        message (str (when-not (ex-data cause) (str (.getName (class cause)) ": ")) (ex-message cause))]
    (if file
      (scan/fail file (or line 1) (or column 1) message)
      (throw (ex-info (str "could not load the namespace " ns ": " message) {::scan/project true} e)))))


(defn- load!
  "Load `namespaces`, up to the blocks that have no code yet."
  [files namespaces]
  (doseq [ns namespaces]
    (let [err (java.io.StringWriter.)]
      (create-ns ns)
      (try
        (binding [*err* err] (require ns))
        (catch Throwable e
          (when-not (stopped? e)
            (binding [*out* *err*] (print (str err)) (flush))
            (load-failure files ns e)))))))


(defn translate
  "The models of the functions of the project at `root` with the table `config`
  of `[embed.clojure]`, given the output of `scan`. The directories of `paths`
  are added to the classpath."
  [root config {functions "functions"}]
  (let [{:keys [files definitions verifications] :as project} (scan/project root config)
        blocks (scan/late-blocks project)
        loader (DynamicClassLoader. (.getContextClassLoader (Thread/currentThread)))
        late (set (map :name blocks))
        state {:late late :expanded (atom #{}) :stopped (atom #{})}
        namespaces (distinct (concat (map :ns blocks)
                                     (map #(:ns (definitions (symbol (get % "id")))) functions)
                                     (scan/spec-namespaces project functions)))]
    (doseq [dir (distinct (map :dir files))]
      (.addURL loader (.toURL (.toURI (io/file (:root project) dir)))))
    (.setContextClassLoader (Thread/currentThread) loader)
    (binding [core/*translating* state
              *ns* (create-ns 'user)]
      (load! files (filter some? namespaces)))
    (doseq [{id "id"} functions
            :let [sym (symbol id)
                  {:keys [file form]} (verifications sym)
                  v (when file (find-var sym))]
            :when (and v (:lean/sig (meta v)) (not (typed/verified-root? v)))]
      (let [{:keys [line column]} (meta form)]
        (scan/fail file line column (str "leanfran.typed/verify: the root of " id " is replaced"))))
    (models/translation functions blocks
                        (map first (scan/check-namespaces project functions))
                        {:expanded @(:expanded state) :stopped @(:stopped state)}
                        scan/fail)))
