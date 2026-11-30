(ns leanfran.scan
  "The `deflean` blocks of a project, read without loading its namespaces, for
  `leanfran --lang clojure`."
  (:require
    [clojure.java.io :as io]
    [clojure.string :as str]
    [leanfran.core :as core]
    [leanfran.translate :as translate])
  (:import
    (clojure.lang
      LineNumberingPushbackReader
      LispReader$Resolver)
    (java.io
      File
      StringReader)
    (java.nio.file
      FileVisitOption
      Files
      LinkOption
      Path)
    (java.util
      Collections
      List)))


(set! *warn-on-reflection* true)


(defn- specs
  "The libspecs of the arguments of `require` or `use`, with prefix lists
  expanded: `[lib options]`."
  [args]
  (mapcat (fn [arg]
            (cond
              (symbol? arg) [[arg {}]]
              (and (sequential? arg) (symbol? (first arg)))
              (if (or (= 1 (count arg)) (keyword? (second arg)))
                [[(first arg) (apply hash-map (if (even? (count (rest arg))) (rest arg) []))]]
                (for [[lib opts] (specs (rest arg))]
                  [(symbol (str (first arg) "." lib)) opts]))
              :else nil))
          args))


(defn- add-specs
  [env use? args]
  (reduce (fn [env [lib {:keys [as as-alias refer only rename exclude]}]]
            (let [names (cond
                          (sequential? refer) refer
                          (sequential? only) only)
                  all? (and (nil? names) (or use? (= :all refer)))
                  renamed (fn [n] (get rename n n))]
              (cond-> (update env :libs conj lib)
                as (assoc-in [:aliases as] lib)
                as-alias (assoc-in [:aliases as-alias] lib)
                names (update :refers into (for [n names] [(renamed n) (symbol (str lib) (str n))]))
                all? (update :all conj {:lib lib :exclude (set exclude) :rename (or rename {})}))))
          env
          (specs args)))


