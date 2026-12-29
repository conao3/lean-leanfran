(ns leanfran.core
  "Embed Lean in Clojure.

  `deflean` takes Lean source, which `leanfran --lang clojure sync` checks
  (including every proof) and turns into Clojure code next to the namespace, and
  defines the Lean functions in the current namespace through that code."
  (:require
    [clojure.java.io :as io]
    [clojure.string :as str]
    [clojure.walk :as walk]
    [leanfran.dsl :as dsl]
    [leanfran.registry :as registry])
  (:import
    (java.io
      File
      IOException
      PushbackReader
      StringReader)
    (java.lang
      ProcessBuilder$Redirect)
    (java.net
      URL)
    (java.security
      MessageDigest)
    (java.util
      List)))


(set! *warn-on-reflection* true)


(def generator-version
  "The `leanfran --lang clojure --generator-version` that the library works
  with."
  "5")


(def lean-version
  "The version of Lean that the library works with."
  "4.37.1")


(defn module-name
  "Lean module of the block `block` in the Clojure namespace `ns-name`."
  [ns-name block]
  (str (registry/lean-namespace "LeanCljEmbed" ns-name) "." (registry/camel block)))


(defn models-module
  "The Lean module that the block `block` imports for the functions of its
  `(clojure f ...)`."
  [ns-name block]
  (str (registry/lean-namespace "LeanCljModel" ns-name) ".b_" (munge (str block))))


