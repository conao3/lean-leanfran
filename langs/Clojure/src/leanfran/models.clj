(ns leanfran.models
  "The Lean modules of the models of `leanfran.typed/defn` functions, for
  `leanfran --lang clojure`.

  Each set of mutually recursive functions is one module, so that a block of
  Lean imports the functions that it names without those that use the block.
  A block imports them through a module of its own, which makes their names
  names of the block. The obligations of a function are in a module of its own,
  which imports the blocks of the specifications: such a block may name the
  function."
  (:require
    [clojure.string :as str]
    [leanfran.core :as core]
    [leanfran.dsl :as dsl]
    [leanfran.marks :as marks]
    [leanfran.translate :as translate]
    [leanfran.typed :as typed]
    [leanfran.types :as types]))


(set! *warn-on-reflection* true)


(defn- sig-of
  [v]
  (:lean/sig (meta v)))


(defn id-of
  "The id of the function `v`."
  [v]
  (let [{:keys [ns name]} (sig-of v)]
    (str ns "/" name)))


(defn- component-module
  "The module of the models of `component`."
  [{:keys [ns vars]}]
  (str (translate/lean-namespace "LeanCljModel" ns) ".f_" (munge (str (:name (sig-of (first vars)))))))


(defn- module-path
  [module]
  (str (str/replace module "." "/") ".lean"))


