(ns leanfran.scan
  "The `deflean` blocks of a project, read without loading its namespaces, for
  `leanfran --lang clojure`."
  (:require
    [clojure.java.io :as io]
    [clojure.string :as str]
    [clojure.walk :as walk]
    [leanfran.core :as core]
    [leanfran.dsl :as dsl]
    [leanfran.marks :as marks]
    [leanfran.registry :as registry])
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


(defn- core-refers
  [env opts]
  (let [{:keys [exclude only rename]} (apply hash-map opts)]
    (assoc env :core-exclude (set (concat exclude (keys rename)))
           :core-only (some-> only set) :core-rename (into {} (map (fn [[k v]] [v k])) rename))))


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
                       :refer-clojure (core-refers env (rest clause))
                       env)
                     env))
                 {:ns (second form) :aliases {} :refers {} :all [] :libs #{}}
                 (drop 2 form))
      in-ns {:ns (unquoted (second form)) :aliases {} :refers {} :all [] :libs #{}}
      require (add-specs env false (map unquoted (rest form)))
      use (add-specs env true (map unquoted (rest form)))
      refer-clojure (core-refers env (map unquoted (rest form)))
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
                      (when (or (= lib 'leanfran.core)
                                (and (= lib 'leanfran.typed) (#{'defn 'verify} original))
                                (and (= lib 'malli.core) (= '=> original)))
                        (symbol (str lib) (name original))))))
                (:all env))
          (when-let [core-name (or (get (:core-rename env) head)
                                   (when (and (not (contains? (:core-exclude env) head))
                                              (or (nil? (:core-only env)) (contains? (:core-only env) head)))
                                     head))]
            (when (ns-resolve 'clojure.core core-name)
              (symbol "clojure.core" (name core-name))))))))


