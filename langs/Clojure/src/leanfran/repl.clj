(ns leanfran.repl
  "Check a saved Clojure project with the leanfran CLI. These commands never
  reload the REPL's namespaces or prove anything about unsaved Vars."
  (:require
    [clojure.data.json :as json]
    [clojure.java.io :as io]
    [clojure.string :as str]
    [leanfran.typed :as typed])
  (:import
    (java.io
      File
      IOException)
    (java.nio.file
      Files
      LinkOption
      NoSuchFileException)
    (java.nio.file.attribute
      BasicFileAttributes)
    (java.util
      List)
    (java.util.concurrent
      FutureTask)
    (java.util.regex
      Pattern)))


(set! *warn-on-reflection* true)


(defn- run-cli
  [dir command & args]
  (let [compiler (or (not-empty (System/getenv "LEANFRAN_CLI")) "leanfran")
        ^List argv (into [compiler "--lang" "clojure" command "--dir" (str dir)] args)]
    (try
      (let [p (.start (ProcessBuilder. argv))
            err (FutureTask. ^java.util.concurrent.Callable #(with-open [r (io/reader (.getErrorStream p))] (slurp r)))]
        (.close (.getOutputStream p))
        (.start (Thread. err "leanfran-stderr"))
        (let [out (with-open [r (io/reader (.getInputStream p))] (slurp r))
              exit (.waitFor p)]
          {:exit exit :stdout out :stderr (.get err)}))
      (catch IOException e
        {:exit 255 :stdout "" :stderr (ex-message e)}))))


(defn- root-of
  [dir]
  (let [parents (take-while some? (iterate #(.getParentFile ^File %) (.getCanonicalFile (io/file dir))))]
    (some (fn [name] (some #(when (.exists (io/file % name)) %) parents))
          ["leanfran.toml" "deps.edn"])))


(defn- lock-stamp
  [root]
  (when root
    (try
      (let [^BasicFileAttributes a (Files/readAttributes (.toPath (io/file root "leanfran.lock"))
                                                         BasicFileAttributes ^"[Ljava.nio.file.LinkOption;" (make-array LinkOption 0))]
        [(.fileKey a) (.lastModifiedTime a) (.creationTime a) (.size a)])
      (catch NoSuchFileException _ nil))))


(defn- json-data
  [s]
  (try (json/read-str s :key-fn keyword)
       (catch Exception _ nil)))


(defn- locked-functions
  [root stamp]
  (when stamp
    (let [data (try (json-data (slurp (io/file root "leanfran.lock")))
                    (catch IOException _ nil))]
      (when (and (= "leanfran-lock" (:format data)) (= stamp (lock-stamp root)))
        (into {} (map (juxt :id identity)) (get-in data [:languages :clojure :functions]))))))


(defn- var-id
  [v]
  (when v (str (symbol v))))


(defn- obligation-data
  [o]
  (update (select-keys o [:status :file :line :axioms]) :status keyword))


(defn sync!
  "Generate code for the project on disk. `:dir` defaults to the current
  directory. Returns the CLI exit status and output without reloading Vars."
  ([] (sync! {}))
  ([{:keys [dir] :or {dir "."}}]
   (let [result (run-cli dir "sync")]
     (assoc result :ok? (zero? (:exit result))))))


(defn check!
  "Check the saved project and return a Var's obligations by keyword label
  (or by function id and label without a Var). Returns nil obligations if
  check fails or does not write a lock. `:random? true` tests the in-memory
  Var separately; `:num-tests` and `:seed` go to leanfran.typed/check."
  ([] (check! nil {}))
  ([v-or-opts] (if (map? v-or-opts) (check! nil v-or-opts) (check! v-or-opts {})))
  ([v {:keys [dir require-proved? random?] :or {dir "." require-proved? false} :as opts}]
   (let [root (root-of dir)
         before (lock-stamp root)
         {:keys [exit stderr]} (apply run-cli dir "check" (when require-proved? ["--require" "proved"]))
         after (when (zero? exit) (lock-stamp root))
         functions (when (and after (not= before after)) (locked-functions root after))
         by-label (fn [f] (into {} (map (juxt (comp keyword :label) obligation-data)) (:obligations f)))
         random (when (and v random?)
                  (let [result (typed/check v (select-keys opts [:num-tests :seed]))]
                    (-> result (select-keys [:pass? :seed :message]) (assoc :runs (:num-tests result)))))]
     {:exit exit :require-proved? require-proved?
      :obligations (when functions
                     (if v
                       (some-> (functions (var-id v)) by-label)
                       (into {} (map (fn [[id f]] [id (by-label f)])) functions)))
      :random random :stderr stderr})))


(defn- status-data
  [v dir]
  (let [root (root-of dir)
        stamp (lock-stamp root)
        {:keys [exit stdout stderr]} (run-cli dir "status" "--output" "json")
        data (json-data stdout)
        locked (when data (locked-functions root stamp))
        rows (for [{:keys [id label status] :as row} (:functions data)
                   :when (or (nil? v) (= id (var-id v)))]
               (let [proof (when-not (#{"stale" "removed"} status)
                             (some #(when (and (= label (:label %)) (= status (:status %))) %)
                                   (:obligations (get locked id))))]
                 (merge row {:status (keyword status)} (select-keys proof [:file :line :axioms]))))]
    {:result {:exit exit :blocks (mapv #(update % :status keyword) (:blocks data))
              :functions (vec rows) :theorems (mapv #(update % :status keyword) (:theorems data))
              :stderr stderr}
     :locked locked}))


(defn status
  "Return saved-project status as Clojure data. Only fresh function rows
  include proof locations or axioms. Pass a Var to select its function rows."
  ([] (status nil {}))
  ([v-or-opts] (if (map? v-or-opts) (status nil v-or-opts) (status v-or-opts {})))
  ([v {:keys [dir] :or {dir "."}}]
   (:result (status-data v dir))))


(defn- model-parts
  [f]
  (when-let [[_ model-ns model-name] (re-matches #"(LeanCljModel\..+)\.([^.]+)" (or (:model f) ""))]
    [model-ns model-name]))


(defn proof-stub
  "Return Lean declarations for the Var's missing obligations, or for
  `:labels` if supplied. Does not write to lean/Proofs."
  ([v] (proof-stub v {}))
  ([v {:keys [dir labels] :or {dir "."}}]
   (let [{:keys [result locked]} (status-data v dir)
         [model-ns model-name] (model-parts (get locked (var-id v)))
         wanted (when labels (set (map name labels)))
         selected (for [{:keys [label status]} (:functions result)
                        :when (if wanted (and (not (#{:stale :removed} status)) (wanted label)) (= :missing status))]
                    label)]
     (when (and model-ns (seq selected))
       (str "import " model-ns "\n\nopen Clj\n\nnamespace " model-ns "\n\n"
            (str/join "\n" (for [label selected]
                             (str "theorem " model-name ".proof." label " : "
                                  model-name ".obligation." label " := by\n  sorry\n")))
            "\nend " model-ns "\n")))))


(defn- module-file
  [root m]
  (io/file root (str (str/replace m "." "/") ".lean")))


(defn show-lean
  "Return the Var's generated model and obligation source and paths, or
  `:not-generated` if the workspace has no model for it."
  ([v] (show-lean v {}))
  ([v {:keys [dir] :or {dir "."}}]
   (let [root (root-of dir)
         f (get (locked-functions root (lock-stamp root)) (var-id v))
         [model-ns model-name] (model-parts f)
         workspace (when root (io/file root ".leanfran/clojure/workspace"))
         aggregate (when model-ns (module-file workspace model-ns))]
     (or
       (when (and aggregate (.isFile ^File aggregate))
         (let [definition (re-pattern (str "(?m)^\\h*(?:@\\[[^\\n]*\\]\\h*)?(?:private )?def "
                                           (Pattern/quote model-name) "(?=[\\s(:{])"))
               module-prefix (str model-ns ".f_")
               model (some (fn [line]
                             (let [[_ module] (re-matches #"import (.*)" line)]
                               (when (and module (str/starts-with? module module-prefix))
                                 (let [^File path (module-file workspace module)]
                                   (when (.isFile path)
                                     (let [text (slurp path)]
                                       (when (re-find definition text)
                                         {:model-path (str path) :model text})))))))
                           (str/split-lines (slurp aggregate)))
               ^File obligation (module-file workspace (str model-ns ".o_" (munge (name (:name (meta v))))))
               exists? (.isFile obligation)]
           (when model
             (assoc model :obligation-path (when exists? (str obligation))
                    :obligations (when exists? (slurp obligation))))))
       :not-generated))))
