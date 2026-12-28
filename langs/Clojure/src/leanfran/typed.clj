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
    [clojure.java.io :as io]
    [clojure.test]
    [clojure.test.check :as tc]
    [clojure.test.check.generators :as gen]
    [clojure.test.check.properties :as prop]
    [clojure.walk]
    [leanfran.core :as core]
    [leanfran.marks :as marks]
    [leanfran.property :as property]
    [leanfran.scan :as scan]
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


(clojure.core/defn- vars-of
  "The vars that the symbols in `forms` name in the namespace being loaded,
  without the function `nm` itself."
  [nm forms]
  (into {}
        (for [s (distinct (filter symbol? (tree-seq coll? seq forms)))
              :when (not= s nm)
              :let [v (try (ns-resolve *ns* s) (catch Exception _ nil))]
              :when (var? v)]
          [s (symbol v)])))


(clojure.core/defn- with-inline
  [definition nm arities marks]
  (if-let [[label predicate] (when-not (translate/marks-problem {:arities arities :marks marks})
                               (marks/inline marks))]
    (let [{:keys [params rest]} (types/binder-parts (:binders (first arities)))
          args (mapv first (cond-> params rest (conj rest)))
          args (conj args '%)]
      `(do
         ~definition
         (alter-meta! (var ~nm) assoc :lean/inline-preds {~label (fn ~args ~predicate)})
         (var ~nm)))
    definition))


(clojure.core/defn- portable-signature
  [nm sig]
  (let [{:keys [marks arities]} sig
        [label predicate] (marks/inline marks)
        args (:args (types/binder-parts (:binders (first arities))))
        specs (into {} (for [s (marks/specs marks)] [(list 'quote s) s]))]
    `(leanfran.runtime/attach-descriptor!
       ~nm {:lean/sig (assoc '~sig :specs ~specs)
            :lean/inline-preds ~(when predicate {label `(fn [~@args ~'%] ~predicate)})})))


(defmacro defn
  "Define a function with a Lean signature: `[x T y U] R` as in `deflean`.

    (defn name docstring? attr-map? [x T ...] R body)
    (defn name docstring? attr-map? ([x T] R body) ([x T y U] R body) ...)

  Binders take `(implicit α Type)` and `(inst (BEq α))` for a polymorphic
  function, and `& xs (List T)` last for the rest arguments.

  The attribute map, or the metadata of the name, takes the verification marks
  `:refines spec`, `:requires spec` and `:ensures {label spec}`, where a spec
  names a function of a `deflean` block or is a single inline Bool
  postcondition with `%` bound to the result. It also takes `:termination-by` and
  `:decreasing-by`, which give Lean the termination argument of a recursive
  function, and `:at`, the types, besides `Int`, at which `check-translation`
  runs a polymorphic function: `[{α String}]`."
  [nm & more]
  (let [[attrs more] (marks/attributes (cons nm more))
        arities (if (vector? (first more)) [(arity nm more)] (mapv #(arity nm %) more))
        marks (marks/of attrs)
        sig (merge {:arities arities
                    :ns (ns-name *ns*)
                    :name (with-meta nm nil)
                    :file *file*
                    :line (:line (meta &form))
                    :vars (vars-of nm [arities (second (marks/inline marks))])}
                   (when-let [tag (translate/hint [nm arities])] {:hint tag})
                   (when *unchecked-math* {:unchecked-math true})
                   (when marks {:marks marks})
                   (select-keys attrs model-keys))
        nm' (with-meta nm (assoc (apply dissoc attrs (concat model-keys marks/names))
                                 :lean/sig (list 'quote sig)))]
    (if-let [ns-name (get-in &env [:ns :name])]
      `(do
         (clojure.core/defn ~nm
           ~@(for [{:keys [binders body]} arities]
               (list (:args (types/binder-parts binders)) body)))
         ~(portable-signature nm (assoc sig :ns ns-name)))
      (with-inline
        `(clojure.core/defn ~nm'
           ~@(for [{:keys [binders body]} arities]
               (list (:args (types/binder-parts binders)) body)))
        nm arities marks))))


(clojure.core/defn attach-verification!
  "Attach a signature without changing the root of the Var."
  [^clojure.lang.Var v sig]
  (alter-meta! v assoc :lean/sig sig ::verified-root (.getRawRoot v))
  v)


(clojure.core/defn verified-root?
  "Whether the Var still has the root that verify annotated."
  [^clojure.lang.Var v]
  (identical? (::verified-root (meta v)) (.getRawRoot v)))


(defmacro verify
  "Give an ordinary defn in the same source file a Lean signature and marks.
  Use (verify f {:sig [[T1 T2 ...] R] :ensures {label spec}}) after the defn."
  [nm attrs]
  (if-let [ns-name (get-in &env [:ns :name])]
    (let [[params ret] (:sig attrs)
          info ((requiring-resolve 'cljs.analyzer.api/resolve) &env nm)
          arglists (:arglists info)
          args (first (if (= 'quote (first arglists)) (second arglists) arglists))]
      (when-not (and (vector? args) (= (count args) (count params)))
        (throw (ex-info "leanfran.typed/verify needs a matching fixed arity" {:name nm})))
      (portable-signature nm {:name nm :ns ns-name :marks (marks/of attrs)
                              :arities [{:binders (vec (interleave args params)) :ret ret}]}))
    (let [{:keys [line column]} (meta &form)
          error #(scan/fail *file* (or line 1) (or column 1) (str "leanfran.typed/verify: " %))
          disk (io/file *file*)
          source (if (.isFile disk) disk (io/resource *file*))
          ns (ns-name *ns*)
          id (when (symbol? nm) (symbol (str ns) (name nm)))
          {:keys [target form arity marks setting] :as declaration}
          (when source (get (scan/verifications *file* (scan/read-source (slurp source))) id))]
      (when-not (and declaration (= attrs (nth form 2)) (= nm (second form))
                     (= [line column] ((juxt :line :column) (meta form))))
        (error "expected a declaration after a defn in the same saved source file"))
      (when (and (nil? setting) *unchecked-math*)
        (error "the defn must not use *unchecked-math*"))
      (let [^clojure.lang.Var v (ns-resolve *ns* (symbol (name nm)))
            expected-class (str (munge (str ns)) "$" (munge (name nm)))]
        (when-not (and (var? v) (= *ns* (:ns (meta v))) (= *file* (:file (meta v)))
                       (= (:line (meta target)) (:line (meta v)))
                       (= expected-class (some-> v .getRawRoot class .getName)))
          (error "the Var is not bound to the preceding defn"))
        (let [nm (symbol (name nm))]
          (with-inline
            `(attach-verification! (var ~nm)
                                   '~(merge {:arities [arity]
                                             :ns ns :name nm
                                             :file *file* :line (:line (meta target))
                                             :vars (vars-of nm [arity (marks/specs marks) (second (marks/inline marks))])}
                                            (when marks {:marks marks})
                                            (select-keys attrs model-keys)))
            nm [arity] marks))))))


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
  "The name of the model that `check-translation` calls for the arity of number `i` of a
  function at the types `inst`, given the Lean source of its models: another
  one when the function or a function that it calls changes."
  [{:keys [ns name]} i inst source]
  (symbol (str "c" (subs (core/sha256 (pr-str [ns name i (sort-by pr-str inst) source])) 0 16))))


(clojure.core/defn- model-source
  [v]
  (translate/source (translate/components [v] false)))


(clojure.core/defn- predicate-check-name
  [base]
  (symbol (str base "-predicate")))


(clojure.core/defn check-commands
  "The `leanfran.dsl` commands of the functions that `check-translation` calls
  for the function `v`: its model at the types of the check, and its inline
  postcondition when present."
  [v]
  (let [{:keys [ns name arities at marks] :as sig} (:lean/sig (meta v))
        source (model-source v)]
    (mapcat identity
            (for [[i a] (map-indexed vector arities)
                  inst (distinct (map #(instantiation a %) (cons {} at)))
                  :let [{:keys [params rest]} (types/binder-parts (:binders a))
                        s (partial substitute inst)
                        xs (mapv #(symbol (str "a" %)) (range (count params)))
                        r (when rest 'arest)
                        args (cond-> xs rest (conj r))
                        binders (vec (concat (mapcat (fn [x [_ t]] [x (s t)]) xs params)
                                             (when rest [r (s (second rest))])))
                        ret (s (:ret a))
                        base (check-name sig i inst source)
                        model #(symbol (str (translate/lean-namespace "LeanCljCheck" ns) "." %))
                        [label] (when-not (translate/marks-problem sig) (marks/inline marks))]]
              (cond-> [(list 'def base binders ret (list* (model (translate/arity-name sig a)) args))]
                label (conj (list 'def (predicate-check-name base) (conj binders 'result ret) 'Bool
                                  (list* (model (marks/inline-name name label)) (conj args 'result)))))))))


(clojure.core/defn- rejected-name
  "The name that stands for the models of the function `v` when Lean rejects
  them."
  [v]
  (let [{:keys [ns name]} (:lean/sig (meta v))]
    (symbol (str "rejected" (subs (core/sha256 (pr-str [ns name (model-source v)])) 0 16)))))


(clojure.core/defn rejected-commands
  "The `leanfran.dsl` commands that stand for `check-commands` when Lean rejects
  the models of the function `v`."
  [v]
  [(list 'def (rejected-name v) [] 'Bool true)])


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
  (let [{:keys [ns arities marks] :as sig} (:lean/sig (meta v))
        insts (mapv #(instantiation % at) arities)
        listed (set (for [a arities at (cons {} (:at sig))] (instantiation a at)))]
    (doseq [inst insts :when (not (contains? listed inst))]
      (throw (ex-info (str "leanfran.typed: " (subs (str v) 2) " has no model at " (pr-str inst)
                           "; list the types in ^{:at [" (pr-str inst) "]} of the function")
                      {:function v :at at})))
    (let [source (model-source v)
          checks (check-namespace ns)
          [label] (when-not (translate/marks-problem sig) (marks/inline marks))
          lookup (fn [n]
                   (if-let [f (ns-resolve checks n)]
                     (core/lean-function f)
                     (throw (if (ns-resolve checks (rejected-name v))
                              (ex-info (str "leanfran: " (subs (str v) 2) ": Lean rejects the model; 'leanfran --lang clojure check' prints why")
                                       {:function v})
                              (core/out-of-date ns core/check-block)))))]
      (mapv (fn [i inst]
              (let [base (check-name sig i inst source)]
                (cond-> {:model (lookup base)}
                  label (assoc :inline {:label label :lean (lookup (predicate-check-name base))
                                        :clj (get-in (meta v) [:lean/inline-preds label])}))))
            (range) insts))))


(declare check-translation*)


(clojure.core/defn- overflow?
  "Whether `e` is the exception of `+`, `-`, `*`, `inc` and `dec` on a `Long`
  overflow, which has no message when the JVM throws it often."
  [e]
  (and (instance? ArithmeticException e) (contains? #{"integer overflow" "long overflow" nil} (ex-message e))))


(clojure.core/defn check-translation
  "Compare the `leanfran.typed/defn` function `v` with its Lean model on
  inputs generated from the signature, as `clojure.test.check/quick-check`,
  arity by arity. The model is the one that `leanfran --lang clojure sync`
  generated, for a function with verification marks, one that a `deflean` block
  names in `(clojure f ...)`, or one that such a function calls. A call where `Long`
  arithmetic of the Clojure function overflows is outside what the model describes
  and is not compared; one that throws another exception, and a result that is not a
  value of the return type, fail. An arity whose inputs all overflow fails too. The
  result is that of the first arity that fails, or of the last.

  Options: those of `check`, and `:at`, the types of the type variables of a
  polymorphic function (`{α Int}`, `Int` for the ones it leaves out; the
  function lists other ones in its `:at` metadata). Each arity must reach the
  predicates of `:sometimes`.

  The result has `:compared` and `:out-of-domain`, the numbers of inputs that were
  compared and that overflowed, without those of shrinking, and `:verdict`:

  - `:sampled`: every arity passes. The counts, with `:reached`, are of all arities.
  - `:violated`: an input fails. `:counterexample` has the arity, the shrunk
    arguments, and the values of the function and of the model on them. The counts are
    of the arities up to this one.
  - `:unknown`: the inputs do not test the arity `:arity`, whose counts the result has.
    `:reason` is `:all-out-of-domain`, `:unreached-sometimes` or `:sometimes-failed`.

  A failure has a `:message`, which says the same with the seed and the run."
  ([v] (check-translation v {}))
  ([v opts]
   (binding [types/*preferred-module-prefix* (module-prefix (:ns (:lean/sig (meta v))))]
     (check-translation* v opts))))


(clojure.core/defn- check-translation*
  [v {:keys [num-tests seed gens big-ints? at max-size sometimes] :or {max-size 200}}]
  (let [num-tests (property/runs num-tests)
        seed (property/seed seed)
        id (subs (str v) 2)
        arities (:arities (:lean/sig (meta v)))
        models (model-fns v at)
        f @v]
    (clojure.core/loop [i 0 last-result nil totals {:compared 0 :out-of-domain 0} all-reached (property/zero-counts sometimes)]
      (if (= i (count arities))
        (cond-> (merge last-result totals {:verdict :sampled})
          (seq sometimes) (assoc :reached all-reached))
        (let [a (arities i)
              inst (instantiation a at)
              {:keys [params rest]} (types/binder-parts (:binders a))
              ps (cond-> params rest (conj rest))
              g (binding [types/*big-ints* (boolean big-ints?)]
                  (mapv (fn [[p t]] (or (get gens p) (types/gen (substitute inst t)))) ps))
              ret (substitute inst (:ret a))
              {:keys [model inline]} (models i)
              call (fn [args] (if rest (apply f (concat (butlast args) (last args))) (apply f args)))
              attempt #(try (%) (catch Exception e e))
              predicates (fn [args value]
                           (let [args (conj (vec args) value)]
                             [(attempt #(apply (:clj inline) args))
                              (attempt #(apply (:lean inline) args))]))
              agreement (fn [args]
                          (let [[problem actual] (try [nil (call args)] (catch Exception e [e nil]))]
                            (cond
                              (nil? problem) (and (types/valid? ret actual) (types/same? (apply model args) actual)
                                                  (or (not inline)
                                                      (let [[clj lean] (predicates args actual)]
                                                        (and (boolean? clj) (= clj lean))))
                                                  {:actual actual})
                              (overflow? problem) :out-of-domain
                              :else (throw problem))))
              trials (volatile! {:out-of-domain 0 :reached (property/zero-counts sometimes)})
              report (fn [{:keys [type result num-tests] [args] :args}]
                       (when (= :trial type)
                         (if (= :out-of-domain result)
                           (vswap! trials update :out-of-domain inc)
                           (when-not (:failure @trials)
                             (let [[reached failure] (property/reach sometimes (:reached @trials) args (:actual result))]
                               (vswap! trials assoc :reached reached :failure failure :run (dec num-tests)))))))
              r (tc/quick-check num-tests
                                (prop/for-all [args (apply gen/tuple g)] (agreement args))
                                :max-size max-size :seed seed :reporter-fn report)
              {:keys [out-of-domain reached failure run]} @trials
              counts {:compared (- (:num-tests r) out-of-domain) :out-of-domain out-of-domain}
              totals (merge-with + totals counts)
              arity-id (str id (when (> (count arities) 1) (str " (arity " (count ps) ")")))
              unknown (merge {:pass? false :verdict :unknown :arity (count ps) :num-tests num-tests :seed seed} counts)
              sampled (when (:pass? r)
                        (cond
                          (zero? (:compared counts))
                          (assoc unknown
                                 :reason :all-out-of-domain
                                 :message (str arity-id ": 0 of " num-tests " inputs stayed within Long range (seed " seed ")"))

                          failure
                          (merge (property/failed {:id arity-id :params (map first ps)} seed run failure)
                                 unknown
                                 {:reason :sometimes-failed})

                          :else
                          (property/reached-result (assoc unknown :pass? true) arity-id sometimes reached (:compared counts))))]
          (cond
            (:pass? sampled) (recur (inc i) r totals (merge-with + all-reached reached))
            sampled sampled
            :else
            (let [args (first (get-in r [:shrunk :smallest]))
                  actual (attempt #(call args))
                  expected (attempt #(apply model args))
                  predicate? (and inline (types/valid? ret actual) (types/same? actual expected))
                  [clj lean] (when predicate? (predicates args actual))
                  [problem detail] (cond
                                     predicate? [(str "inline :ensures " (:label inline) " mismatch")
                                                 (str "Lean: " (pr-str lean) ", Clojure: " (pr-str clj))]
                                     (instance? Exception expected) ["the model failed" (str "error: " expected)]
                                     :else ["mismatch" (str "expected: " (pr-str expected) ", got: "
                                                            (if (instance? Exception actual) (str "failed: " actual) (pr-str actual)))])]
              (assoc (merge r totals)
                     :verdict :violated
                     :counterexample (cond-> {:arity (count ps) :args args :clojure actual :model expected}
                                       predicate? (assoc :predicate {:label (:label inline) :clojure clj :model lean}))
                     :message (str id ": " problem " (seed " seed ", run " (dec (:num-tests r)) ")\n"
                                   (property/shown-input (map first ps) args) "\n  " detail)))))))))


(clojure.core/defn check
  "Compare the `leanfran.typed/defn` function `v` with the Lean functions of
  its verification marks on inputs generated from the signature: the results
  equal those of `:refines`, and `:ensures` hold, in the order that they are
  written in, on the inputs that satisfy `:requires`. A function that throws
  fails. It runs the code that `leanfran --lang clojure sync` generated for the
  blocks of the specifications.

  Options: `:num-tests`, the number of inputs that satisfy `:requires`
  (`LEANFRAN_RUNS`, or 200), `:seed` (`LEANFRAN_SEED`, or 1), `:gens`, a map from
  parameter names to generators that replace the ones of their types,
  `:big-ints?`, to generate integers on the bounds of `Long` and beyond (which recursion on a `Nat`
  would take that many steps to finish), `:max-size`, the largest size of
  generated collections (200), and `:sometimes`, a map from labels to predicates that
  take the arguments and the result, as `:ensures` do. `check` fails when no input
  that passes reaches one of them, and otherwise gives the number of inputs that reach
  each as `:reached`.

  The result has `:pass?`, `:num-tests` and `:seed`. A failure carries
  `:counterexample`, with the label and the shrunk arguments, and `:message`,
  which says what failed with the seed and the number of the input."
  ([v] (check v {}))
  ([v opts]
   (binding [types/*preferred-module-prefix* (module-prefix (:ns (:lean/sig (meta v))))]
     (property/check v opts))))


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