(defn- resolver
  [env]
  (reify LispReader$Resolver
    (currentNS [_] (or (:ns @env) 'user))

    (resolveClass [_ _] nil)

    (resolveAlias [_ sym] (get (:aliases @env) sym sym))

    (resolveVar [_ _] nil)))


(def ^:dynamic ^:private read-options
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

(defn fail
  "Throw the error `message` of the project at a position."
  [file line column message]
  (throw (ex-info (str file ":" line ":" column ": error: " message) {::position true})))


(defn- read-blocks
  "The `deflean` forms of a file."
  [{:keys [file text forms]}]
  (let [starts (line-starts text)]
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
        {:file file :line line :column column :env env :ns (:ns env) :block block :opts opts :body body
         :name (str (:ns env) "/" block)
         :module (core/module-name (:ns env) block)
         :text text :starts starts
         :positions (or positions
                        (vec (repeat (count body) {:start (+ (long (starts (dec (long line)))) (dec (long column)))})))}))))


(defn- needs-models?
  [{:keys [body]}]
  (some registry/clojure-command? body))


(defn late-blocks
  "The blocks of a project that name Clojure functions, and those that use them."
  [{:keys [blocks]}]
  (loop [late (into #{} (comp (filter (comp needs-models? val)) (map key)) blocks)]
    (let [more (into late (for [[m b] blocks :when (some late (:imports (:options b)))] m))]
      (if (= late more)
        (vec (filter (comp late :module) (vals blocks)))
        (recur more)))))


(defn- with-options
  [{:keys [ns block opts body file line column] :as b}]
  (try
    (assoc b :options (core/options (create-ns ns) block opts body))
    (catch RuntimeException e (fail file line column (ex-message e)))))


(def ^:dynamic ^:private *target* "clj")


(defn- output-file
  [{:keys [dir ns block]}]
  (str (when-not (= "." dir) (str dir "/")) (core/generated-path ns block) (when (= *target* "cljc") "c")))


(defn- scanned
  "The block as `scan` returns it, without its functions."
  [default-tag-key by-module {:keys [ns block name module options body file line column text starts positions] :as b}]
  (let [tag-key (or (:tag-key options) default-tag-key)
        rendered (try
                   (core/render (create-ns ns) block body tag-key)
                   (catch RuntimeException e (fail file line column (ex-message e))))
        source (:source rendered)
        split (count (core/model-types body))
        parts (drop split (:parts rendered))
        positions (drop split positions)
        [prelude postlude] (core/surroundings module options)]
    (when-let [used (first (remove #(contains? by-module %)
                                   (filter #(str/starts-with? % "LeanCljEmbed.") (:imports options))))]
      (fail file line column (str "lean block " name " uses the unknown block " used)))
    {"name" name
     "module" module
     "needs_models" (boolean (needs-models? b))
     "path" (str (str/replace module "." "/") ".lean")
     "prelude" prelude
     "text" (str/join "\n\n" (map :text parts))
     "postlude" postlude
     "map" (source-map parts (map #(part-positions text starts %1 (:text %2)) positions parts))
     "origin" {"file" file "line" line "column" column}
     "uses" (vec (distinct (keep #(:name (by-module %)) (:imports options))))
     "hash" (core/block-hash ns block options source)
     "job" (cond-> {"path" (str ns)} (and tag-key (not= "tag" tag-key)) (assoc "tag_key" tag-key))
     "output" {"file" (output-file b)}}))


;; Functions

(def ^:private model-metadata
  [:termination-by :decreasing-by :ret :at])


(defn- canonical
  "The form `x` without positions, with the names that the reader invents
  numbered in the order of their occurrence."
  [x]
  (let [names (atom {})
        number (fn [s] (get (swap! names (fn [m] (if (contains? m s) m (assoc m s (symbol (str "g" (count m) "#")))))) s))
        go (fn go
             [x]
             (let [m (not-empty (select-keys (meta x) model-metadata))
                   y (cond
                       (symbol? x) (if (re-find #"__\d+(__auto__|#)$" (name x)) (number x) x)
                       (map? x) (list :map (sort-by pr-str (map (fn [[k v]] [(go k) (go v)]) x)))
                       (set? x) (list :set (sort-by pr-str (map go x)))
                       (vector? x) (mapv go x)
                       (coll? x) (apply list (map go x))
                       (instance? java.util.regex.Pattern x) (list :regex (str x))
                       :else x)]
               (if m (list :meta (go m) y) y)))]
    (go x)))


(defn- symbols
  [form]
  (filter symbol? (tree-seq coll? seq form)))


(defn- references
  "The qualified names that the symbols of `form` may stand for in `env`."
  [env form]
  (into #{}
        (mapcat (fn [s]
                  (if-let [q (namespace s)]
                    [(symbol (str (get (:aliases env) (symbol q) q)) (name s))]
                    (cons (or (get (:refers env) s) (symbol (str (:ns env)) (name s)))
                          (for [{:keys [lib]} (:all env)] (symbol (str lib) (name s)))))))
        (symbols form)))


(defn- short-type
  "The last component of the Lean name of a type."
  [s]
  (last (str/split (dsl/ident s) #"\.")))


(def ^:private definition-heads
  '#{clojure.core/def clojure.core/defn clojure.core/defn-
     clojure.core/defmacro clojure.core/defonce clojure.core/defmulti
     clojure.core/defprotocol clojure.core/defrecord clojure.core/deftype
     leanfran.typed/defn})


(defn- definition-head
  [env form]
  (when (seq? form)
    (if (= 'def (first form)) 'clojure.core/def (resolve-head env (first form)))))


(defn- at
  [file form message]
  (let [{:keys [line column]} (meta form)]
    (fail file (or line 1) (or column 1) message)))


(defn- qualified-in
  [env locals sym]
  (if (and (not (namespace sym)) (contains? locals sym))
    (symbol (str (:ns env)) (name sym))
    (or (resolve-head env sym) (symbol (str (:ns env)) (name sym)))))


(defn- unchecked-setting
  [env form]
  (when (and (seq? form) (= 'set! (first form))
             (= 'clojure.core/*unchecked-math* (resolve-head env (second form))))
    [(nth form 2 nil)]))


(defn- root-mutations
  [env locals form]
  (for [f (tree-seq #(and (coll? %) (not (and (seq? %) (= 'quote (first %))))) seq form)
        :when (seq? f)
        :let [[head arg value] f
              q (resolve-head env head)
              target (cond
                       (or (= 'clojure.core/alter-var-root q)
                           (#{'.bindRoot '.unbindRoot} head)) arg
                       (= '. head) (when (#{'bindRoot 'unbindRoot} (if (seq? value) (first value) value)) arg))
              name (when (and (seq? target) (= 'var (first target))) (second target))]
        :when (symbol? name)]
    [(qualified-in env locals name) f]))


(defn- verify-definition
  [file definitions all-mutations {:keys [env form index locals]}]
  (let [[_ nm attrs & extra] form
        error (fn [message] (at file form (str "leanfran.typed/verify: " message)))]
    (when-not (and (symbol? nm) (or (nil? (namespace nm)) (= (namespace nm) (str (:ns env))))
                   (map? attrs) (empty? extra))
      (error "expected a same-namespace defn name and a literal attribute map"))
    (let [id (symbol (str (:ns env)) (name nm))
          candidates (get definitions id)
          {:keys [head setting] target :form def-env :env def-index :index def-locals :locals} (first candidates)]
      (when (> (count candidates) 1)
        (at file (:form (second candidates)) (str "leanfran.typed/verify: " id " is redefined")))
      (when-not (and (= head 'clojure.core/defn) (< def-index index))
        (error (str id " needs a preceding clojure.core/defn in the same file")))
      (when-let [replacement (some (fn [[v f]] (when (= v id) f)) all-mutations)]
        (at file replacement (str "leanfran.typed/verify: the root of " id " is replaced")))
      (let [[metadata [args & body]] (marks/attributes (rest target))
            sig (:sig attrs)
            [params ret] (when (vector? sig) sig)
            ms (marks/of attrs)]
        (when-not (and (vector? args) (not-any? #{'&} args)
                       (= 1 (count body))
                       (not (and (map? (first body)) (some #{:pre :post} (keys (first body))))))
          (at file target "leanfran.typed/verify needs a fixed single arity, one body form, and no :pre or :post"))
        (when (or (contains? metadata :inline) (contains? metadata :inline-arities))
          (at file target "leanfran.typed/verify does not support :inline metadata"))
        (when (registry/hint [(with-meta (second target) metadata) args])
          (at file target "leanfran.typed/verify does not support primitive type hints"))
        (when (and setting (not (#{false nil} (first setting))))
          (at file target "leanfran.typed/verify does not support *unchecked-math*"))
        (when-not (and (vector? sig) (= 2 (count sig)) (vector? params) (some? ret)
                       (= (count args) (count params)) (every? some? params))
          (error ":sig must be [[T1 T2 ...] R] with one type per parameter"))
        (when-let [problem (:problem ms)] (error problem))
        (when-let [s (some (fn [s]
                             (when-not (= (qualified-in def-env def-locals s) (qualified-in env locals s)) s))
                           (symbols body))]
          (error (str "the definition-time resolution of " s " changed before verification")))
        {:id id :env env :def-env def-env :target target :form form :attrs attrs
         :setting setting :marks ms
         :arity {:binders (vec (interleave args params)) :ret ret :body (first body)}}))))


(defn verifications
  "The validated verification declarations of one file, by qualified Var name."
  [file forms]
  (let [{:keys [definitions declarations mutations]}
        (reduce (fn [{:keys [locals setting] :as acc} [i [env form]]]
                  (let [head (definition-head env form)
                        ns (:ns env)
                        context {:env env :form form :head head :index i
                                 :locals (get locals ns) :setting setting}
                        nm (when (seq? form) (second form))
                        id (when (symbol? nm) (symbol (str ns) (name nm)))]
                    (cond-> (update acc :mutations conj [env (get locals ns) form])
                      (and id (definition-heads head)) (update-in [:definitions id] (fnil conj []) context)
                      (and id (definition-heads head)) (update-in [:locals ns] (fnil conj #{}) nm)
                      (= 'clojure.core/declare head) (update-in [:locals ns] (fnil into #{}) (rest form))
                      (= 'leanfran.typed/verify head) (update :declarations conj context)
                      (unchecked-setting env form) (assoc :setting (unchecked-setting env form)))))
                {:declarations []} (map-indexed vector forms))]
    (if (seq declarations)
      (let [targets (vec (mapcat #(apply root-mutations %) mutations))]
        (reduce (fn [out declaration]
                  (let [{:keys [id form] :as verified} (verify-definition file definitions targets declaration)]
                    (when (contains? out id)
                      (at file form (str "leanfran.typed/verify: " id " is declared twice")))
                    (assoc out id verified)))
                {} declarations))
      {})))


(defn- definition
  "The definition that the top-level form `form` makes in `env`."
  [file env form]
  (when (and (definition-heads (definition-head env form)) (symbol? (second form)))
    (let [{:keys [line column]} (meta form)
          typed? (= 'leanfran.typed/defn (resolve-head env (first form)))
          [_ nm & more] form
          [attrs arities] (when typed? (marks/attributes (rest form)))
          more (if typed? (cons (select-keys attrs (concat model-metadata marks/names)) arities) more)
          marks (when typed? (marks/of attrs))]
      {:name (symbol (str (:ns env)) (name nm))
       :ns (:ns env)
       :typed? typed?
       :marks marks
       :specs (delay (references env (marks/specs marks)))
       :form (delay (canonical (list* nm more)))
       :references (delay (references env more))
       :types (delay (into #{} (map short-type) (symbols more)))
       :origin {"file" file "line" line "column" column}})))


(defn- verified-definition
  [entry {:keys [env def-env target form marks attrs]}]
  (let [defs (delay (references def-env (drop 2 target)))
        contract (delay (references env (concat (:sig attrs) (marks/specs marks) [(second (marks/inline marks))])))]
    (assoc entry
           :typed? true
           :marks marks
           :specs (delay (references env (marks/specs marks)))
           :form (delay [(canonical target) (canonical form)])
           :references (delay (into @defs @contract))
           :types (delay (into #{} (map short-type) (symbols [target (:sig attrs)]))))))


(defn- malli-declarations
  [file forms]
  (group-by :id
            (for [[env form] forms
                  :when (and (seq? form) (= 'malli.core/=> (resolve-head env (first form))))
                  :let [[_ nm schema] form]
                  :when (and (symbol? nm) (or (nil? (namespace nm)) (= (str (:ns env)) (namespace nm))))]
              {:id (symbol (str (:ns env)) (name nm)) :file file :form form
               :schema (walk/postwalk
                         (fn [x]
                           (if (symbol? x)
                             (let [q (resolve-head env x)]
                               (if (= "clojure.core" (some-> q namespace)) (symbol (name q)) x))
                             x))
                         schema)})))


(defn- reached
  "The definitions of `definitions` that `names` reach, through those for which
  `through?` holds, by name."
  [definitions through? names]
  (loop [todo (vec names) found {}]
    (if-let [n (peek todo)]
      (let [d (get definitions n)]
        (if (or (nil? d) (contains? found n))
          (recur (pop todo) found)
          (recur (into (pop todo) (when (through? d) @(:references d))) (assoc found n d))))
      found)))


(defn- named-functions
  "The functions of `definitions` that the block names."
  [definitions {:keys [env body]}]
  (for [n (references env (registry/named body)) :when (:typed? (definitions n))]
    n))


(defn- provided
  "What the code that sync generated for a block defines: the names of its
  functions, and the last components of the names of its types."
  [root {:keys [ns module] :as b}]
  (let [file (io/file root (output-file b))
        text (if (.isFile file) (slurp file) "")]
    {:names (for [[_ n] (re-seq #":lean/module \"[^\"]*\"\} (\S+)" text)] (symbol (str ns) n))
     :types (distinct (concat (for [[n t] @registry/types :when (= module (:module t))] (short-type n))
                              (for [[_ n] (re-seq #"register-type! \"([^\"]+)\"" text)
                                    :when (str/starts-with? n (str module "."))]
                                (short-type n))))}))


(defn- closure
  "What `edges` reaches from `nodes`, with `nodes`."
  [edges nodes]
  (loop [todo (vec nodes) seen #{}]
    (if-let [n (peek todo)]
      (if (contains? seen n)
        (recur (pop todo) seen)
        (recur (into (pop todo) (edges n)) (conj seen n)))
      seen)))


(defn- node-hash
  [nodes contents]
  (core/sha256 (pr-str (sort-by pr-str (map (fn [n] [n (contents n)]) nodes)))))


(defn- graph
  "The functions of a project with the blocks that they need, given the hash of
  each block by module. A node is the name of a function or the module of a
  block. `:edges` gives the nodes that a node needs: those of a function are the
  functions that it calls, the blocks that define the functions and the types
  that it names, its specifications among them, and the blocks that the blocks
  naming it use; those of a block are the blocks that it uses and the functions
  that it names. `:contents` gives what a node is itself, and `:functions` the
  names of the functions."
  [root {:keys [definitions blocks] :as project} hashes]
  (let [late (late-blocks project)
        named (into {} (map (juxt :module #(named-functions definitions %))) late)
        marked (for [[n d] definitions :when (:marks d)] n)
        functions (into #{}
                        (comp (filter (comp :typed? val)) (map key))
                        (reached definitions (constantly true) (concat marked (apply concat (vals named)))))
        provided (map (juxt key #(provided root (val %))) blocks)
        by-name (into {} (for [[m {:keys [names]}] provided n names] [n m]))
        by-type (reduce (fn [acc [m {:keys [types]}]] (reduce #(update %1 %2 (fnil conj #{}) m) acc types)) {} provided)
        used (fn [m] (filter blocks (:imports (:options (blocks m)))))
        own (into {} (for [n functions
                           :let [d (definitions n)
                                 found (reached definitions (complement :typed?) (disj @(:references d) n))
                                 plain (remove (comp :typed? val) found)
                                 names (into @(:references d) (mapcat (comp deref :references val)) plain)]]
                       [n {:calls (for [[m e] found :when (and (:typed? e) (not= m n))] m)
                           :blocks (concat (keep by-name names) (mapcat by-type @(:types d)))
                           :form [@(:form d) (for [[m e] (sort-by key plain)] [m @(:form e)])]}]))
        users (reduce (fn [acc {:keys [module]}]
                        (reduce #(update %1 %2 (fnil conj []) module) acc (closure (comp :calls own) (named module))))
                      {} late)]
    {:functions functions
     :edges (fn [n]
              (if-let [{:keys [calls blocks]} (own n)]
                (concat calls blocks (mapcat used (users n)))
                (concat (used n) (named n))))
     :contents (fn [n]
                 (if-let [{:keys [form]} (own n)]
                   [form (for [m (users n)] (select-keys (:opts (blocks m)) [:imports :uses :opens]))]
                   (hashes n)))}))


(defn- scanned-functions
  "The functions of a project as `scan` returns them: those that its blocks name,
  those with verification marks, and those that they call. The hash of one is
  that of its form, of the macros and other definitions that it reaches, and of
  the functions and the blocks that it needs."
  [definitions {:keys [functions edges contents]}]
  (vec (for [n (sort functions)
             :let [{:keys [marks origin]} (definitions n)]]
         {"id" (str n)
          "labels" (if marks (marks/labels marks) [])
          "hash" (node-hash (closure edges [n]) contents)
          "origin" origin})))


(defn- check-block
  "The block of the models that `leanfran.typed/check-translation` runs for the
  functions of a namespace."
  [[ns dir origin functions]]
  (let [block core/check-block
        module (core/module-name ns block)
        [options source] (core/check-source ns)
        [prelude postlude] (core/surroundings module options)]
    {"name" (str ns "/" block)
     "module" module
     "needs_models" true
     "path" (str (str/replace module "." "/") ".lean")
     "prelude" prelude
     "text" source
     "postlude" postlude
     "map" [[0 (get origin "line") (get origin "column")]]
     "origin" origin
     "uses" []
     "hash" (core/block-hash ns block options source)
     "job" {"path" (str ns)}
     "output" {"file" (output-file {:dir dir :ns ns :block block})}
     "functions" (mapv #(get % "id") functions)
     "theorems" false}))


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


(defn- sources
  "The Clojure files of `paths` below `root`, read: `{:file :dir :text :forms}`.
  A file that cannot be read and does not name leanfran has no forms."
  [root paths]
  (vec (for [dir (sort (project-dirs root paths))
             f (files-below (io/file root dir))
             :when (not (generated-file? f))]
         (let [text (str/replace (slurp f) #"\r\n?" "\n")
               file (relative root f)]
           {:dir dir :file file :text text
            :forms (try
                     (read-source text)
                     (catch RuntimeException e
                       (when (str/includes? text "leanfran")
                         (let [{:clojure.error/keys [line column]} (ex-data e)]
                           (fail file (or line 1) (or column 1) (ex-message (or (ex-cause e) e)))))))}))))


(defn- check-portable!
  [file text verifications]
  (when (and (str/ends-with? file ".cljc") (str/includes? text "#?"))
    (binding [read-options (assoc read-options :read-cond :preserve)]
      (doseq [[env form] (read-source text)
              :when (and (seq? form) (symbol? (second form)))
              :let [head (resolve-head env (first form))]
              :when (or (#{'leanfran.typed/defn 'leanfran.typed/verify} head)
                        (and (definition-heads (definition-head env form))
                             (contains? verifications (symbol (str (:ns env)) (name (second form))))))
              :when (some reader-conditional? (tree-seq coll? seq form))]
        (at file form "reader conditionals are not allowed in verified functions")))))


(defn project
  "The project at `root` with the table `config` of `[embed.clojure]`: `:root`,
  `:files`, `:blocks`, the `deflean` blocks with their options, by module, and
  `:definitions`, the top-level definitions by name."
  [root config]
  (let [root (.getCanonicalFile (io/file root))
        files (sources root (get config "paths" ["src"]))
        blocks (vec (for [{:keys [dir] :as f} files b (read-blocks f)]
                      (assoc (with-options b) :dir dir)))
        verifications (reduce (fn [out {:keys [file forms]}]
                                (reduce-kv (fn [out id {:keys [form] :as verified}]
                                             (when (contains? out id)
                                               (at file form (str "leanfran.typed/verify: " id " is declared twice")))
                                             (assoc out id (assoc verified :file file)))
                                           out (verifications file forms)))
                              {} files)
        _ (doseq [{:keys [file text]} files] (check-portable! file text verifications))
        definitions (into {} (for [{:keys [dir file forms]} files
                                   :let [malli (malli-declarations file forms)]
                                   [env form] forms
                                   :let [d (definition file env form)]
                                   :when d]
                               (let [verified (verifications (:name d))]
                                 (when (and verified (not= file (:file verified)))
                                   (at file form (str "leanfran.typed/verify: " (:name d) " is redefined")))
                                 (let [d (cond-> (assoc d :dir dir) verified (verified-definition verified))
                                       schemas (malli (:name d))]
                                   [(:name d) (cond-> d
                                                (and (:typed? d) (seq schemas))
                                                (assoc :malli schemas
                                                       :form (delay [@(:form d) (mapv (comp canonical :form) schemas)])))]))))]
    {:root root
     :files files
     :definitions definitions
     :verifications verifications
     :blocks (reduce (fn [acc {:keys [name module file line column] :as b}]
                       (when-let [other (get acc module)]
                         (fail file line column
                               (if (= name (:name other))
                                 (str "lean block " name " is defined twice")
                                 (str "lean blocks " (:name other) " and " name " have the same Lean module " module))))
                       (assoc acc module b))
                     (array-map) blocks)}))


(defn check-namespaces
  "The namespaces of `functions`, each with the directory of the classpath that
  holds it, the position of a function and its functions:
  `[ns dir origin functions]`."
  [{:keys [definitions]} functions]
  (for [[[dir ns] fs] (sort-by (comp str first) (group-by (fn [{:strs [id]}]
                                                            (let [d (definitions (symbol id))] [(:dir d) (:ns d)]))
                                                          functions))]
    [ns dir (get (first fs) "origin") fs]))


(defn spec-namespaces
  "The namespaces of the project that the verification marks of `functions` may
  name."
  [{:keys [definitions blocks]} functions]
  (let [own (set (map :ns (vals blocks)))]
    (distinct (for [{:strs [id]} functions
                    n @(:specs (definitions (symbol id)))
                    :let [ns (symbol (namespace n))]
                    :when (own ns)]
                ns))))


(defn- scan-project
  "What `leanfran --lang clojure` reads of the project at `root` with the table
  `config` of `[embed.clojure]`."
  [root config]
  (let [default-tag-key (when-let [tk (get config "tag-key")]
                          (when-not (core/valid-tag-key? tk)
                            (throw (ex-info (str "leanfran.toml [embed.clojure] tag-key: must be a Clojure keyword name (ASCII letters, digits, '-', '_', '?', '!'), got " (pr-str tk))
                                            {::project true})))
                          tk)
        {:keys [root blocks definitions] :as project} (project root config)
        own (into {} (map (fn [[m b]] [m (scanned default-tag-key blocks b)])) blocks)
        {:keys [edges] :as graph} (graph root project (update-vals own #(get % "hash")))
        functions (scanned-functions definitions graph)
        needed (fn [m] (vec (sort (map str (filter (:functions graph) (closure edges [m]))))))]
    {"format" 1
     "scope" ["."]
     "require" []
     "inputs" (if (and default-tag-key (not= "tag" default-tag-key)) (str "tag-key=" default-tag-key) "")
     "blocks" (into (mapv #(assoc (own %) "functions" (needed %)) (keys blocks))
                    (map check-block)
                    (check-namespaces project functions))
     "workspace" []
     "files" []
     "stray" (vec (for [dir (project-dirs root (get config "paths" ["src"]))
                        f (files-below (io/file root dir))
                        :when (and (generated-file? f) (not (Files/isSymbolicLink (.toPath (io/file f)))))]
                    (relative root f)))
     "functions" functions
     "proof_inputs" ""}))


(defn scan
  [root config]
  (binding [*target* (get config "target" "clj")]
    (when-not (#{"clj" "cljc"} *target*)
      (throw (ex-info "leanfran.toml [embed.clojure] target must be clj or cljc" {::project true})))
    (let [project (scan-project root config)]
      (if (= *target* "cljc")
        (-> project
            (update "inputs" str "\ntarget=cljc")
            (update "blocks" (fn [blocks] (mapv #(assoc-in % ["job" "target"] *target*) blocks))))
        project))))