(defn- type-modules
  "The Lean modules of the structures and enumerations that the models of
  `component` name."
  [{:keys [ns commands]}]
  (binding [types/*preferred-module-prefix* (str (translate/lean-namespace "LeanCljEmbed" ns) ".")]
    (into (sorted-set)
          (keep #(try (types/module-of %) (catch clojure.lang.ExceptionInfo _ nil)))
          (distinct (filter symbol? (tree-seq coll? seq commands))))))


(defn- closure
  "What `edges` reaches from `nodes`, with `nodes`."
  [edges nodes]
  (loop [todo (vec nodes) seen #{}]
    (if-let [n (peek todo)]
      (if (contains? seen n)
        (recur (pop todo) seen)
        (recur (into (pop todo) (edges n)) (conj seen n)))
      seen)))


(defn- wanted-modules
  "The modules that `component` may import for the types that it names and for
  the options of the blocks that use it, given `users`, those blocks."
  [component users]
  (distinct (concat (type-modules component)
                    (for [{:keys [options]} users
                          m (:imports options)
                          :when (not (str/starts-with? m "LeanCljModel."))]
                      m))))


(defn- types-module
  [{:keys [ns block]}]
  (str (core/models-module ns block) "_types"))


(defn- type-source
  [{:keys [module options] :as b} declarations]
  (let [[before after] (core/surroundings
                         module
                         (-> options
                             (update :imports #(remove #{(core/models-module (:ns b) (:block b))} %))
                             (update :opens #(remove #{(translate/lean-namespace "LeanCljModel" (:ns b))} %))))]
    (str before (dsl/render declarations) after)))


(defn- with-surroundings
  "`components` by module with `:imports` and `:opens`: those of the functions
  and the types that the models name, and those of the `blocks` that use the
  models, except the blocks that need the models."
  [components blocks]
  (let [by-var (into {} (for [c components v (:vars c)] [v (component-module c)]))
        by-module (into (sorted-map)
                        (for [c components]
                          [(component-module c)
                           (assoc c :imports (reduce into (sorted-set "Clj") [(map by-var (:deps c)) (:modules c)]))]))
        late (into {} (map (juxt :module identity)) blocks)
        split (into {} (for [b blocks :when (core/model-types (:body b))]
                         [(:module b) (types-module b)]))
        edges (fn [components m]
                (or (:imports (get components m))
                    (when-let [{:keys [vars options]} (get late m)]
                      (concat (keep by-var vars) (filter late (:imports options))))))
        uses (into {} (for [b blocks]
                        [(:module b) (closure #(filter by-module (edges by-module %)) (keep by-var (:vars b)))]))]
    (reduce (fn [components [module component]]
              (let [users (filter #(contains? (uses (:module %)) module) blocks)]
                (reduce (fn [components m]
                          (cond
                            (split m) (update-in components [module :imports] conj (split m))
                            (contains? (closure #(edges components %) [m]) module) components
                            :else (update-in components [module :imports] conj m)))
                        (assoc-in (assoc-in components [module :local-types] (set (keys split))) [module :opens]
                                  (into (sorted-set)
                                        (remove #(or (= % core/clj-opens) (str/starts-with? % "LeanCljModel.")))
                                        (concat (filter #(str/starts-with? % "LeanCljEmbed.") (type-modules component))
                                                (mapcat (comp :opens :options) users))))
                        (concat (wanted-modules component users) (keep #(when (split (:module %)) (:module %)) users)))))
            by-module
            by-module)))


(defn- opened
  "The text that opens the namespaces of a component. A parameter that the
  function does not use is not a mistake of the Lean source."
  [{:keys [imports opens local-types]}]
  (str "set_option autoImplicit false\n"
       "set_option linter.unusedVariables false\n"
       "open " core/clj-opens "\n"
       (str/join (for [o opens
                       :when (or (not (str/starts-with? o "LeanCljEmbed.")) (contains? imports o) (contains? local-types o))]
                   (str "open " o "\n")))))


(defn- in-namespace
  [ns & texts]
  (str "namespace " ns "\n\n" (str/join (flatten texts)) "\nend " ns "\n"))


(defn- imported
  [imports]
  (str (str/join (map #(str "import " % "\n") imports)) "\n"))


(defn- module
  [name text functions]
  {"module" name "path" (module-path name) "text" text "functions" (vec functions)})


(defn- lawful
  "The text that makes the derived `BEq` instances of the types of `component` those
  of Clojure's `=`, in a namespace of its own."
  [{:keys [vars]}]
  (let [ns (str "same_" (munge (str (:name (sig-of (first vars))))))]
    (str "namespace " ns "\nclj_same\nend " ns "\n\n")))


(defn- component-text
  [root c]
  (in-namespace (translate/lean-namespace root (:ns c)) (opened c) "\n" (lawful c) (translate/source [c]) "\n"))


(defn- block-module
  "The module that the block `b` imports for the functions that it names."
  [components {:keys [ns name vars] :as b}]
  (let [by-var (into {} (for [[m c] components v (:vars c)] [v m]))
        own (translate/lean-namespace "LeanCljModel" ns)
        reached (closure #(filter components (:imports (components %))) (map by-var vars))
        names (for [m reached v (:vars (components m)) a (:arities (sig-of v))]
                [(translate/lean-namespace "LeanCljModel" (:ns (components m)))
                 (dsl/ident (translate/arity-name (sig-of v) a))])]
    (when-let [[shared] (first (filter #(next (val %)) (group-by second (distinct names))))]
      (throw (ex-info (str "two functions of lean block " name " have the name " shared) {::block b})))
    (module (core/models-module ns (:block b))
            (str (imported (sort (distinct (map by-var vars))))
                 (in-namespace own)
                 (in-namespace (:module b)
                               (for [[ns ids] (sort (group-by first (distinct names)))]
                                 (str "export " ns " (" (str/join " " (sort (map second ids))) ")\n"))))
            (map id-of vars))))


(defn- obligations-module
  "The module of the obligations of the function `v` of `components`."
  [components v]
  (let [{:keys [ns name marks] :as sig} (sig-of v)
        [m c] (first (filter #(some #{v} (:vars (val %))) components))
        specs (map #(:module (translate/spec sig %)) (marks/specs marks))]
    (module (str (translate/lean-namespace "LeanCljModel" ns) ".o_" (munge (str name)))
            (str (imported (into (sorted-set m) (concat (:imports c) specs)))
                 (in-namespace (translate/lean-namespace "LeanCljModel" ns)
                               (opened c) "\n" (dsl/render (translate/obligations sig)) "\n"))
            [(id-of v)])))


(defn- csimp
  "The specification of the function `v` that generated code replaces by `v` when
  the proof holds."
  [v]
  (let [{:keys [marks arities] :as sig} (sig-of v)
        {:keys [refines requires]} marks
        {:keys [rest]} (types/binder-parts (:binders (first arities)))]
    (if (and refines (nil? requires))
      [{"label" "refines"
        "spec" (:name (translate/spec sig refines))
        "extern" (translate/extern-name sig rest)}]
      [])))


(defn- check-component-module
  "The module of the models of `component` that `leanfran.typed/check` runs."
  [component]
  (str/replace (component-module component) #"\.f_([^.]*)$" ".c_$1"))


(defn- optional
  "The Lean text that elaborates the source `text`, or `otherwise` when Lean
  rejects `text`."
  [text otherwise]
  (str "clj_optional\n\n" text "\n\nclj_else\n\n" otherwise "\n\nclj_end"))


(defn- check-modules
  "The modules of the models that `leanfran.typed/check-translation` runs, given
  `components`: one for each component, and one for each of the Clojure
  `namespaces` with the functions that a check calls. Lean may reject the models
  of the functions that are not in `required`: `check` reports them."
  [components required namespaces]
  (let [vars (sort-by str (mapcat :vars (vals components)))
        by-var (into {} (for [[m c] components v (:vars c)] [v m]))
        surroundings (fn [c] (get components (by-var (first (:vars c)))))
        checks (fn [{:keys [imports]}]
                 (into (sorted-set) (map #(if-let [c (get components %)] (check-component-module c) %)) imports))]
    (concat
      (for [{:keys [vars] :as c} (translate/components vars false)
            :let [{:keys [ns] :as around} (surroundings c)
                  text (translate/source [c])]]
        (module (check-component-module c)
                (str (imported (checks around))
                     (in-namespace (translate/lean-namespace "LeanCljCheck" ns)
                                   (opened around) "\n" (lawful c) (if (every? required vars) text (optional text "")) "\n"))
                (map id-of vars)))
      (for [ns namespaces
            :let [own (filter #(= ns (:ns (sig-of %))) vars)]]
        (module (core/check-module ns)
                (str (imported (reduce into (sorted-set "Clj")
                                       (for [v own :let [c (components (by-var v))]]
                                         (conj (checks c) (check-component-module c)))))
                     (in-namespace (core/checks-namespace ns))
                     (str/join "\n" (for [v own :let [text (dsl/render (typed/check-commands v))]]
                                      (in-namespace (core/checks-namespace ns)
                                                    (opened (components (by-var v)))
                                                    "\n"
                                                    (if (required v) text (optional text (dsl/render (typed/rejected-commands v))))
                                                    "\n"))))
                (map id-of own))))))


(defn- position
  "The position of the translation failure `e`, given the functions of the
  project by id."
  [functions e]
  (let [{:keys [where]} (ex-data e)
        id (str (:ns where) "/" (:name where))]
    (or (get-in functions [id "origin"])
        {"file" (str (:file where)) "line" (or (:line where) 1) "column" 1})))


(defn- failure
  "The error of the project for the translation failure `e`."
  [functions default e]
  (let [message (or (::translate/message (ex-data e))
                    (str (when-not (ex-data e) (str (.getName (class e)) ": ")) (ex-message e)))]
    (if (:where (ex-data e))
      (assoc (position functions e) "message" message)
      (assoc default "message" message))))


(defn- own-failure
  "The error of the function `id` for the translation failure `e`, which may be
  one of a function that it calls."
  [functions id e]
  (let [{:keys [ns name]} (:where (ex-data e))
        called (str ns "/" name)
        {:strs [origin]} (functions id)]
    (if (and name (not= id called) (seq (get-in functions [called "labels"])))
      (assoc origin "message" (str "calls " called ", which is unextracted"))
      (failure functions origin e))))


(defn- blocked
  "The blocks of `stopped` that Lean can check now: those that use no block of
  `late` whose namespace did not get to it."
  [late expanded stopped fail]
  (let [by-module (into {} (map (juxt :module identity)) late)
        uses (fn [m] (filter by-module (:imports (:options (by-module m)))))
        unmet (fn [{:keys [module]}]
                (first (remove #(or (expanded %) (stopped %)) (map (comp :name by-module) (closure uses [module])))))
        blocks (filter #(stopped (:name %)) late)
        ready (remove unmet blocks)]
    (when (and (seq blocks) (empty? ready))
      (let [{:keys [file line column name] :as b} (first blocks)]
        (fail file line column (str "lean block " name " uses " (unmet b) ", whose namespace needs the code of " name))))
    (map :name ready)))


(defn translation
  "What `translate` returns for the loaded namespaces: the modules of the models
  of the functions with the ids `functions` and of those that `blocks` name,
  given the names of the blocks that were expanded, `:expanded`, and of those
  that stopped their namespaces, `:stopped`.
  `fail` reports an error of the project: `file`, `line`, `column`, message."
  [functions blocks check-namespaces {:keys [expanded stopped]} fail]
  (let [by-id (into {} (map (juxt #(get % "id") identity)) functions)
        loaded (fn [id]
                 (let [s (symbol id)
                       v (some-> (find-ns (symbol (namespace s))) (ns-resolve (symbol (name s))))]
                   (when (and (var? v) (sig-of v)) v)))
        raise (fn [{:strs [file line column message]}] (fail file line column message))
        late blocks
        blocks (vec (for [{:keys [ns name body] :as b} late
                          :when (or (contains? stopped name) (contains? expanded name))]
                      (assoc b :vars (vec (for [s (translate/named body)]
                                            (or (when (symbol? s) (ns-resolve (the-ns ns) s))
                                                (fail (:file b) (:line b) (:column b)
                                                      (str "lean block " name ": cannot resolve " s))))))))
        needed (vec (distinct (for [b blocks v (:vars b)] [v b])))
        of-blocks (for [[v {:keys [file line column]}] needed]
                    (try (translate/components [v] true)
                         (catch clojure.lang.ExceptionInfo e
                           (let [{:strs [message] :as at} (failure by-id {"file" file "line" line "column" column} e)]
                             (raise (assoc at "message" (str "unextracted " (subs (str v) 2) ": " message)))))))
        of-marks (into {} (for [{:strs [id]} functions
                                :let [v (loaded id)]
                                :when (and v (:marks (sig-of v)))]
                            [id (try {:components (translate/components [v] true)}
                                     (catch Throwable e {:error e}))]))
        components (into {} (map (juxt :vars identity)) (concat (mapcat :components (vals of-marks)) (apply concat of-blocks)))
        components (with-surroundings (map components (sort-by str (keys components))) blocks)
        required (into #{} (comp cat (mapcat :vars)) of-blocks)
        of-obligations (when (empty? stopped)
                         (into {} (for [{:strs [id labels]} functions
                                        :let [v (loaded id)]
                                        :when (and v (seq labels) (:components (of-marks id)))]
                                    [id (if-let [problem (translate/marks-problem (sig-of v))]
                                          {:problem problem}
                                          (try {:module (obligations-module components v)}
                                               (catch Throwable e {:problem (ex-message e)})))])))
        ids (into #{} (mapcat #(map id-of (:vars %))) (vals components))
        calls (into {} (mapcat :calls) (vals components))
        ordered (loop [todo (sort (keys components)) done [] seen #{}]
                  (if (empty? todo)
                    done
                    (let [ready (filter #(every? (fn [i] (or (seen i) (not (contains? components i)))) (:imports (components %))) todo)
                          ready (if (seq ready) ready todo)]
                      (recur (remove (set ready) todo) (into done ready) (into seen ready)))))]
    {"format" 1
     "modules" (vec (concat
                      (for [b blocks :let [types (core/model-types (:body b))] :when types]
                        (module (types-module b) (type-source b types) []))
                      (for [m ordered :let [c (components m)]]
                        (module m (str (imported (:imports c)) (component-text "LeanCljModel" c)) (map id-of (:vars c))))
                      (for [b blocks :when (some translate/clojure-command? (:body b))]
                        (try (block-module components b)
                             (catch clojure.lang.ExceptionInfo e (fail (:file b) (:line b) (:column b) (ex-message e)))))
                      (sort-by #(get % "module") (keep :module (vals of-obligations)))
                      (when (empty? stopped) (check-modules components required check-namespaces))))
     "aggregates" (vec (for [[ns cs] (sort-by key (group-by #(:ns (components %)) ordered))
                             :let [own (for [[id {:keys [module]}] of-obligations
                                             :when (and module (= ns (:ns (sig-of (loaded id)))))]
                                         (get module "module"))]]
                         (module (translate/lean-namespace "LeanCljModel" ns)
                                 (str/join (map #(str "import " % "\n") (sort (concat cs own)))) [])))
     "functions" (vec (for [{:strs [id labels origin]} functions
                            :let [v (loaded id)
                                  error (cond
                                          (nil? v) (assoc origin "message" "not defined with leanfran.typed/defn when its namespace is loaded")
                                          (:error (of-marks id)) (own-failure by-id id (:error (of-marks id)))
                                          (get-in of-obligations [id :problem]) (assoc origin "message" (get-in of-obligations [id :problem])))]]
                        (cond-> {"id" id "model" "" "dependencies" []}
                          (contains? ids id) (assoc "model" (str (translate/lean-namespace "LeanCljModel" (:ns (sig-of v)))
                                                                 "." (dsl/ident (:name (sig-of v))))
                                                    "dependencies" (vec (sort (filter by-id (map id-of (calls v))))))
                          (get-in of-obligations [id :module]) (assoc "csimp" (csimp v))
                          (and error (seq labels)) (assoc "error" error))))
     "blocked" (vec (sort (blocked late expanded stopped fail)))}))