(defn- unquoted
  [x]
  (if (and (seq? x) (= 'quote (first x))) (second x) x))


(defn- enter
  "The environment `env` after the top-level form `form`: the namespace, its
  aliases and the names it refers to."
  [env form]
  (if-not (seq? form)
    env
    (case (first form)
      ns (reduce (fn [env clause]
                   (if (seq? clause)
                     (case (first clause)
                       :require (add-specs env false (rest clause))
                       :use (add-specs env true (rest clause))
                       env)
                     env))
                 {:ns (second form) :aliases {} :refers {} :all [] :libs #{}}
                 (drop 2 form))
      in-ns {:ns (unquoted (second form)) :aliases {} :refers {} :all [] :libs #{}}
      require (add-specs env false (map unquoted (rest form)))
      use (add-specs env true (map unquoted (rest form)))
      alias (assoc-in env [:aliases (unquoted (second form))] (unquoted (nth form 2 nil)))
      env)))


(defn resolve-head
  "The qualified name of the symbol `head` in the environment `env`."
  [env head]
  (when (symbol? head)
    (if-let [q (namespace head)]
      (symbol (str (get (:aliases env) (symbol q) q)) (name head))
      (or (get (:refers env) head)
          (some (fn [{:keys [lib exclude rename]}]
                  (let [original (or (some (fn [[k v]] (when (= v head) k)) rename) head)]
                    (when-not (or (contains? exclude original) (and (contains? rename head) (= original head)))
                      (when (= lib 'leanfran.core) (symbol (str lib) (name original))))))
                (:all env))))))


(defn- resolver
  [env]
  (reify LispReader$Resolver
    (currentNS [_] (or (:ns @env) 'user))

    (resolveClass [_ _] nil)

    (resolveAlias [_ sym] (get (:aliases @env) sym sym))

    (resolveVar [_ _] nil)))


(def ^:private read-options
  {:eof ::eof :read-cond :allow :features #{:clj}})


(defmacro ^:private reading
  "Evaluate `body` with a reader that neither evaluates code nor needs the
  namespaces of the environment in the atom `env`."
  [env & body]
  `(binding [*read-eval* false
             *reader-resolver* (resolver ~env)
             *data-readers* {}
             *default-data-reader-fn* tagged-literal]
     ~@body))


(defn read-source
  "The top-level forms of the Clojure source `text`, each with the environment
  it is read in: `[env form]`."
  [text]
  (let [env (atom {:ns 'user :aliases {} :refers {} :all [] :libs #{}})
        r (LineNumberingPushbackReader. (StringReader. text))]
    (reading env
             (loop [acc []]
               (let [form (read read-options r)]
                 (if (= form ::eof)
                   acc
                   (recur (into acc (for [f (tree-seq #(and (seq? %) (= 'do (first %))) rest form)
                                          :when (not (and (seq? f) (= 'do (first f))))]
                                      [(swap! env enter f) f])))))))))


;; Positions

(defn- line-starts
  [^String text]
  (into [0] (comp (map-indexed vector) (filter #(= \newline (second %))) (map #(inc (long (first %))))) text))


(defn- form-positions
  "The forms of the list that opens at `line` and `column` of `text`:
  `{:form :start :end}` with offsets into `text`."
  [env ^String text starts line column]
  (let [open (inc (long (+ (long (starts (dec line))) (dec column))))
        r (LineNumberingPushbackReader. (StringReader. (subs text open)))
        offset (fn []
                 (let [l (.getLineNumber r)
                       c (.getColumnNumber r)]
                   (if (= 1 l)
                     (+ open (dec c))
                     (+ (long (starts (+ line -1 (dec l)))) (dec c)))))
        unread (fn [c] (.unread r (int c)))]
    (reading (atom env)
             (loop [acc []]
               (let [i (offset)
                     c (.read r)
                     ch (char c)]
                 (cond
                   (or (Character/isWhitespace ch) (= \, ch)) (recur acc)
                   (= \; ch) (do (.readLine r) (recur acc))
                   (= \) ch) acc
                   (and (= \# ch) (= \_ (nth text (inc (long i)))))
                   (do (.read r) (read read-options r) (recur acc))
                   :else (let [_ (unread c)
                               form (read read-options r)]
                           (recur (conj acc {:form form :start i :end (offset)})))))))))


(defn- literal-chars
  "The characters of the string literal of `text` from `start` to `end`, each
  with its offset in `text`: `[char offset]`."
  [^String text start end]
  (loop [i (inc (long start)) acc []]
    (if (>= i (dec (long end)))
      acc
      (let [c (.charAt text i)]
        (if (not= \\ c)
          (recur (inc i) (conj acc [c i]))
          (let [e (.charAt text (inc i))]
            (cond
              (= \u e) (recur (+ i 6) (conj acc [(char (Integer/parseInt (subs text (+ i 2) (+ i 6)) 16)) i]))
              (Character/isDigit e) (let [^String octal (re-find #"^[0-7]{1,3}" (subs text (inc i)))]
                                      (recur (+ i 1 (count octal)) (conj acc [(char (Integer/parseInt octal 8)) i])))
              :else (recur (+ i 2) (conj acc [({\n \newline \t \tab \r \return \b \backspace \f \formfeed} e e) i])))))))))


(defn- dedented
  "The characters of `literal-chars` as `leanfran.core/dedent` leaves them."
  [chars]
  (let [lines (reduce (fn [acc [c _ :as x]]
                        (if (= \newline c)
                          (conj acc [])
                          (conj (pop acc) (conj (peek acc) x))))
                      [[]] chars)
        lines (loop [ls lines] (if (and (seq ls) (empty? (peek ls))) (recur (pop ls)) ls))
        ends (filterv #(= \newline (first %)) chars)
        blank? (fn [line] (str/blank? (apply str (map first line))))
        indents (for [line (rest lines) :when (not (blank? line))]
                  (count (take-while #(= \space (first %)) line)))
        n (if (seq indents) (apply min indents) 0)]
    (mapcat (fn [i line]
              (cond
                (zero? i) line
                (blank? line) [(ends (dec i))]
                :else (cons (ends (dec i)) (drop n line))))
            (range) lines)))


(defn- utf8-size
  [c]
  (let [n (int c)]
    (cond (< n 0x80) 1 (< n 0x800) 2 (Character/isSurrogate (char c)) 2 :else 3)))


(defn- part-positions
  "The position `[line column]` in the Clojure file of each character of the
  Lean source `lean` of one form of a block."
  [text ^List starts {:keys [form start end]} lean]
  (let [position (fn [offset]
                   (let [i (Collections/binarySearch starts offset)
                         line (if (neg? i) (- (inc i)) (inc i))]
                     [line (inc (- (long offset) (long (starts (dec line)))))]))
        chars (when (and (string? form) (= \" (nth text start)))
                (dedented (literal-chars text start end)))]
    (if (and chars (= lean (apply str (map first chars))))
      (mapv (comp position second) chars)
      (vec (repeat (count lean) (position start))))))


(defn- source-map
  "The entries `[offset line column]` from the offsets in the UTF-8 text of
  `parts` to the positions of the Clojure file, given the position of each
  character of each part."
  [parts positions]
  (let [chars (apply concat (interpose [[\newline nil] [\newline nil]]
                                       (map (fn [{:keys [text]} ps] (map vector text ps)) parts positions)))]
    (loop [[[c pos] & more] chars offset 0 previous nil entries []]
      (if (nil? c)
        entries
        (let [[line column] pos
              follows? (= previous [line (dec (long (or column 0)))])]
          (recur more
                 (+ offset (long (utf8-size c)))
                 (when-not (= \newline c) pos)
                 (if (or (nil? pos) follows? (Character/isLowSurrogate c)) entries (conj entries [offset line column]))))))))


;; Blocks

(defn- fail
  [file line column message]
  (throw (ex-info (str file ":" line ":" column ": error: " message) {::position true})))


(defn- read-blocks
  "The `deflean` forms of the Clojure source `text` of the file `file`."
  [file text]
  (let [text (str/replace text #"\r\n?" "\n")
        starts (line-starts text)
        forms (try
                (read-source text)
                (catch RuntimeException e
                  (let [{:clojure.error/keys [line column]} (ex-data e)]
                    (fail file (or line 1) (or column 1) (ex-message (or (ex-cause e) e))))))]
    (for [[env form] forms
          :when (and (seq? form) (= 'leanfran.core/deflean (resolve-head env (first form))))]
      (let [{:keys [line column]} (meta form)
            [_ block & args] form
            _ (when-not (simple-symbol? block) (fail file line column "deflean takes the name of the block"))
            [opts body] (core/block-args args)
            positions (try
                        (let [ps (drop (- (count form) (count body)) (form-positions env text starts line column))]
                          (when (= (count ps) (count body)) (vec ps)))
                        (catch RuntimeException _ nil))]
        {:file file :line line :column column :ns (:ns env) :block block :opts opts :body body
         :name (str (:ns env) "/" block)
         :module (core/module-name (:ns env) block)
         :text text :starts starts
         :positions (or positions
                        (vec (repeat (count body) {:start (+ (long (starts (dec (long line)))) (dec (long column)))})))}))))


(defn- needs-models?
  [{:keys [body]}]
  (some translate/clojure-command? body))


(defn- with-options
  [{:keys [ns opts body file line column] :as b}]
  (try
    (assoc b :options (core/options (create-ns ns) opts body))
    (catch RuntimeException e (fail file line column (ex-message e)))))


(defn- scanned
  "The block `b` of the directory `dir` of the classpath as `scan` returns it."
  [dir by-module {:keys [ns block name module options body file line column text starts positions]}]
  (let [rendered (try
                   (core/render (create-ns ns) block body true)
                   (catch RuntimeException e (fail file line column (ex-message e))))
        source (:source rendered)
        parts (:parts rendered)
        [prelude postlude] (core/surroundings module options)]
    (when-let [used (first (remove #(contains? by-module %)
                                   (filter #(str/starts-with? % "LeanCljEmbed.") (:imports options))))]
      (fail file line column (str "lean block " name " uses the unknown block " used)))
    {"name" name
     "module" module
     "path" (str (str/replace module "." "/") ".lean")
     "prelude" prelude
     "text" source
     "postlude" postlude
     "map" (source-map parts (map #(part-positions text starts %1 (:text %2)) positions parts))
     "origin" {"file" file "line" line "column" column}
     "uses" (vec (distinct (keep #(:name (by-module %)) (:imports options))))
     "hash" (core/block-hash ns block options source)
     "job" {"path" (str ns)}
     "output" {"file" (str (when-not (= "." dir) (str dir "/")) (core/generated-path ns block))}}))


;; Projects

(defn- files-below
  "The Clojure files below `dir`, outside hidden directories, as paths."
  [^File dir]
  (with-open [paths (Files/walk (.toPath dir) (make-array FileVisitOption 0))]
    (->> (iterator-seq (.iterator paths))
         (filter (fn [^Path p]
                   (and (re-find #"\.cljc?$" (str p))
                        (Files/isRegularFile p (make-array LinkOption 0))
                        (not-any? #(str/starts-with? (str %) ".") (iterator-seq (.iterator (.relativize (.toPath dir) p)))))))
         (mapv str)
         sort)))


(defn- relative
  [root file]
  (str (.relativize (.toPath (io/file root)) (.toPath (io/file file)))))


(defn- generated-file?
  [file]
  (str/includes? (str file) "/_lean/"))


(defn- project-dirs
  "The directories `paths` of `[embed.clojure]`, checked."
  [root paths]
  (let [normal (fn [p] (str (.normalize (.toPath (io/file p)))))
        dirs (mapv (fn [p] (let [n (normal p)] (if (= "" n) "." n))) paths)]
    (doseq [[i a] (map-indexed vector dirs) b (drop (inc i) dirs)
            :let [inside? (fn [x y] (or (= x y) (= "." y) (str/starts-with? x (str y "/"))))]
            :when (or (inside? a b) (inside? b a))]
      (throw (ex-info (str "'" a "' and '" b "' of paths of [embed.clojure] contain each other") {::project true})))
    (doseq [d dirs :when (not (.isDirectory (io/file root d)))]
      (throw (ex-info (str "leanfran.toml [embed.clojure] paths: expected a directory: " d) {::project true})))
    dirs))


(defn- dependents
  "The names of the blocks `pred` holds for and of the blocks that import them."
  [by-module pred]
  (loop [found (set (map :module (filter pred (vals by-module))))]
    (let [next (into found (map :module (filter #(some found (:imports (:options %))) (vals by-module))))]
      (if (= found next) found (recur next)))))


(defn scan
  "What `leanfran --lang clojure` reads of the project at `root` with the table
  `config` of `[embed.clojure]`: the blocks without `(clojure f ...)` and
  without the use of a block with it."
  [root config]
  (let [root (.getCanonicalFile (io/file root))
        dirs (project-dirs root (get config "paths" ["src"]))
        files (into (sorted-map) (for [d dirs] [d (files-below (io/file root d))]))
        blocks (vec (for [[dir fs] files
                          f fs
                          :when (not (generated-file? f))
                          :let [text (slurp f)]
                          :when (str/includes? text "leanfran")
                          b (read-blocks (relative root f) text)]
                      (assoc (with-options b) :dir dir)))
        by-module (reduce (fn [acc {:keys [name module file line column] :as b}]
                            (when-let [other (get acc module)]
                              (fail file line column
                                    (if (= name (:name other))
                                      (str "lean block " name " is defined twice")
                                      (str "lean blocks " (:name other) " and " name " have the same Lean module " module))))
                            (assoc acc module b))
                          {} blocks)
        late (dependents by-module needs-models?)]
    {"format" 1
     "scope" ["."]
     "require" []
     "inputs" ""
     "blocks" (vec (for [b blocks :when (not (contains? late (:module b)))]
                     (scanned (:dir b) by-module b)))
     "workspace" []
     "files" []
     "stray" (vec (for [f (mapcat val files)
                        :when (and (generated-file? f) (not (Files/isSymbolicLink (.toPath (io/file f)))))]
                    (relative root f)))
     "functions" []
     "proof_inputs" ""}))
