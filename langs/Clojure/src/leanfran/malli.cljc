(ns leanfran.malli
  "malli instrumentation of `leanfran.typed/defn` functions from their Lean
  signatures. malli is the user's dependency; this namespace loads it when
  called."
  (:require
    [leanfran.types :as types]))


#?(:clj (set! *warn-on-reflection* true))


#?(:clj (do (defn register!
              "Register the Malli function schema (`leanfran.types/fn-schema`) of each
  Lean-signed function in `nss` that has no registered schema. Returns the
  newly registered vars; leaves user registrations such as `malli.core/=>` intact."
              [nss]
              (let [register (requiring-resolve 'malli.core/-register-function-schema!)
                    schemas ((requiring-resolve 'malli.core/function-schemas))]
                (vec (for [ns nss
                           :let [ns (the-ns ns)]
                           [sym v] (ns-interns ns)
                           :when (and (or (:lean/sig (meta v)) (contains? (meta v) :lean/params))
                                      (not (get-in schemas [(ns-name ns) sym])))]
                       (do (register (ns-name ns) sym (types/fn-schema v) {})
                           v)))))


            (defn instrument!
              "`register!` the functions of the namespaces `nss`, then instrument them with
  `malli.instrument/instrument!`, so that calls with arguments outside their
  Lean types throw. `opts` go to `instrument!` (`:report`, `:scope`)."
              ([nss] (instrument! nss {}))
              ([nss opts]
               (register! nss)
               ((requiring-resolve 'malli.instrument/instrument!)
                (merge {:filters [(apply (requiring-resolve 'malli.instrument/-filter-ns) (map #(ns-name (the-ns %)) nss))]}
                       opts))))))


(def ^:private scalars
  '{:boolean Bool, boolean? Bool, :double Float, double? Float, :nil Unit, nil? Unit,
    :int Int, nat-int? Nat, :string String})


(def ^:private collections
  '{:vector [Array 1], :set [Set 1], :map-of [Map 2], :tuple [Prod 2],
    :maybe [Option 1], :sequential [List 1]})


(defn- comparison
  [schema t path input?]
  (let [{:keys [lean warning]}
        (cond
          (contains? scalars schema)
          {:lean (scalars schema)
           :warning (case schema
                      (:int nat-int?) (if input?
                                        "Malli only accepts fixed-precision integers; Lean also accepts arbitrary precision"
                                        "Lean may return arbitrary-precision integers that Malli rejects")
                      :string "Malli accepts lone UTF-16 surrogates; Lean String rejects them"
                      nil)}

          (vector? schema)
          (let [[kind child] schema
                nested-maybe? (and (= kind :maybe) (vector? child) (= :maybe (first child)))]
            (when-let [[head arity] (collections kind)]
              (when (and (= (inc arity) (count schema)) (not nested-maybe?))
                {:lean (list* head (repeat arity '_))}))))
        head (when (seq? t) ({'Clj.Map 'Map, 'Clj.Set 'Set} (first t) (first t)))
        matches? (if (seq? lean)
                   (and (= head (first lean)) (= (count t) (count lean)))
                   (= t lean))
        diagnostic (fn [level message] {:level level :message (str path ": " message)})]
    (cond
      (nil? lean) [(diagnostic :error (str "unsupported literal Malli schema " (pr-str schema)
                                           "; refs, properties, and nested :maybe are not supported"))]
      (not matches?) [(diagnostic :error (str "Malli " (pr-str schema) " does not match Lean " (pr-str t)))]
      (= :sequential (first (when (vector? schema) schema)))
      [(diagnostic :error "Malli :sequential accepts vectors but Lean List rejects them")]
      (seq? lean) (mapcat (fn [i s inner] (comparison s inner (str path "." (inc i)) input?))
                          (range) (rest schema) (rest t))
      warning [(diagnostic :warning warning)]
      :else [])))


(defn compatibility
  "Diagnostics for comparing one literal Malli function schema with a Lean signature."
  [schema {:keys [arities]}]
  (let [[_ args ret] (when (vector? schema) schema)
        {:keys [binders] lean-ret :ret} (first arities)
        {:keys [params rest type-params]} (types/binder-parts binders)
        error (fn [message] [{:level :error :message message}])]
    (cond
      (not (and (vector? schema) (= 3 (count schema)) (= :=> (first schema))
                (vector? args) (= :cat (first args))))
      (error "expected literal [:=> [:cat ...] R]; guards, registries and multiple arities are not supported")
      (or (not= 1 (count arities)) rest (seq type-params))
      (error "Malli compatibility needs one fixed arity with no type parameters")
      (not= (dec (count args)) (count params))
      (error "Malli and Lean have different argument counts")
      :else (vec (concat (mapcat (fn [i s [_ t]] (comparison s t (str "argument " (inc i)) true))
                                 (range) (next args) params)
                         (comparison ret lean-ret "result" false))))))


#?(:clj (defn check-compatibility!
          "Compare a loaded Var's Malli registration to its same-file declaration."
          [v declarations origin fail]
          (let [ns (find-ns 'malli.core)
                id (symbol v)
                entry (when ns (get-in ((ns-resolve ns 'function-schemas)) [(symbol (namespace id)) (symbol (name id))]))
                report (fn [declaration level message]
                         (let [{:keys [file line column]}
                               (if declaration (assoc (meta (:form declaration)) :file (:file declaration)) origin)
                               message (str "Malli schema of " id ": " message)]
                           (case level
                             :error (fail file line column message)
                             :warning (binding [*out* *err*] (println (str file ":" line ":" column ": warning: " message))))))]
            (cond
              (next declarations)
              (report (second declarations) :error "expected exactly one same-file m/=> declaration")

              (seq declarations)
              (let [{:keys [schema] :as declaration} (first declarations)
                    diagnostics (compatibility schema (:lean/sig (meta v)))]
                (doseq [{:keys [level message]} diagnostics
                        :when (= :error level)]
                  (report declaration level message))
                (when-not (and entry (= schema ((ns-resolve ns 'form) (:schema entry))))
                  (report declaration :error "the loaded registration differs from the literal m/=> declaration"))
                (doseq [{:keys [level message]} diagnostics]
                  (report declaration level message)))

              entry (report nil :error "expected a literal m/=> declaration in the same source file")))))
