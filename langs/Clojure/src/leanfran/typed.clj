(ns leanfran.typed
  "Clojure functions with Lean signatures.

    (leanfran.typed/defn insert-sorted [x Int xs (List Int)] (List Int)
      ...)

  The function is an ordinary Clojure function. Its signature and body are
  kept in the var's `:lean/sig` metadata, from which `(clojure insert-sorted)`
  in a `deflean` block renders a Lean model of the function to prove things
  about."
  (:refer-clojure :exclude [defn loop letfn])
  (:require
    [clojure.string :as str]
    [clojure.test]
    [clojure.test.check :as tc]
    [clojure.test.check.generators :as gen]
    [clojure.test.check.properties :as prop]
    [clojure.walk]
    [leanfran.core :as core]
    [leanfran.translate :as translate]
    [leanfran.types :as types]))


(set! *warn-on-reflection* true)


(def ^:private model-keys
  [:termination-by :decreasing-by :at])


(clojure.core/defn- arity
  "One arity `[binders] R body` of a `defn`, checked."
  [nm [bs ret & body]]
  (when-not (vector? bs)
    (throw (ex-info (str "leanfran.typed: " nm " needs a binder vector [x T ...] and a Lean return type") {:name nm})))
  (let [{:keys [params]} (types/binder-parts bs)]
    (when-not (every? #(or (symbol? %) (vector? %) (map? %)) (map first params))
      (throw (ex-info (str "leanfran.typed: " nm " takes names or destructuring forms as parameters") {:name nm :binders bs}))))
  (when-not (= 1 (count body))
    (throw (ex-info (str "leanfran.typed: " nm " needs exactly one body form per arity") {:name nm :body body})))
  {:binders bs :ret ret :body (first body)})


(defmacro defn
  "Define a function with a Lean signature: `[x T y U] R` as in `deflean`.

    (defn name docstring? [x T ...] R body)
    (defn name docstring? ([x T] R body) ([x T y U] R body) ...)

  Binders take `(implicit α Type)` and `(inst (BEq α))` for a polymorphic
  function, and `& xs (List T)` last for the rest arguments.
  `:termination-by` and `:decreasing-by` metadata on the name give Lean the
  termination argument of a recursive function, and `:at` the types, besides
  `Int`, at which `check` runs a polymorphic function: `[{α String}]`."
  [nm & more]
  (let [[doc more] (if (string? (first more)) [(first more) (rest more)] [nil more])
        arities (if (vector? (first more)) [(arity nm more)] (mapv #(arity nm %) more))
        sig (merge {:arities arities
                    :ns (ns-name *ns*)
                    :name nm
                    :file *file*
                    :line (:line (meta &form))}
                   (select-keys (meta nm) model-keys))
        nm' (vary-meta nm #(-> (apply dissoc % model-keys)
                               (assoc :lean/sig (list 'quote sig))))]
    `(clojure.core/defn ~nm' ~@(when doc [doc])
       ~@(for [{:keys [binders body]} arities]
           (list (:args (types/binder-parts binders)) body)))))


(defmacro loop
  "`clojure.core/loop` whose bindings carry Lean types: `[i T init ...]`.
  `:termination-by` and `:decreasing-by` metadata on the vector give Lean the
  termination argument."
  [bindings & body]
  (when-not (and (vector? bindings) (zero? (rem (count bindings) 3)) (every? symbol? (take-nth 3 bindings)))
    (throw (ex-info "leanfran.typed: loop needs bindings [name Type init ...]" {:bindings bindings})))
  `(clojure.core/loop ~(vec (mapcat (fn [[n _ v]] [n v]) (partition 3 bindings))) ~@body))


(clojure.core/defn- module-prefix
  "The prefix of the deflean modules of the Clojure namespace `ns`."
  [ns]
  (let [m (core/module-name ns 'x)]
    (subs m 0 (dec (count m)))))


(clojure.core/defn- substitute
  [at t]
  (clojure.walk/postwalk #(if (and (symbol? %) (contains? at %)) (get at %) %) t))


(clojure.core/defn- instantiation
  "The types of the type variables of the arity `a`: `at`, with `Int` for the
  ones it leaves out."
  [a at]
  (merge (zipmap (:type-vars (types/binder-parts (:binders a))) (repeat 'Int)) at))


(clojure.core/defn- check-name
  "The name of the model that `check` calls for the arity of number `i` of a
  function at the types `inst`, given the Lean source of its models: another
  one when the function or a function that it calls changes."
  [{:keys [ns name]} i inst source]
  (symbol (str "c" (subs (core/sha256 (pr-str [ns name i (sort-by pr-str inst) source])) 0 16))))


(clojure.core/defn- model-source
  [v]
  (translate/source (translate/components [v] false)))


(clojure.core/defn check-commands
  "The `leanfran.dsl` commands of the functions that `check` calls for the
  function `v`: its model at the types that a check may instantiate it at."
  [v]
  (let [{:keys [ns arities at] :as sig} (:lean/sig (meta v))
        source (model-source v)]
    (for [[i a] (map-indexed vector arities)
          inst (distinct (map #(instantiation a %) (cons {} at)))
          :let [{:keys [params rest]} (types/binder-parts (:binders a))
                s (partial substitute inst)
                xs (map #(symbol (str "a" %)) (range (count params)))
                r (when rest 'arest)]]
      (list 'def (check-name sig i inst source)
            (vec (concat (mapcat (fn [x [_ t]] [x (s t)]) xs params)
                         (when rest [r (s (second rest))])))
            (s (:ret a))
            (list* (symbol (str (translate/lean-namespace "LeanCljCheck" ns) "." (translate/arity-name sig a)))
                   (concat xs (when rest [r])))))))


(def ^:private loaded-checks
  (atom {}))


(clojure.core/defn- check-namespace
  "The namespace of the models that sync generated for the functions of the
  Clojure namespace `ns`, loaded."
  [ns]
  (let [[options source] (core/check-source ns)
        text (core/generated ns core/check-block options source)
        nm (symbol (str "leanfran.check." ns))]
    (when-not text (throw (core/out-of-date ns core/check-block)))
    (locking loaded-checks
      (when-not (= text (get @loaded-checks nm))
        (remove-ns nm)
        (binding [*ns* (create-ns nm)]
          (refer-clojure)
          (doseq [f (core/read-forms text)] (eval f)))
        (swap! loaded-checks assoc nm text)))
    (the-ns nm)))


(clojure.core/defn- model-fns
  "The Lean models of the arities of the function `v` as Clojure functions,
  instantiated at the types `at`: one function per arity, taking the arguments
  of that arity."
  [v at]
  (let [{:keys [ns arities] :as sig} (:lean/sig (meta v))
        insts (mapv #(instantiation % at) arities)
        listed (set (for [a arities at (cons {} (:at sig))] (instantiation a at)))]
    (doseq [inst insts :when (not (contains? listed inst))]
      (throw (ex-info (str "leanfran.typed: " (subs (str v) 2) " has no model at " (pr-str inst)
                           "; list the types in ^{:at [" (pr-str inst) "]} of the function")
                      {:function v :at at})))
    (let [source (model-source v)
          checks (check-namespace ns)]
      (mapv (fn [i inst]
              (if-let [f (ns-resolve checks (check-name sig i inst source))]
                @f
                (throw (core/out-of-date ns core/check-block))))
            (range) insts))))


(declare check*)


(clojure.core/defn- env
  ^String [name]
  (System/getenv name))


(clojure.core/defn- setting
  "The number `value`, or else that of the environment variable `variable`,
  or `default`; from `least` to `most`."
  [value option variable default least most]
  (let [text (env variable)
        [name shown n] (cond
                         (some? value) [option (pr-str value) (when (int? value) value)]
                         (or (nil? text) (= "" text)) [nil nil default]
                         :else [variable (pr-str text) (when (re-matches #"[0-9]+" text) (parse-long text))])]
    (if (and n (<= least n most))
      n
      (throw (ex-info (str "leanfran: " name " must be a decimal number between " least " and " most " (got " shown ")")
                      {:name name :value (if (some? value) value text)})))))


(clojure.core/defn- failure-message
  "What a failure of the test.check result `r` of the function `id` says. The
  run is the number, from 0, of the first input that failed, before shrinking."
  [id seed r params args problem detail]
  (str id ": " problem " (seed " seed ", run " (dec (:num-tests r)) ")\n"
       "  input: " (str/join ", " (map (fn [p a] (str (pr-str p) "=" (pr-str a))) params args)) "\n"
       "  " detail))


(clojure.core/defn check
  "Compare the `leanfran.typed/defn` function `v` with its Lean model on
  inputs generated from the signature, as `clojure.test.check/quick-check`,
  arity by arity. The model is the one that `leanfran --lang clojure sync`
  generated, for a function that a `deflean` block names in `(clojure f ...)` or
  that such a function calls. A call where the Clojure function throws is outside what the
  model describes and passes; a result that is not a value of the return type
  fails. The result is that of the first arity that fails, or of the last.

  Options: `:num-tests` (`LEANFRAN_RUNS`, or 200), `:seed` (`LEANFRAN_SEED`,
  or 1), `:gens`, a map from parameter names to generators that replace the
  ones of their types, `:at`, the types of the type variables of a polymorphic
  function (`{α Int}`, `Int` for the ones it leaves out; the function lists
  other ones in its `:at` metadata), `:big-ints?`, to
  generate integers beyond `Long` (which recursion on a `Nat` would take that
  many steps to finish), `:max-size`, the largest size of generated
  collections (200), and `:throws`, `:pass` (the default) or `:fail` to count
  a call that throws as a failure.

  A failure carries `:counterexample`: the arity, the shrunk arguments, and the
  values of the function and of the model on them, and `:message`, which says
  the same with the seed and the run."
  ([v] (check v {}))
  ([v opts]
   (binding [types/*preferred-module-prefix* (module-prefix (:ns (:lean/sig (meta v))))]
     (check* v opts))))


(clojure.core/defn- check*
  [v {:keys [num-tests seed gens big-ints? at max-size throws] :or {max-size 200 throws :pass}}]
  (let [num-tests (setting num-tests :num-tests "LEANFRAN_RUNS" 200 1 Integer/MAX_VALUE)
        seed (setting seed :seed "LEANFRAN_SEED" 1 0 Long/MAX_VALUE)
        arities (:arities (:lean/sig (meta v)))
        models (model-fns v at)
        f @v]
    (clojure.core/loop [i 0 last-result nil]
      (if (= i (count arities))
        last-result
        (let [a (arities i)
              inst (instantiation a at)
              {:keys [params rest]} (types/binder-parts (:binders a))
              ps (cond-> params rest (conj rest))
              g (binding [types/*big-ints* (boolean big-ints?)]
                  (mapv (fn [[p t]] (or (get gens p) (types/gen (substitute inst t)))) ps))
              ret (substitute inst (:ret a))
              model (models i)
              call (fn [h args] (if rest (apply h (concat (butlast args) (last args))) (apply h args)))
              run (fn [args] (try (call f args) (catch Exception e [::threw e])))
              agrees? (fn [args]
                        (let [actual (run args)]
                          (if (and (vector? actual) (= ::threw (first actual)))
                            (= :pass throws)
                            (and (types/valid? ret actual) (= (apply model args) actual)))))
              r (apply tc/quick-check num-tests
                       (prop/for-all [args (apply gen/tuple g)] (agrees? args))
                       [:max-size max-size :seed seed])]
          (if (:pass? r)
            (recur (inc i) r)
            (let [args (first (get-in r [:shrunk :smallest]))
                  actual (run args)
                  threw? (and (vector? actual) (= ::threw (first actual)))
                  actual (if threw? (second actual) actual)
                  expected (try (apply model args) (catch Exception e e))
                  [problem detail] (if (instance? Exception expected)
                                     ["the spec failed" (str "error: " expected)]
                                     ["mismatch" (str "expected: " (pr-str expected)
                                                      ", got: " (if threw? (str "failed: " actual) (pr-str actual)))])]
              (assoc r
                     :counterexample {:arity (count ps) :args args :clojure actual :model expected}
                     :message (failure-message (subs (str v) 2) seed r (map first ps) args problem detail)))))))))


(defmacro defcheck
  "A `clojure.test` test that runs `check` on the `leanfran.typed/defn`
  function `f` and reports the message of a failure.

    (defcheck sort-ints-agrees sort-ints {:num-tests 200})"
  ([name f] `(defcheck ~name ~f {}))
  ([name f opts]
   `(clojure.test/deftest ~name
      (let [r# (check (var ~f) ~opts)]
        (clojure.test/is (:pass? r#) (:message r#))))))


(defmacro letfn
  "`clojure.core/letfn` whose functions carry Lean signatures:
  `[(f [x T ...] R body) ...]`. A function may call the ones before it, and
  itself through `recur` or by name."
  [fns & body]
  `(clojure.core/letfn ~(vec (for [[nm bs _ & fbody] fns] (list* nm (vec (take-nth 2 bs)) fbody))) ~@body))