(defn model-types
  "Leading type declarations available before the models of this block."
  [body]
  (when (some registry/clojure-command? body)
    (seq (take-while #(and (seq? %) (#{'structure 'inductive} (first %))) body))))


(defn check-module
  "The Lean module of the models that `leanfran.typed/check` runs for the
  functions of the Clojure namespace `ns-name`."
  [ns-name]
  (str (registry/lean-namespace "LeanCljModel" ns-name) ".check_models"))


(defn checks-namespace
  "The Lean namespace of the functions that `leanfran.typed/check` calls for the
  Clojure namespace `ns-name`."
  [ns-name]
  (registry/lean-namespace "LeanCljChecks" ns-name))


(def check-block
  "The name of the block of the models that `leanfran.typed/check` runs for the
  functions of a namespace."
  'leanfran.typed)


(defn check-source
  "The options and the source of the block `check-block` of the Clojure namespace
  `ns-name`."
  [ns-name]
  [{:imports ["Clj" (check-module ns-name)] :opens []}
   (str "clj_checks " (checks-namespace ns-name))])


(def clj-opens
  "What a block that names Clojure functions opens of `Clj`."
  "Clj (Map Set)")


(defn- dedent
  [^String src]
  (let [[head & tail] (str/split-lines src)
        indents (->> tail
                     (remove str/blank?)
                     (map #(count (re-find #"^ *" %))))
        n (if (seq indents) (apply min indents) 0)]
    (str/join "\n" (cons head (map #(if (str/blank? %) "" (subs % (min n (count %)))) tail)))))


(defn sha256
  "The SHA-256 hash of the text `s`."
  [^String s]
  (let [d (.digest (MessageDigest/getInstance "SHA-256") (.getBytes s "UTF-8"))]
    (apply str (map #(format "%02x" (bit-and (long %) 0xff)) d))))


(defn surroundings
  "The Lean source before and after the body of the module `module` of a block
  with the options `opts`: `[prelude postlude]`."
  [module {:keys [imports opens]}]
  [(str (str/join (map #(str "import " % "\n") imports))
        "namespace " module "\n\n"
        (str/join (map #(str "open " % "\n") opens))
        (when (seq opens) "\n"))
   (str "\n\nend " module "\n")])


(defn valid-tag-key?
  "Whether `s` is a valid simple Clojure keyword name for a sum-type tag key."
  [s]
  (boolean (and (string? s) (re-matches #"[A-Za-z_][A-Za-z0-9_?!-]*" s))))


(defn normalize-tag-key
  "Normalize `:tag-key` (simple keyword or string) to a string, or throw."
  [v]
  (let [s (cond
            (simple-keyword? v) (name v)
            (string? v) v
            :else nil)]
    (when-not (valid-tag-key? s)
      (throw (ex-info (str "leanfran: :tag-key must be a simple keyword or string (ASCII letters, digits, '-', '_', '?', '!'), got " (pr-str v))
                      {:tag-key v})))
    s))


(defn block-hash
  "The hash of a block: of its namespace and its Lean module with the options
  `opts`."
  [ns-name block opts src]
  (let [[prelude postlude] (surroundings (module-name ns-name block) opts)
        tag-key (:tag-key opts)]
    (sha256 (pr-str (cond-> [(str ns-name) (str prelude src postlude)]
                      (and tag-key (not= "tag" tag-key)) (conj [:tag-key tag-key]))))))


(defn generated-path
  "The file of the code that `leanfran --lang clojure sync` generates for a
  block, relative to the directory of the classpath that holds the namespace."
  [ns-name block]
  (str (str/replace (munge (str ns-name)) "." "/") "/_lean/" (munge (str block)) ".clj"))


(defn read-forms
  "The forms of the Clojure source `text`, read without evaluating code."
  [^String text]
  (binding [*read-eval* false]
    (let [r (PushbackReader. (StringReader. text))]
      (loop [acc []]
        (let [form (read {:eof ::eof} r)]
          (if (= form ::eof) acc (recur (conj acc form))))))))


(defn generated
  "The text of the code that sync generated for a block, if it is the code of
  this source."
  [ns-name block opts src]
  (let [path (generated-path ns-name block)
        text (some-> (or (io/resource (str path "c")) (io/resource path)) slurp)
        [_ line] (some-> text (str/split #"\n" 3))]
    (when (= line (str ";; leanfran: block " (block-hash ns-name block opts src)))
      text)))


(defn lean-function
  "The function that runs the Lean code of `var`, a function of a `deflean`
  block: the one that calls no Clojure function that replaces Lean code."
  [var]
  (:lean/spec (meta var) @var))


(defn out-of-date
  "The exception for a block whose generated code is missing or that of another
  source."
  [ns-name block]
  (ex-info (str "leanfran: the Lean block " ns-name "/" block " is out of date; run 'leanfran --lang clojure sync'")
           {:block (symbol (str ns-name) (str block))}))


(defn- source-dir
  "The directory of the file that is being compiled, or nil for one in a JAR."
  []
  (let [file (str *file*)
        ^URL url (io/resource file)]
    (cond
      url (when (= "file" (.getProtocol url)) (.getParent (io/file url)))
      (.isAbsolute (io/file file)) (.getParent (io/file file))
      :else (System/getProperty "user.dir"))))


(defn- env
  ^String [name]
  (System/getenv name))


(defn- run-sync!
  "Run `leanfran --lang clojure sync` in the project of the directory `dir`, for
  the blocks that need no models of functions: the models come from namespaces
  that load, and this one is loading."
  [block dir]
  (let [stop (fn [text] (throw (ex-info (str "leanfran: " text) {:block block})))
        compiler (or (not-empty (env "LEANFRAN_CLI")) "leanfran")
        ^List command [compiler "--lang" "clojure" "sync" "--dir" dir]
        builder (doto (ProcessBuilder. command)
                  (.redirectInput (ProcessBuilder$Redirect/from (File. "/dev/null")))
                  (.redirectErrorStream true))]
    (doto (.environment builder)
      (.put "LEANFRAN_AUTO_SYNC" "0")
      (.put "LEANFRAN_SYNC_MODELS" "0"))
    (let [^Process child (try
                           (.start builder)
                           (catch IOException _
                             (stop "LEANFRAN_AUTO_SYNC=1 needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)")))]
      (with-open [out (io/reader (.getInputStream child))]
        (binding [*out* *err*]
          (doseq [line (line-seq out)] (println line))))
      (let [code (.waitFor child)]
        (when-not (zero? code)
          (stop (str "`leanfran --lang clojure sync --dir " dir "` failed (exit " code ")")))))))


(defn- current-code
  "The code of a block, which `LEANFRAN_AUTO_SYNC=1` generates when it is missing
  or that of another source, unless the block names Clojure functions."
  [ns-name block opts src needs-models?]
  (or (generated ns-name block opts src)
      (when (and (= "1" (env "LEANFRAN_AUTO_SYNC")) (not needs-models?))
        (when-let [dir (source-dir)]
          (run-sync! (symbol (str ns-name) (str block)) dir)
          (generated ns-name block opts src)))))


(def ^:private used-namespaces
  "The namespaces of the blocks that a block uses, by the module of the block,
  of the blocks whose `deflean` was expanded."
  (atom {}))


(defn load-used!
  "Load the namespaces of the blocks that the block of `module` uses, whose
  `deflean` stops when its code is out of date."
  [module]
  (loop [todo [module] seen #{}]
    (when-let [m (peek todo)]
      (if (contains? seen m)
        (recur (pop todo) seen)
        (let [used (get @used-namespaces m)]
          (doseq [{:keys [ns]} used :when (not (find-ns ns))] (require ns))
          (recur (into (pop todo) (map :module) used) (conj seen m)))))))


(def ^:dynamic *translating*
  "While `leanfran.cli` loads namespaces to translate their functions: the names
  of the blocks that may have no code yet, `:late`, and an atom of the blocks
  that were expanded, `:expanded`, and of those that stopped the load of their
  namespaces, `:stopped`."
  nil)


(defn- note-expansion!
  "Record the expansion of the block `name`, and stop the load of the namespace
  when its code is missing, while namespaces are loaded for translation."
  [name text]
  (when-let [{:keys [late expanded stopped]} *translating*]
    (cond
      text (swap! expanded conj name)
      (contains? late name) (do (swap! stopped conj name)
                                (throw (ex-info (str "leanfran: the Lean block " name " is not generated yet") {::stopped name}))))))


(defn- export-command
  "`(export f {:at {α Int} :as name})`: a monomorphic definition that calls
  the polymorphic definition `f` of the block, which Clojure can call."
  [body [_ f {:keys [at as]} :as cmd]]
  (let [d (first (filter #(and (seq? %) (#{'def 'abbrev} (first %)) (= (name (second %)) (name f))) body))
        _ (when-not d (throw (ex-info (str "leanfran: export names no definition of the block: " f) {:command cmd})))
        [_ _ bs & more] d
        _ (when-not (= 2 (count more)) (throw (ex-info (str "leanfran: export needs the return type of " f) {:command cmd})))
        ret (first more)
        {:keys [params type-vars]} (registry/binder-parts bs)
        at (merge (zipmap type-vars (repeat 'Int)) at)
        s (fn [t] (walk/postwalk #(if (and (symbol? %) (contains? at %)) (get at %) %) t))
        nm (or as (symbol (str f "-" (str/join "-" (map #(str/lower-case (str %)) (vals at))))))]
    (list 'def nm (vec (mapcat (fn [[x t]] [x (s t)]) params)) (s ret) (list* f (map first params)))))


(defn- export-command?
  [x]
  (and (seq? x) (= 'export (first x))))


(defn- render-body
  [ns block body tag-key]
  (registry/register-commands! (module-name (ns-name ns) block)
                               (remove #(or (string? %) (registry/clojure-command? %) (export-command? %)) body)
                               (when tag-key (keyword tag-key)))
  (mapv (fn [x]
          (merge {:text (cond
                          (string? x) (dedent x)
                          (registry/clojure-command? x) (str "-- (" (str/join " " x) ")")
                          (export-command? x) (dsl/command (export-command body x))
                          :else (dsl/command x))}
                 (select-keys (meta x) [:line :column])))
        body))


(defn render
  "The body of deflean block `block` in the namespace `ns`: `:source`, its
  Lean source, and `:parts`, the source of each form. Strings are Lean source
  (dedented), `(clojure f ...)` is a comment, since the models of the functions
  are in another module, and other forms are commands of `leanfran.dsl`, whose
  structures and enumerations are recorded in `leanfran.types/types`."
  ([ns block body] (render ns block body nil))
  ([ns block body tag-key]
   (let [parts (render-body ns block body tag-key)]
     {:source (str/join "\n\n" (map :text parts))
      :parts parts})))


(defn uses
  "The blocks of the option `:uses` of a block in the namespace `ns`: `:ns`,
  `:block` and `:module`."
  [ns opts]
  (for [b (:uses opts)
        :let [used (or (some-> (namespace b) symbol) (ns-name ns))
              block (symbol (name b))]]
    {:ns used :block block :module (module-name used block)}))


(defn options
  "deflean options of the block `block` in the namespace `ns`: `:uses` of other
  blocks (`ns/block`, or `block` of the same namespace) becomes imports and
  opens of their modules, and a body with `(clojure f ...)` imports `Clj` and
  the models of the functions."
  [ns block opts body]
  (when-let [unknown (seq (remove #{:imports :uses :opens :tag-key} (keys opts)))]
    (throw (ex-info (str "leanfran: unknown deflean option " (str/join ", " (map pr-str unknown))
                         "; the options are :imports, :uses, :opens and :tag-key")
                    {:options unknown})))
  (let [used (map :module (uses ns opts))
        tag-key (when (contains? opts :tag-key) (normalize-tag-key (:tag-key opts)))]
    (cond-> (-> opts
                (dissoc :uses :tag-key)
                (update :imports #(vec (distinct (concat % used))))
                (update :opens #(vec (distinct (concat % used)))))
      (and tag-key (not= "tag" tag-key)) (assoc :tag-key tag-key)
      (some registry/clojure-command? body)
      (-> (update :imports #(vec (distinct (concat ["Clj" (models-module (ns-name ns) block)] %))))
          (update :opens #(vec (distinct (concat [clj-opens (registry/lean-namespace "LeanCljModel" (ns-name ns))] %))))))))


(defn block-args
  "The options and the body of the arguments after the name of a block."
  [args]
  (if (map? (first args)) [(first args) (rest args)] [{} args]))


(defmacro deflean
  "Define the functions of a block of Lean in the current namespace.

    (deflean arith
      (def double [n Nat] Nat
        (+ n n))

      (theorem double_eq [n Nat] (= (double n) (* 2 n))
        (by (unfold double) omega)))

  The body is a sequence of `leanfran.dsl` commands; a string in the body is
  Lean source taken as is. An optional map before the body takes `:imports`,
  a vector of Lean modules to import, `:uses`, a vector of other blocks
  (`ns/block`, or `block` of this namespace) whose definitions the block
  uses, and `:opens`, a vector of Lean namespaces to open. The block becomes
  the Lean module returned by `module-name`, whose definitions are wrapped in a
  namespace of the same name.

  The macro expands to the code that `leanfran --lang clojure sync` generated
  for the block, and stops compilation when that code is missing or that of
  another source. It runs neither Lean nor the compiler, except that
  `LEANFRAN_AUTO_SYNC=1` runs `sync` for such code of a block without
  `(clojure f ...)`."
  [block & args]
  (require 'leanfran.runtime)
  (let [cljs-ns (get-in &env [:ns :name])
        *ns* (if cljs-ns (create-ns cljs-ns) *ns*)
        [opts body] (block-args args)
        used (uses *ns* opts)
        opts (options *ns* block opts body)
        {:keys [source]} (render *ns* block body (:tag-key opts))
        text (current-code (ns-name *ns*) block opts source (some registry/clojure-command? body))]
    (swap! used-namespaces assoc (module-name (ns-name *ns*) block) used)
    (note-expansion! (str (ns-name *ns*) "/" block) text)
    (when-not text (throw (out-of-date (ns-name *ns*) block)))
    (if cljs-ns
      (let [forms (read-forms text)
            forwards (distinct (for [x (tree-seq coll? seq forms)
                                     :when (and (seq? x) (= 'leanfran.runtime/bridge (first x))
                                                (= cljs-ns (second (second x))))]
                                 (second (nth x 2))))]
        (list* 'do (concat (when (seq forwards) [(cons 'declare forwards)]) forms)))
      `(do (clojure.core/require 'leanfran.runtime) ~@(read-forms text)))))
