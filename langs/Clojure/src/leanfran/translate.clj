(ns leanfran.translate
  "Lean models of Clojure functions defined with `leanfran.typed/defn`.

  `components` turns the `:lean/sig` of each function into `leanfran.dsl`
  commands: a `def` whose body is the Clojure body written with the models of
  `clojure.core` in `Clj`. Lean infers the types; the translation only follows
  the syntax. The models of the functions of the Clojure namespace `a.b-c` are
  in the Lean namespace `LeanCljModel.A.BC`, or `LeanCljCheck.A.BC` for the
  ones that `leanfran.typed/check` runs."
  (:require
    [clojure.string :as str]
    [clojure.walk :as walk]
    [leanfran.dsl :as dsl]
    [leanfran.marks :as marks]
    [leanfran.types :as types]))


(set! *warn-on-reflection* true)


(def ^:private ^:dynamic *where*
  "The `leanfran.typed/defn` being translated: `{:file :line :name}`."
  nil)


(defn- fail
  [msg form]
  (let [{:keys [file line name]} *where*]
    (throw (ex-info (str (when file (str file ":" line ": ")) "leanfran.translate: "
                         (when name (str "in " name ": ")) msg ": " (pr-str form))
                    {:form form :where *where* ::message (str msg ": " (pr-str form))}))))


;; Names

(defn camel
  "The component of a Lean name for the component `s` of a Clojure name."
  [s]
  (->> (str/split (munge (str s)) #"[-_]")
       (remove str/blank?)
       (map #(str (str/upper-case (subs % 0 1)) (subs % 1)))
       (apply str)))


(defn lean-namespace
  "The Lean name below `root` of the Clojure namespace `ns-name`."
  [root ns-name]
  (str/join "." (cons root (map camel (str/split (str ns-name) #"\.")))))


;; clojure.core

(def ^:private fns
  "clojure.core functions that are one model in `Clj`: the model, the
  arities it takes, and the argument positions that take a function, where a
  keyword stands for its lookup function."
  {'inc {:model 'Clj.inc :arity #{1}}
   'inc' {:model 'Clj.inc :arity #{1}}
   'dec {:model 'Clj.dec :arity #{1}}
   'dec' {:model 'Clj.dec :arity #{1}}
   'quot {:model 'Clj.quot :arity #{2}}
   'rem {:model 'Clj.rem :arity #{2}}
   'mod {:model 'Clj.mod :arity #{2}}
   'zero? {:model 'Clj.zero? :arity #{1}}
   'pos? {:model 'Clj.pos? :arity #{1}}
   'neg? {:model 'Clj.neg? :arity #{1}}
   'even? {:model 'Clj.even? :arity #{1}}
   'odd? {:model 'Clj.odd? :arity #{1}}
   'not {:model 'Clj.not :arity #{1}}
   'nil? {:model 'Clj.nil? :arity #{1}}
   'some? {:model 'Clj.some? :arity #{1}}
   'first {:model 'Clj.first :arity #{1}}
   'rest {:model 'Clj.rest :arity #{1}}
   'next {:model 'Clj.next :arity #{1}}
   'seq {:model 'Clj.seq :arity #{1}}
   'count {:model 'Clj.count :arity #{1}}
   'empty? {:model 'Clj.empty? :arity #{1}}
   'map {:model 'Clj.map :arity #{2} :fn-args #{0}}
   'filter {:model 'Clj.filter :arity #{2} :fn-args #{0}}
   'remove {:model 'Clj.remove :arity #{2} :fn-args #{0}}
   'reduce {:model 'Clj.reduce :arity #{3} :fn-args #{0}}
   'take {:model 'Clj.take :arity #{2}}
   'drop {:model 'Clj.drop :arity #{2}}
   'reverse {:model 'Clj.reverse :arity #{1}}
   'vec {:model 'Clj.vec :arity #{1}}
   'cons {:model 'Clj.cons :arity #{2}}
   'concat {:model 'Clj.concat :arity #{2}}
   'conj {:model 'Clj.conj :arity #{2}}
   'into {:model 'Clj.into :arity #{2}}
   'contains? {:model 'Clj.contains? :arity #{2}}
   'nthnext {:model 'Clj.nthnext :arity #{2}}
   'nthrest {:model 'Clj.nthrest :arity #{2}}
   'some {:model 'Clj.someBy :arity #{2} :fn-args #{0}}
   'every? {:model 'Clj.every? :arity #{2} :fn-args #{0}}
   'not-every? {:model 'Clj.notEvery? :arity #{2} :fn-args #{0}}
   'not-any? {:model 'Clj.notAny? :arity #{2} :fn-args #{0}}
   'mapcat {:model 'Clj.mapcat :arity #{2} :fn-args #{0}}
   'keep {:model 'Clj.keep :arity #{2} :fn-args #{0}}
   'map-indexed {:model 'Clj.mapIndexed :arity #{2} :fn-args #{0}}
   'keep-indexed {:model 'Clj.keepIndexed :arity #{2} :fn-args #{0}}
   'last {:model 'Clj.last :arity #{1}}
   'butlast {:model 'Clj.butlast :arity #{1}}
   'take-while {:model 'Clj.takeWhile :arity #{2} :fn-args #{0}}
   'drop-while {:model 'Clj.dropWhile :arity #{2} :fn-args #{0}}
   'split-at {:model 'Clj.splitAt :arity #{2}}
   'interpose {:model 'Clj.interpose :arity #{2}}
   'interleave {:model 'Clj.interleave :arity #{2}}
   'distinct {:model 'Clj.distinct :arity #{1}}
   'mapv {:model 'Clj.mapv :arity #{2} :fn-args #{0}}
   'filterv {:model 'Clj.filterv :arity #{2} :fn-args #{0}}
   'partition {:model 'Clj.partition :arity #{2}}
   'partition-all {:model 'Clj.partitionAll :arity #{2}}
   'sort {:model 'Clj.sort :arity #{1}}
   'sort-by {:model 'Clj.sortBy :arity #{2} :fn-args #{0}}
   'max-key {:model 'Clj.maxKey :arity #{3} :fn-args #{0}}
   'min-key {:model 'Clj.minKey :arity #{3} :fn-args #{0}}
   'not-empty {:model 'Clj.notEmpty :arity #{1}}
   'empty {:model 'Clj.empty :arity #{1}}
   'subvec {:model 'Clj.subvec :arity #{3}}
   'select-keys {:model 'Clj.selectKeys :arity #{2}}
   'set {:model 'Clj.toSet :arity #{1}}
   'frequencies {:model 'Clj.frequencies :arity #{1}}
   'group-by {:model 'Clj.groupBy :arity #{2} :fn-args #{0}}})


(def ^:private set-fns
  "clojure.set functions that are one model in `Clj`."
  {'union {:model 'Clj.union :arity #{2}}
   'intersection {:model 'Clj.intersection :arity #{2}}
   'difference {:model 'Clj.difference :arity #{2}}})


(def ^:private string-fns
  "clojure.string functions that are one model in `Clj.Str'`."
  {'trim {:model 'Clj.Str'.trim :arity #{1}}
   'triml {:model 'Clj.Str'.triml :arity #{1}}
   'trimr {:model 'Clj.Str'.trimr :arity #{1}}
   'blank? {:model 'Clj.Str'.blank? :arity #{1}}
   'starts-with? {:model 'Clj.Str'.startsWith? :arity #{2}}
   'ends-with? {:model 'Clj.Str'.endsWith? :arity #{2}}
   'includes? {:model 'Clj.Str'.includes? :arity #{2}}})


(def ^:private without-model
  "Why functions have no model, where their names do not say it."
  {'clojure.core/subs "takes UTF-16 code units, and a half of a character above U+FFFF is no Lean Char"
   'clojure.string/upper-case "depends on the locale"
   'clojure.string/lower-case "depends on the locale"
   'clojure.string/capitalize "depends on the locale"
   'clojure.string/reverse "takes UTF-16 code units, and a half of a character above U+FFFF is no Lean Char"})


(defn- no-model
  [sym form]
  (fail (str sym " has no model in Clj" (when-let [why (without-model sym)] (str ": it " why))) form))


(def ^:private folds
  "Variadic functions folded from the left into a binary model."
  {'+ 'Clj.add '+' 'Clj.add '* 'Clj.mul '*' 'Clj.mul 'max 'Clj.max 'min 'Clj.min})


(def ^:private chains
  "Variadic comparisons: `(< a b c)` is `(< a b)` and `(< b c)`."
  {'< 'Clj.lt '<= 'Clj.le '> 'Clj.gt '>= 'Clj.ge '= 'Clj.eq '== 'Clj.numEq})


(def ^:private values
  "Models of clojure.core functions used as values, beyond `fns`."
  {'- 'Clj.sub '-' 'Clj.sub 'str 'Clj.str 'range 'Clj.range 'not= 'Clj.notEq})


(defn- value-of-core
  "The model of a clojure.core function used as a value."
  [sym form]
  (or (:model (fns sym))
      (folds sym)
      (chains sym)
      (values sym)
      (when (= 'identity sym) (list 'fn ['x] 'x))
      (no-model (symbol "clojure.core" (str sym)) form)))


;; Type hints

(def ^:private primitives
  '#{long double int float short byte char boolean void longs doubles ints floats shorts bytes chars booleans objects})


(defn hint
  "A primitive type hint in `forms`, with which Clojure converts the numbers."
  [forms]
  (some #(let [tag (:tag (meta %))]
           (primitives (cond (symbol? tag) tag (string? tag) (symbol tag) (class? tag) (symbol (.getName ^Class tag)))))
        (tree-seq coll? seq forms)))


;; Context

(def ^:private keywords
  "The words that Lean does not take as names, and the names that the models
  are written with."
  (into #{"_" "none" "some" "true" "false" "default" "id"}
        (str/split (str "abbrev attribute at axiom by calc class coinductive match_expr macro_rules declare_syntax_cat deriving "
                        "do else end example exists export extends finally for forall from fun have haveI if import in "
                        "include inductive infix infixl infixr init_quot initialize inaccessible instance instance_reducible "
                        "let letI macro match meta mut mutual namespace nofun nomatch noncomputable nonrec notation omit opaque open "
                        "partial postfix prefix private protected public rec return run_cmd scoped section "
                        "set_option show show_from sorry structure suffices syntax tactic term termination_by decreasing_by then "
                        "theorem throw try catch universe unless unif_hint unsafe using variable "
                        "where while with elab elab_rules local precedence builtin_initialize unreachable assert dbg_trace repeat break continue "
                        "clj_body clj_case clj_checks clj_else clj_end clj_field clj_fn clj_keyword clj_optional clj_struct "
                        "clj_with Prop Type Sort")
                   #" ")))


(defn- plain-name?
  "Whether the symbol `sym` is a Lean name as it is."
  [sym]
  (let [s (dsl/ident sym)]
    (and (re-matches #"[\p{L}_][\p{L}\p{N}_'!?]*" s)
         (not (contains? keywords s)))))


(defn- unused-name
  "A Lean name that starts with `prefix`, and that neither the function nor the
  scope of `ctx` has."
  [ctx prefix]
  (first (for [i (repeatedly #(swap! (:counter ctx) inc))
               :let [nm (str prefix i)]
               :when (not (or (contains? (:taken ctx) nm) (contains? (:scope ctx) nm)))]
           (symbol nm))))


(defn- fresh!
  "A Clojure symbol for a value that the function does not name."
  [ctx prefix]
  (symbol "leanfran.translate" (str (unused-name ctx prefix))))


(defn- local?
  [ctx sym]
  (contains? (:locals ctx) sym))


(defn- bind-as
  "`ctx` in which the Clojure symbol `sym` is the Lean variable `nm`."
  [ctx sym nm]
  (-> ctx
      (assoc-in [:locals sym] nm)
      (assoc-in [:scope (dsl/ident nm)] sym)))


(defn- bind-as-rest
  "`ctx` in which the Clojure symbol `sym` is the rest arguments in the Lean
  variable `nm`: `nil` when there are none."
  [ctx sym nm]
  (assoc-in ctx [:locals sym] (list 'Clj.Rest.mk nm)))


(defn- generated?
  "Whether `sym` is a symbol that the reader or `gensym` invents anew in each
  process: a macro writes it, or it has a name of theirs."
  [ctx sym]
  (or (re-matches #"G__\d+|.*__\d+(__auto__|#)?" (str sym))
      (and (nil? (namespace sym)) (re-matches #".*\d" (str sym)) (not (contains? (:taken ctx) (dsl/ident sym))))))


(defn- bind
  "`ctx` with the Clojure symbols `xs` bound: each to the Lean variable of its
  name, or to another one when Lean has no such variable or the name stands for
  something else in the scope."
  [ctx xs]
  (reduce (fn [ctx sym]
            (let [nm (symbol (name sym))
                  other (get (:scope ctx) (dsl/ident nm) sym)]
              (bind-as ctx sym (if (and (plain-name? nm) (re-matches #"[\p{Ll}_].*" (str nm)) (not (dsl/special? nm)) (= sym other) (not (generated? ctx sym)))
                                 nm
                                 (unused-name ctx "g_")))))
          ctx
          xs))


(defn- variable
  "The Lean variable of the local `sym`."
  [ctx sym form]
  (let [nm (get (:locals ctx) sym)]
    (if (= ::later nm)
      (fail "a letfn function may call itself and the ones before it" form)
      nm)))


(defn- call
  "The application of the Lean function named `f`, whatever `leanfran.dsl` makes of
  a list with this head."
  [f args]
  (list* (if (and (symbol? f) (dsl/special? f)) (list 'lean (dsl/ident f)) f) args))


(defn- resolve-var
  [ctx sym]
  (when-not (local? ctx sym)
    (let [v (try (ns-resolve (the-ns (:ns ctx)) sym) (catch Exception _ nil))]
      (when (var? v)
        (let [then (get (:vars ctx) sym)]
          (when (and then (not= then (symbol v)))
            (fail (str sym " was " then " when the function was defined, and is " (symbol v) " now") sym)))
        v))))


(defn- core-var?
  [^clojure.lang.Var v]
  (= 'clojure.core (ns-name (.ns v))))


(defn- typed-var?
  [v]
  (contains? (meta v) :lean/sig))


(defn- lean-var?
  "A function that deflean or the CLI generated from Lean."
  [v]
  (contains? (meta v) :lean/name))


(defn- var-is?
  [ctx sym target]
  (when (symbol? sym)
    (when-let [v (resolve-var ctx sym)]
      (= v (resolve target)))))


(declare tr tr-test tr-entries typed-call checked-sig model-ref arity-parts)


(defn- tr-all
  [ctx forms]
  (mapv #(tr ctx %) forms))


(defn- field
  "The Lean name of the keyword `k` of a structure or an enumeration."
  [k]
  (let [nm (symbol (dsl/ident k))]
    (when-not (and (nil? (namespace k))
                   (re-matches #"[\p{L}_][\p{L}\p{N}_'!?]*" (str nm))
                   (= (name k) (types/kebab (str nm))))
      (fail "the keys of structures and the values of enumerations are keywords in kebab-case without a namespace" k))
    nm))


(defn- access
  "The field `k` of the structure `x`, a Lean term."
  [x k]
  (list 'clj_field x (field k)))


(defn- getter
  "A keyword as a function: its lookup on a structure."
  [ctx k]
  (let [x (unused-name ctx "x")]
    (list 'fn [x] (access x k))))


;; Conditions

(defn- condition
  [ctx c]
  (list '= (list 'Clj.truthy (tr-test ctx c)) true))


(defn- lifted
  "A branch whose other branch is `nil`: coerced to `Option`, so that Lean
  settles its type before lifting it."
  [x other]
  (if (and (nil? other) (some? x)) (list 'coe x) x))


(defn- tr-if
  "`(if c t e)`. When `c` is a local, it stands for its non-nil value in `t`."
  [ctx c t e]
  (let [h (unused-name ctx "_h")
        x (when (and (symbol? c) (local? ctx c)) (variable ctx c c))
        x (when (symbol? x) x)
        then (if x
               (list 'let [x (list 'Clj.Unwrap.unwrap x h)] (lifted (tr ctx t) e))
               (lifted (tr ctx t) e))]
    (list 'if h (condition ctx c) then (lifted (tr ctx e) t))))


(defn- tr-cond
  [ctx clauses form]
  (when (odd? (count clauses)) (fail "cond needs test/expression pairs" form))
  (let [[c e & more] clauses]
    (cond
      (nil? c) (fail "cond needs an :else clause, since the model returns a value" form)
      (or (keyword? c) (true? c)) (tr ctx e)
      :else (tr-if ctx c e (cons 'cond more)))))


(defn- tr-or
  "`or` as a value: the first truthy argument, else the last one."
  [ctx [a & more]]
  (if (empty? more)
    (tr ctx a)
    (let [h (unused-name ctx "_h")
          a' (tr-test ctx a)]
      (list 'if h (list '= (list 'Clj.truthy a') true) (list 'Clj.Unwrap.unwrap a' h) (tr-or ctx more)))))


(defn- tr-and
  "`and` as a value: the first falsy argument, else the last one."
  [ctx [a & more]]
  (if (empty? more)
    (tr ctx a)
    (let [a' (tr-test ctx a)]
      (list 'if (list 'Clj.truthy a') (tr-and ctx more) a'))))


;; Bindings

(defn- destructure-pairs
  "Pairs `[name expr]` (Clojure forms) that bind the destructuring form `b`
  to the value of the local `v`."
  [ctx b v form]
  (cond
    (symbol? b) [[b v]]

    (vector? b)
    (let [[items tail] (split-with #(not (#{'& :as} %)) b)
          rest-name (second (drop-while #(not= '& %) b))
          as-name (second (drop-while #(not= :as %) b))]
      (when (some #{'&} tail)
        (when-not rest-name (fail "& needs a name" form)))
      (concat (when as-name [[as-name v]])
              (mapcat (fn [i item]
                        (let [x (if (symbol? item) item (fresh! ctx "d"))]
                          (cons [x (list ::at i v)]
                                (when-not (symbol? item) (destructure-pairs ctx item x form)))))
                      (range) items)
              (when rest-name
                (let [x (if (symbol? rest-name) rest-name (fresh! ctx "d"))]
                  (cons [x (list 'clojure.core/nthnext v (count items))]
                        (when-not (symbol? rest-name) (destructure-pairs ctx rest-name x form)))))))

    (map? b)
    (let [as-name (:as b)
          keyed (concat (for [k (:keys b)] [(symbol (name k)) (keyword (namespace k) (name k))])
                        (for [[k f] b :when (not (keyword? k))] [k f]))]
      (when-let [k (first (remove #{:keys :or :as} (filter keyword? (keys b))))]
        (fail (str "map destructuring takes :keys, :or and :as, not " k) form))
      (concat (when as-name [[as-name v]])
              (mapcat (fn [[x k]]
                        (when-not (keyword? k) (fail "map destructuring takes keyword keys of a structure" form))
                        (let [y (if (symbol? x) x (fresh! ctx "d"))]
                          (cons [y (list ::get v k)] (when-not (symbol? x) (destructure-pairs ctx x y form)))))
                      keyed)))

    :else (fail "cannot destructure" form)))


(defn- tr-bindings
  "Lean `let` pairs and the context after Clojure binding pairs, destructuring
  each binding into plain names."
  [ctx pairs form]
  (loop [pairs pairs ctx ctx acc []]
    (if-let [[b v] (first pairs)]
      (let [x (if (symbol? b) b (fresh! ctx "d"))
            ctx' (bind ctx [x])]
        (recur (if (symbol? b) (rest pairs) (concat (destructure-pairs ctx' b x form) (rest pairs)))
               ctx'
               (conj acc (variable ctx' x form) (tr ctx v))))
      [acc ctx])))


(defn- tr-let
  [ctx [bs body & more] form]
  (when-not (and (vector? bs) (even? (count bs))) (fail "let needs a binding vector" form))
  (when (seq more) (fail "a let body with several forms discards all but the last, which a model cannot express" form))
  (let [[acc ctx'] (tr-bindings ctx (partition 2 bs) form)]
    (if (empty? acc) (tr ctx' body) (list 'let acc (tr ctx' body)))))


(defn- tr-if-some
  "`if-let` checks that the value is truthy and `if-some` that it is not nil;
  on `Option α` both take the `some` branch, and `if-let` also checks the
  element."
  [ctx truthy? [bs t e] form]
  (when-not (and (vector? bs) (= 2 (count bs))) (fail "needs one binding" form))
  (let [[b v] bs
        x (if (symbol? b) b (fresh! ctx "d"))
        ctx' (bind ctx [x])
        x' (variable ctx' x form)
        body (lifted (tr ctx' (if (symbol? b) t (list 'clojure.core/let [b x] t))) e)
        else (lifted (tr ctx e) t)]
    (list 'match-eq (unused-name ctx "_h") (tr ctx v)
          (list 'some x') (if truthy? (list 'if (list 'Clj.truthy x') body else) body)
          'none else)))


(defn- tr-fn
  [ctx [params & body] form]
  (when-not (and (vector? params) (not-any? #{'&} params) (= 1 (count body)))
    (fail "fn needs one arity of fixed parameters and one body form" form))
  (let [xs (mapv #(if (symbol? %) % (fresh! ctx "p")) params)
        destr (mapcat (fn [p x] (when-not (symbol? p) [p x])) params xs)
        body (if (seq destr) (list 'clojure.core/let (vec destr) (first body)) (first body))
        ctx' (dissoc (bind ctx xs) :recur)
        xs' (mapv #(variable ctx' % form) xs)]
    (if (= (count xs') (count (distinct xs')))
      (list 'clj_fn (list 'fn xs' (tr ctx' body)))
      (fail "fn takes parameters with different names" form))))


(defn- tr-case
  [ctx [x & clauses] form]
  (let [default? (odd? (count clauses))
        pairs (partition 2 clauses)
        constants (map first pairs)
        kind (fn [kind-of? nm] (when (every? kind-of? constants) [nm]))
        of (or (kind keyword? nil)
               (kind integer? 'Integer)
               (kind string? 'String)
               (kind char? 'Char)
               (kind boolean? 'Bool)
               (fail "case takes constants of one kind: keywords, integers, strings, characters or booleans" form))
        pattern #(cond (keyword? %) (symbol (str "." (field %)))
                       (or (string? %) (char? %)) (tr ctx %)
                       :else %)]
    (when (empty? pairs) (fail "case takes constants" form))
    (list* 'match (list 'clj_case (if (= [nil] of) (mapv field constants) of) (tr ctx x))
           (concat (mapcat (fn [[p e]] [(pattern p) (tr ctx e)]) pairs)
                   (when default? ['_ (tr ctx (last clauses))])))))


(defn- mentions?
  [x forms]
  (some #{x} (tree-seq coll? seq forms)))


(defn- tr-loop
  "A `leanfran.typed/loop` becomes a local `let rec`; `recur` calls it. The
  loop's value has the type `:ret` of the binding vector's metadata, or the
  function's return type. An initial value may name the variables before it."
  [ctx [bindings & body] form]
  (let [triples (partition 3 bindings)
        vars (mapv first triples)
        _ (when-not (and (every? symbol? vars) (apply distinct? nil vars)) (fail "loop variables are plain, different names" form))
        _ (when-not (= 1 (count body)) (fail "a loop body with several forms discards all but the last, which a model cannot express" form))
        helper (unused-name ctx "loop")
        ctx (assoc-in ctx [:scope (str helper)] ::loop)
        m (meta bindings)
        inner (-> (bind ctx vars)
                  (assoc :recur {:helper helper :arity (count vars)}))
        body' (tr inner (first body))
        values (loop [todo triples ctx ctx acc []]
                 (if-let [[[v _ init] & more] (seq todo)]
                   (let [nm (unused-name ctx "i")]
                     (recur more (bind-as ctx v nm) (conj acc [nm (tr ctx init)])))
                   acc))
        chained? (some (fn [[i [nm _]]] (mentions? nm (map second (drop (inc i) values)))) (map-indexed vector values))
        called (call helper (map (if chained? first second) values))]
    (list 'let-rec (with-meta helper (select-keys m [:termination-by :decreasing-by]))
          (vec (mapcat (fn [[x t _]] [(variable inner x form) t]) triples))
          (or (:ret m) (:ret ctx))
          (list 'clj_body ::names body')
          (if chained? (list 'let (vec (mapcat identity values)) called) called))))


(defn- tr-letfn
  "`leanfran.typed/letfn`: local functions with Lean signatures, as `let rec`
  each, in order."
  [ctx [fns & body] form]
  (let [names (mapv first fns)
        _ (when-not (= 1 (count body)) (fail "a letfn body with several forms discards all but the last, which a model cannot express" form))
        _ (when-not (and (every? symbol? names) (apply distinct? nil names)) (fail "letfn functions have different names" form))
        all (bind (update ctx :scope merge (zipmap (map dsl/ident (filter #(local? ctx %) names)) (repeat ::letfn))) names)
        visible (fn [i] (reduce #(assoc-in %1 [:locals %2] ::later) all (drop i names)))]
    (reduce (fn [acc [i [nm bs ret & fbody]]]
              (when-not (= 1 (count fbody)) (fail "a letfn function takes one body form" form))
              (let [params (take-nth 2 bs)
                    ctx (visible (inc i))
                    helper (variable ctx nm form)
                    inner (-> (bind ctx params) (assoc :recur {:helper helper :arity (count params)}))]
                (when-not (and (every? symbol? params) (apply distinct? nil params)) (fail "letfn parameters are plain, different names" form))
                (list 'let-rec (with-meta helper (select-keys (meta nm) [:termination-by :decreasing-by]))
                      (vec (mapcat (fn [[x t]] [(variable inner x form) t]) (partition 2 bs)))
                      ret
                      (list 'clj_body ::names (tr inner (first fbody)))
                      acc)))
            (tr all (first body))
            (reverse (map-indexed vector fns)))))


(defn- tr-recur
  [ctx args form]
  (let [{:keys [helper arity]} (:recur ctx)]
    (cond
      (nil? (:recur ctx)) (fail "recur outside leanfran.typed/loop, leanfran.typed/letfn, or the function body; fn has no Lean signature to recur with" form)
      (not= arity (count args)) (fail "recur with the wrong number of arguments" form)
      :else (call helper (tr-all ctx args)))))


;; Calls

(defn- tr-arg
  [ctx fn-args i x]
  (if (and (keyword? x) (contains? fn-args i)) (getter ctx x) (tr ctx x)))


(defn- fold
  [f xs]
  (reduce (fn [acc x] (list f acc x)) xs))


(defn- tr-entries
  "A map of the pairs of key and value forms `kvs`, in their order."
  [ctx kvs]
  (list 'Clj.mapOf (mapv (fn [[k v]] (list 'Clj.entry (tr ctx k) (tr ctx v))) kvs)))


(defn- tr-core
  [ctx sym args form]
  (let [n (count args)]
    (cond
      (folds sym) (let [xs (tr-all ctx args)]
                    (case n
                      0 (fail "needs at least one argument" form)
                      1 (if (#{'max 'min} sym) (first xs) (list 'Clj.num (first xs)))
                      (fold (folds sym) xs)))
      (chains sym) (if (< n 2)
                     (fail "needs at least two arguments" form)
                     (let [xs (tr-all ctx args)]
                       (fold '&& (map (fn [[a b]] (list (chains sym) a b)) (partition 2 1 xs)))))
      (#{'- '-'} sym) (case n
                        0 (fail "needs at least one argument" form)
                        1 (list 'Clj.neg (tr ctx (first args)))
                        (fold 'Clj.sub (tr-all ctx args)))
      (= 'not= sym) (if (< n 2)
                      (fail "needs at least two arguments" form)
                      (if (= 2 n) (list* 'Clj.notEq (tr-all ctx args)) (list 'Clj.not (tr-core ctx '= args form))))
      (= 'str sym) (if (zero? n) "" (fold '++ (map #(list 'Clj.str %) (tr-all ctx args))))
      (= '/ sym) (if (and (< 1 n) (every? #(and (double? %) (not (zero? %))) (rest args)))
                   (fold 'Clj.div (tr-all ctx args))
                   (fail "/ takes a number and floating-point literals that are not zero: integers give ratios, and a boxed zero throws" form))
      (and (= 'reduce sym) (= 2 n)) (let [[f coll] args
                                          coll' (tr ctx coll)]
                                      (cond
                                        (var-is? ctx f 'clojure.core/+) (list 'Clj.reduce 'Clj.add 0 coll')
                                        (var-is? ctx f 'clojure.core/*) (list 'Clj.reduce 'Clj.mul 1 coll')
                                        (var-is? ctx f 'clojure.core/str) (list 'Clj.Str'.concatAll coll')
                                        :else (list 'Clj.reduce1 (tr-arg ctx #{0} 0 f) coll')))
      (= 'apply sym) (let [[f coll & more] args]
                       (when (seq more) (fail "apply takes a function and one collection" form))
                       (cond
                         (var-is? ctx f 'clojure.core/+) (list 'Clj.reduce 'Clj.add 0 (tr ctx coll))
                         (var-is? ctx f 'clojure.core/*) (list 'Clj.reduce 'Clj.mul 1 (tr ctx coll))
                         (var-is? ctx f 'clojure.core/str) (list 'Clj.Str'.join1 (tr ctx coll))
                         (var-is? ctx f 'clojure.core/max) (list 'Clj.reduce1 'Clj.max (tr ctx coll))
                         (var-is? ctx f 'clojure.core/min) (list 'Clj.reduce1 'Clj.min (tr ctx coll))
                         :else (fail "apply takes +, *, str, max, or min, whose models fold a collection" form)))
      (= 'identity sym) (if (= 1 n) (tr ctx (first args)) (fail "identity takes one argument" form))
      (= 'comp sym) (let [x (unused-name ctx "x")]
                      (list 'fn [x] (reduce (fn [acc f] (call (tr-arg ctx #{0} 0 f) [acc])) x (reverse args))))
      (= 'partial sym) (let [[f & bound] args
                             x (unused-name ctx "x")]
                         (when (empty? args) (fail "partial takes a function" form))
                         (list 'fn [x] (call (tr-arg ctx #{0} 0 f) (concat (tr-all ctx bound) [x]))))
      (= 'constantly sym) (if (= 1 n)
                            (list 'fn [(unused-name ctx "_x")] (tr ctx (first args)))
                            (fail "constantly takes one argument" form))
      (= 'list sym) (tr-all ctx args)
      (= 'vector sym) (tr ctx (vec args))
      (= 'range sym) (case n
                       1 (list 'Clj.range (tr ctx (first args)))
                       2 (list 'Clj.range2 (tr ctx (first args)) (tr ctx (second args)))
                       (fail "range takes one or two arguments" form))
      (= 'nth sym) (case n
                     2 (list* 'Clj.nth (tr-all ctx args))
                     3 (list* 'Clj.nth3 (tr-all ctx args))
                     (fail "nth takes two or three arguments" form))
      (= 'get sym) (let [[m k] args]
                     (cond
                       (not (#{2 3} n)) (fail "get takes two or three arguments" form)
                       (keyword? k) (access (tr ctx m) k)
                       (= 2 n) (list* 'Clj.get (tr-all ctx args))
                       :else (list* 'Clj.get3 (tr-all ctx args))))
      (= 'fnil sym) (let [[f d] args
                          x (unused-name ctx "x")]
                      (when-not (= 2 n) (fail "fnil takes a function and one default" form))
                      (list 'fn [x] (call (tr-arg ctx #{0} 0 f) [(list 'Option.getD x (tr ctx d))])))
      (= 'assoc sym) (let [[m & kvs] args]
                       (when-not (and (seq kvs) (even? (count kvs))) (fail "assoc takes keys and values" form))
                       (if (every? keyword? (take-nth 2 kvs))
                         (let [m' (into {} (map (fn [[k x]] [(field k) (tr ctx x)]) (partition 2 kvs)))]
                           (list 'with (list 'clj_with (vec (keys m')) (tr ctx m)) m'))
                         (reduce (fn [acc [k x]] (list 'Clj.assoc acc (tr ctx k) (tr ctx x))) (tr ctx m) (partition 2 kvs))))
      (= 'update sym) (let [[m k f & more] args
                            _ (when (< n 3) (fail "update takes a map, a key and a function" form))
                            m' (tr ctx m)
                            f' (if (keyword? f) (getter ctx f) (tr ctx f))]
                        (if (keyword? k)
                          (list 'with (list 'clj_with [(field k)] m') {(field k) (call f' (cons (access m' k) (tr-all ctx more)))})
                          (let [x (unused-name ctx "x")]
                            (list 'Clj.update m' (tr ctx k)
                                  (if (seq more) (list 'fn [x] (call f' (cons x (tr-all ctx more)))) f')))))
      (= 'dissoc sym) (reduce (fn [acc k] (list 'Clj.dissoc acc (tr ctx k))) (tr ctx (first args)) (rest args))
      (= 'disj sym) (reduce (fn [acc k] (list 'Clj.disj acc (tr ctx k))) (tr ctx (first args)) (rest args))
      (= 'merge sym) (if (empty? args) (fail "merge needs a map" form) (fold 'Clj.merge (tr-all ctx args)))
      (= 'hash-map sym) (cond
                          (odd? n) (fail "hash-map takes keys and values" form)
                          (zero? n) 'Clj.Map.empty
                          (every? keyword? (take-nth 2 args)) (tr ctx (apply hash-map args))
                          :else (tr-entries ctx (partition 2 args)))
      (= 'hash-set sym) (list 'Clj.setOf (tr-all ctx args))
      (#{'keys 'vals} sym) (fail (str sym " lists a hash map in hash order, which a model cannot state; use get, contains?, or count") form)

      (fns sym) (let [{:keys [model arity fn-args]} (fns sym)]
                  (if (contains? arity n)
                    (list* model (map-indexed (fn [i x] (tr-arg ctx (or fn-args #{}) i x)) args))
                    (fail (str "the model of " sym " takes " (str/join " or " (sort arity)) " arguments") form)))
      :else (no-model (symbol "clojure.core" (str sym)) form))))


(defn- string-var?
  [^clojure.lang.Var v]
  (= 'clojure.string (ns-name (.ns v))))


(defn- set-var?
  [^clojure.lang.Var v]
  (= 'clojure.set (ns-name (.ns v))))


(defn- plain-regex
  "The string a regular expression literal matches, when it has no
  metacharacters and is not empty."
  [x form]
  (let [s (str x)]
    (if (and (instance? java.util.regex.Pattern x)
             (zero? (.flags ^java.util.regex.Pattern x))
             (not (re-find #"[\\.\[\]{}()*+?^$|]" s))
             (not= "" s))
      s
      (fail "split takes a regular expression literal of plain characters" form))))


(defn- tr-string
  [ctx sym args form]
  (let [n (count args)]
    (cond
      (= 'join sym) (case n
                      1 (list 'Clj.Str'.join1 (tr ctx (first args)))
                      2 (list 'Clj.Str'.join (tr ctx (first args)) (tr ctx (second args)))
                      (fail "join takes one or two arguments" form))
      (= 'split sym) (if (= 2 n)
                       (list 'Clj.Str'.split (tr ctx (first args)) (tr ctx (plain-regex (second args) form)))
                       (fail "split takes a string and a regular expression" form))
      (= 'replace sym) (if (and (= 3 n) (string? (second args)) (not= "" (second args)))
                         (list* 'Clj.Str'.replace (tr-all ctx args))
                         (fail "replace takes a string, a string literal that is not empty, and a string" form))
      (string-fns sym) (let [{:keys [model arity]} (string-fns sym)]
                         (if (contains? arity n)
                           (list* model (tr-all ctx args))
                           (fail (str "the model of clojure.string/" sym " takes " (str/join " or " (sort arity)) " arguments") form)))
      :else (no-model (symbol "clojure.string" (str sym)) form))))


(defn- lean-ref
  "The function of the var `v` that generated code defines, which is called with
  `n` arguments, or is a value when `n` is nil."
  [ctx v n form]
  (let [arities (map count (:arglists (meta v)))
        nm (symbol (str "_root_." (:lean/name (meta v))))]
    (when-not (if n (some #{n} arities) (and (= 1 (count arities)) (pos? (first arities))))
      (fail (if n (str "the function from Lean takes " (str/join " or " arities) " arguments") "a value of a block is a function without parameters in Clojure")
            form))
    (swap! (:modules ctx) conj (:lean/module (meta v)))
    (swap! (:names ctx) conj nm)
    (if n nm (list 'lean (str "@" (dsl/ident nm))))))


(defn- function-form?
  "Whether the value of the form `x` is a function that the translation writes as
  such: a call of what another call returns is none of it."
  [ctx x]
  (and (seq? x)
       (some #(var-is? ctx (first x) %)
             '[clojure.core/fn clojure.core/comp clojure.core/partial clojure.core/constantly clojure.core/fnil])))


(defn- tr-call
  [ctx [head & args :as form]]
  (let [v (when (symbol? head) (resolve-var ctx head))]
    (cond
      (keyword? head) (if (#{1 2} (count args))
                        (access (tr ctx (first args)) head)
                        (fail "a keyword takes a map and an optional default" form))
      (and (symbol? head) (special-symbol? head)) (fail "cannot translate the call" form)
      (and v (typed-var? v)) (typed-call ctx v args form)
      (and v (lean-var? v)) (call (lean-ref ctx v (count args) form) (tr-all ctx args))
      (and v (string-var? v)) (tr-string ctx (.sym ^clojure.lang.Var v) args form)
      (and v (set-var? v)) (let [{:keys [model]} (set-fns (.sym ^clojure.lang.Var v))]
                             (cond
                               (nil? model) (fail (str "clojure.set/" (.sym ^clojure.lang.Var v) " has no model in Clj") form)
                               (empty? args) (fail "needs at least one argument" form)
                               :else (fold model (tr-all ctx args))))
      (and v (core-var? v)) (tr-core ctx (.sym ^clojure.lang.Var v) args form)
      v (fail (str head " is not a leanfran.typed/defn function, a function from Lean, or modelled in Clj") form)
      (local? ctx head) (call (variable ctx head form) (tr-all ctx args))
      (function-form? ctx head) (call (tr ctx head) (tr-all ctx args))
      :else (fail "cannot translate the call" form))))


(defn- macro-var?
  [ctx sym]
  (when (symbol? sym)
    (when-let [v (resolve-var ctx sym)]
      (:macro (meta v)))))


(defn- same-form?
  "Whether the forms `a` and `b` are the same up to the numbers of the symbols that
  the reader or `gensym` invents."
  [a b]
  (let [parts (fn [form] (remove coll? (tree-seq coll? seq form)))
        shape (fn [form] (walk/postwalk #(if (symbol? %) (str/replace (str %) #"\d+" "0") %) form))]
    (and (= (shape a) (shape b))
         (= (count (distinct (map vector (parts a) (parts b)))) (count (distinct (parts a))) (count (distinct (parts b)))))))


(defn- expanded
  "The expansion of the macro call `form`. A macro that reads the locals of the
  compiler from `&env` gives another one to the compiler."
  [ctx [head & args :as form]]
  (let [head-var (resolve-var ctx head)
        expand #(binding [*ns* (the-ns (:ns ctx))]
                  (apply @head-var form % args))
        form' (expand nil)]
    (when-let [tag (hint form')] (fail (str "the type hint ^" tag " converts numbers") form))
    (when-not (or (core-var? head-var)
                  (same-form? form' (try (expand (zipmap (remove namespace (keys (:locals ctx))) (repeat nil)))
                                         (catch Exception _ ::failed))))
      (fail "the macro depends on the locals of the compiler" form))
    form'))


(defn- quoted
  [x form]
  (cond
    (or (number? x) (string? x) (char? x) (boolean? x) (keyword? x) (nil? x)) x
    (seq? x) (apply list 'clojure.core/list (map #(quoted % form) x))
    (vector? x) (apply list 'clojure.core/vector (map #(quoted % form) x))
    :else (fail "quoted data takes numbers, strings, characters, booleans, keywords, lists, and vectors" form)))


(defn- tr-internal
  [ctx [head & args :as form]]
  (case head
    ::at (let [[i v] args] (list 'Clj.elem i (tr ctx v)))
    ::get (let [[v k] args] (access (tr ctx v) k))
    (fail "internal form" form)))


(defn- tr-seq
  [ctx [head & args :as form]]
  (let [is? #(var-is? ctx head %)]
    (cond
      (#{::at ::get} head) (tr-internal ctx form)
      (= 'if head) (case (count args)
                     3 (apply tr-if ctx args)
                     2 (tr-if ctx (first args) (second args) nil)
                     (fail "if takes two or three forms" form))
      (= 'do head) (if (= 1 (count args))
                     (tr ctx (first args))
                     (fail "do with several forms runs the others for their effects, which a model cannot express" form))
      (= 'recur head) (tr-recur ctx args form)
      (= 'quote head) (tr ctx (quoted (first args) form))
      (is? 'clojure.core/when) (if (= 2 (count args))
                                 (tr-if ctx (first args) (second args) nil)
                                 (fail "when with several body forms discards all but the last, which a model cannot express" form))
      (is? 'clojure.core/when-not) (if (= 2 (count args))
                                     (tr-if ctx (list 'clojure.core/not (first args)) (second args) nil)
                                     (fail "when-not with several body forms" form))
      (is? 'clojure.core/if-not) (tr-if ctx (list 'clojure.core/not (first args)) (second args) (nth args 2 nil))
      (is? 'clojure.core/cond) (tr-cond ctx args form)
      (is? 'clojure.core/if-let) (tr-if-some ctx true [(first args) (second args) (nth args 2 nil)] form)
      (is? 'clojure.core/if-some) (tr-if-some ctx false [(first args) (second args) (nth args 2 nil)] form)
      (some is? '[clojure.core/when-let clojure.core/when-some])
      (if (= 2 (count args))
        (tr-if-some ctx (is? 'clojure.core/when-let) [(first args) (second args) nil] form)
        (fail (str head " with several body forms discards all but the last, which a model cannot express") form))
      (is? 'clojure.core/and) (if (empty? args) true (tr-and ctx args))
      (is? 'clojure.core/or) (if (empty? args) 'none (tr-or ctx args))
      (is? 'clojure.core/let) (tr-let ctx args form)
      (is? 'clojure.core/fn) (tr-fn ctx args form)
      (is? 'clojure.core/case) (tr-case ctx args form)
      (is? 'leanfran.typed/loop) (tr-loop ctx args form)
      (is? 'leanfran.typed/letfn) (tr-letfn ctx args form)
      (is? 'clojure.core/loop) (fail "use leanfran.typed/loop, whose bindings carry Lean types" form)
      (is? 'clojure.core/letfn) (fail "use leanfran.typed/letfn, whose functions carry Lean signatures" form)
      (is? 'clojure.core/doto) (fail "doto runs forms for their effects, which a model cannot express" form)
      (macro-var? ctx head) (tr ctx (expanded ctx form))
      :else (tr-call ctx form))))


(defn- tr-test
  "A form in the position of a condition: `and` and `or` give `Bool`."
  [ctx x]
  (if (and (seq? x) (symbol? (first x)))
    (let [is? #(var-is? ctx (first x) %)
          args (rest x)]
      (cond
        (is? 'clojure.core/and) (if (empty? args) true (fold '&& (map #(list 'Clj.truthy (tr-test ctx %)) args)))
        (is? 'clojure.core/or) (if (empty? args) false (fold '|| (map #(list 'Clj.truthy (tr-test ctx %)) args)))
        :else (tr ctx x)))
    (tr ctx x)))


(defn- literal?
  [x]
  (or (number? x) (string? x) (char? x) (boolean? x) (keyword? x) (and (vector? x) (every? literal? x))))


(defn- tr
  [ctx x]
  (cond
    (nil? x) 'none
    (seq? x) (if (empty? x) [] (tr-seq ctx x))
    (keyword? x) (list 'clj_keyword (field x))
    (symbol? x) (if (local? ctx x)
                  (variable ctx x x)
                  (let [v (resolve-var ctx x)]
                    (cond
                      (nil? v) (fail "unresolved symbol" x)
                      (typed-var? v) (let [{:keys [arities] :as sig} (checked-sig (:root ctx) v x)
                                           a (first arities)]
                                       (when (or (next arities) (:rest (arity-parts a)) (empty? (:params (arity-parts a))))
                                         (fail "a function as a value has one arity, of fixed parameters" x))
                                       (swap! (:deps ctx) conj v)
                                       (model-ref ctx sig a))
                      (lean-var? v) (lean-ref ctx v nil x)
                      (string-var? v) (or (:model (string-fns (.sym ^clojure.lang.Var v)))
                                          (no-model (symbol "clojure.string" (str (.sym ^clojure.lang.Var v))) x))
                      (core-var? v) (value-of-core (.sym ^clojure.lang.Var v) x)
                      :else (fail (str x " is not a leanfran.typed/defn function, a function from Lean, or modelled in Clj") x))))
    (or (string? x) (char? x)) (if (dsl/unicode? x)
                                 x
                                 (fail "half of a character above U+FFFF has no Lean value" x))
    (or (boolean? x) (integer? x)) x
    (double? x) (if (Double/isFinite x) x (fail "a model takes finite floating-point literals" x))
    (map? x) (cond
               (empty? x) 'Clj.Map.empty
               (every? keyword? (keys x)) (let [m (into {} (map (fn [[k v]] [(field k) (tr ctx v)]) x))]
                                            (list 'clj_struct (vec (keys m)) m))
               (or (= 1 (count x)) (every? literal? (keys x))) (tr-entries ctx x)
               :else (fail "a map literal with equal keys throws; use hash-map" x))
    (set? x) (if (or (= 1 (count x)) (every? literal? x))
               (list 'Clj.setOf (tr-all ctx (vec x)))
               (fail "a set literal with equal elements throws; use hash-set" x))
    (vector? x) (case (count x)
                  0 (list 'array)
                  2 (list* 'Clj.vec2 (tr-all ctx x))
                  (list* 'array (tr-all ctx x)))
    :else (fail "outside the translated subset" x)))


;; Models

(defn- arity-parts
  [a]
  (types/binder-parts (:binders a)))


(defn arity-name
  "Lean name of the model of the arity `a` of a translated function."
  [{:keys [name arities]} a]
  (if (= 1 (count arities))
    name
    (let [{:keys [params rest]} (arity-parts a)]
      (symbol (str name ".arity" (count params) (when rest "v"))))))


(defn- model-ref
  "The model of the arity `a` of `sig` in a model of the namespace of `ctx`."
  [ctx sig a]
  (let [nm (arity-name sig a)]
    (swap! (:names ctx) conj (symbol (str "_root_." (lean-namespace (:root ctx) (:ns sig)) "." nm)))
    (if (= (:ns sig) (:ns ctx))
      nm
      (symbol (str (lean-namespace (:root ctx) (:ns sig)) "." nm)))))


(defn- checked-sig
  "The signature of the `leanfran.typed/defn` function `v`, whose Clojure function
  is the one that its form defines in a model that stands for it, below `root`."
  [root v form]
  (let [{:keys [ns name hint unchecked-math] :as sig} (:lean/sig (meta v))
        m (meta v)
        problem (cond
                  hint (str "the type hint ^" hint " converts numbers")
                  unchecked-math "*unchecked-math* makes Long arithmetic wrap"
                  (:dynamic m) "a dynamic var can be bound to another function"
                  (:inline m) ":inline replaces the calls of the function"
                  (not (plain-name? name)) "its name is no name in Lean"
                  (and (= "LeanCljModel" root)
                       (not= (.getName (class (deref v))) (str (munge ns) "$" (munge name))))
                  "its var holds another function")]
    (when problem (fail (str v ": " problem) form))
    sig))


(defn- pick-arity
  "The arity of `sig` that a call with `n` arguments takes: a fixed one, else
  the one with rest arguments."
  [sig n form]
  (let [fits (fn [a]
               (let [{:keys [params rest]} (arity-parts a)]
                 (if rest (>= n (count params)) (= n (count params)))))]
    (or (first (filter #(and (fits %) (not (:rest (arity-parts %)))) (:arities sig)))
        (first (filter fits (:arities sig)))
        (fail (str (:name sig) " has no arity for " n " arguments") form))))


(defn- typed-call
  [ctx v args form]
  (swap! (:deps ctx) conj v)
  (let [sig (checked-sig (:root ctx) v form)
        a (pick-arity sig (count args) form)
        {:keys [params rest]} (arity-parts a)
        [fixed more] (split-at (count params) args)]
    (call (model-ref ctx sig a)
          (concat (tr-all ctx fixed) (when rest [(tr-all ctx more)])))))


(defn spec
  "The function from Lean that the symbol `s` of a verification mark of the
  function with the signature `sig` names: its `:var`, `:name` and `:module`."
  [{:keys [ns]} s]
  (let [resolved #(try (ns-resolve (the-ns ns) s) (catch ClassNotFoundException _ nil))
        v (or (resolved)
              (when-let [q (some-> (namespace s) symbol)]
                (try (require q) (catch java.io.FileNotFoundException _ nil))
                (resolved)))]
    (if (and (var? v) (lean-var? v))
      {:var v :name (:lean/name (meta v)) :module (:lean/module (meta v))}
      (throw (ex-info (str s " is not a function of a deflean block") {::message (str s " is not a function of a deflean block")})))))


(defn marks-problem
  "Why the verification marks of the function with the signature `sig` state no
  obligations, or nil."
  [{:keys [marks arities]}]
  (when marks
    (let [{:keys [params rest type-params]} (types/binder-parts (:binders (first arities)))]
      (cond
        (:problem marks) (:problem marks)
        (next arities) "a function with verification marks has one arity"
        (seq type-params) "a function with verification marks has no type parameters"
        (and (marks/inline marks)
             (some #{'%} (take-nth 2 (destructure (vec (mapcat (fn [[p _]] [p nil]) (cond-> params rest (conj rest))))))))
        "an inline :ensures reserves % for the result"))))


(defn- root
  [name]
  (list 'lean (str "_root_." name)))


(defn obligations
  "The `leanfran.dsl` commands of the obligations of the marks of the function
  with the signature `sig`: one `abbrev` for each label."
  [{:keys [ns name arities] :as sig}]
  (let [{:keys [refines requires ensures]} (:marks sig)
        {:keys [binders ret]} (first arities)
        {:keys [params rest]} (types/binder-parts binders)
        pairs (cond-> params rest (conj rest))
        named (frequencies (map first pairs))
        xs (vec (map-indexed (fn [i [p _]]
                               (if (and (symbol? p) (not= '_ p) (= 1 (named p))) p (symbol (str "arg" (inc i)))))
                             pairs))
        apply-to (fn [f args] (if (seq args) (list* f args) f))
        spec-of #(root (:name (spec sig %)))
        call (apply-to (root (str (lean-namespace "LeanCljModel" ns) "." (dsl/ident name))) xs)
        obligation (fn [label prop]
                     (let [prop (if requires (list '-> (list '= (apply-to (spec-of requires) xs) 'true) prop) prop)]
                       (list 'abbrev (symbol (str name ".obligation." label)) [] 'Prop
                             (if (seq xs) (list 'forall (vec (mapcat (fn [x [_ t]] [x t]) xs pairs)) prop) prop))))]
    (concat
      (when refines
        [(obligation "refines" (list '= call (list 'the ret (apply-to (spec-of refines) xs))))])
      (for [[label s] ensures
            :let [predicate (if (seq? s)
                              (root (str (lean-namespace "LeanCljModel" ns) "." (dsl/ident (marks/inline-name name label))))
                              (spec-of s))]]
        (obligation label (list '= (apply-to predicate (conj xs call)) 'true))))))


(defn extern-name
  "The extern of the Clojure function with the signature `sig`, which applies it
  to its last argument when `variadic?`."
  [{:keys [ns name]} variadic?]
  (str (if variadic? "clj&:" "clj:") ns "/" name))


(defn model-root
  "The root of the Lean names of the models, with `extern?` of those that
  compiled Lean replaces by the Clojure functions."
  [extern?]
  (if extern? "LeanCljModel" "LeanCljCheck"))


(defn- type-binders
  "The binders of the type variables `type-params` of a polymorphic function, with
  the instances of `Clj` that the models take: a Clojure test of an `α` value uses
  the truthiness of the type the caller instantiates `α` with, whose values are not
  `nil`, and whose `BEq` is Clojure's `=`."
  [type-params]
  (concat type-params
          (for [[kind tv] type-params :when (= 'implicit kind), c '[Clj.Truthy Clj.NonNil]] (list 'inst (list c tv)))
          (for [[kind c] type-params :when (and (= 'inst kind) (seq? c) (= 'BEq (first c)))] (list 'inst (list 'Clj.Same (second c))))))


(defn- model-command
  [ctx model pairs rest type-params body attributes recursive?]
  (let [ctx (assoc ctx :name model :names (atom #{}) :counter (atom 0)
                   :taken (into #{} (comp (filter symbol?) (map dsl/ident)) (tree-seq coll? seq [body pairs]))
                   :recur (when recursive? {:helper model :arity (count pairs)}))
        xs (mapv (fn [[p _]] (if (symbol? p) p (fresh! ctx "arg"))) pairs)
        destr (mapcat (fn [[p _] x] (when-not (symbol? p) [p x])) pairs xs)
        ctx' (bind ctx xs)
        xs' (mapv #(variable ctx' % xs) xs)
        _ (when-not (= (count xs') (count (distinct xs'))) (fail "parameters have different names" (mapv first pairs)))
        ctx' (if rest (bind-as-rest ctx' (first rest) (variable ctx' (first rest) xs)) ctx')
        body (if (seq destr) (list 'clojure.core/let (vec destr) body) body)
        body' (list 'clj_body ::names (doto (tr ctx' body) (->> (tree-seq coll? seq) dorun)))]
    (list 'def (with-meta model attributes)
          (vec (concat (type-binders type-params) (mapcat (fn [x [_ t]] [x t]) xs' pairs)))
          (:ret ctx)
          (walk/postwalk #(if (= ::names %) (vec (sort-by str @(:names ctx))) %) body'))))


(defn- model-of
  "The models of the arities of the function `v`: their commands, the
  translated functions they call, and the Lean modules of the functions from
  Lean they call. A polymorphic arity has no `@[extern]`: its type arguments
  have no Clojure value to pass."
  [v extern?]
  (let [{:keys [arities marks] :as sig} (:lean/sig (meta v))
        deps (atom #{})
        modules (atom #{})
        functions (for [[nm x] (ns-interns (the-ns (:ns sig))) :when (typed-var? x)] (dsl/ident nm))
        ctx {:ns (:ns sig) :root (model-root extern?) :vars (:vars sig)
             :locals {} :scope (zipmap functions (repeat ::function)) :deps deps :modules modules}]
    (binding [*where* (select-keys sig [:file :line :ns :name])]
      (checked-sig (model-root extern?) v (:name sig))
      (let [commands (vec (for [{:keys [ret body] :as a} arities
                                :let [{:keys [params rest type-params]} (arity-parts a)
                                      pairs (cond-> params rest (conj rest))
                                      m (cond-> (select-keys sig [:termination-by :decreasing-by])
                                          (and extern? (empty? type-params)) (assoc :attrs [(str "clj_extern \"" (extern-name sig rest) "\"")]))]]
                            (model-command (assoc ctx :ret ret) (arity-name sig a) pairs rest type-params body m true)))
            predicate (when-let [[label body] (when-not (marks-problem sig) (marks/inline marks))]
                        (let [{:keys [params rest]} (arity-parts (first arities))
                              pairs (cond-> params rest (conj rest) true (conj ['% (:ret (first arities))]))]
                          (model-command (assoc ctx :ret 'Bool) (marks/inline-name (:name sig) label) pairs rest nil body nil false)))]
        {:commands commands :predicate predicate :deps (disj @deps v) :modules @modules}))))


(defn- sccs
  "Strongly connected components of `graph` (node → successors), callees
  first."
  [nodes graph]
  (let [index (atom 0) stack (atom []) on (atom #{}) idx (atom {}) low (atom {}) out (atom [])]
    (letfn [(visit
              [v]
              (swap! idx assoc v @index)
              (swap! low assoc v @index)
              (swap! index inc)
              (swap! stack conj v)
              (swap! on conj v)
              (doseq [w (graph v)]
                (cond
                  (not (contains? @idx w)) (do (visit w) (swap! low update v min (@low w)))
                  (@on w) (swap! low update v min (@idx w))))
              (when (= (@low v) (@idx v))
                (loop [c []]
                  (let [w (peek @stack)]
                    (swap! stack pop)
                    (swap! on disj w)
                    (if (= w v) (swap! out conj (conj c w)) (recur (conj c w)))))))]
      (doseq [v nodes :when (not (contains? @idx v))] (visit v)))
    @out))


(defn- found-models
  "The models of the vars `vs` and of the functions they call, by var."
  [vs extern?]
  (loop [todo (vec vs) found {}]
    (if-let [v (first todo)]
      (cond
        (contains? found v) (recur (subvec todo 1) found)
        (not (typed-var? v)) (throw (ex-info (str "leanfran.translate: " v " is not defined with leanfran.typed/defn")
                                             {:var v ::message (str v " is not defined with leanfran.typed/defn")}))
        :else (let [m (model-of v extern?)]
                (recur (into (subvec todo 1) (sort-by str (:deps m))) (assoc found v m))))
      found)))


(defn components
  "The Lean models of the `leanfran.typed/defn` vars `vs` and of the functions
  they call, one map for each set of mutually recursive functions, callees
  first: `:vars`, `:ns`, their Clojure namespace, `:commands`, their
  `leanfran.dsl` commands, `:deps`, the other functions they call, `:calls`,
  the functions that each of them calls, and `:modules`, the Lean modules of the functions from Lean they call. With
  `extern?`, each model is `@[extern]` to its Clojure var, so that compiled
  Lean calls the Clojure function."
  [vs extern?]
  (let [found (found-models vs extern?)]
    (vec (for [c (sccs (sort-by str (keys found)) #(sort-by str (:deps (found %))))
               :let [vars (vec (sort-by str c))
                     namespaces (distinct (map #(:ns (:lean/sig (meta %))) vars))
                     commands (vec (mapcat #(:commands (found %)) vars))
                     predicates (keep #(:predicate (found %)) vars)]]
           (do
             (when (next namespaces)
               (throw (ex-info (str "leanfran.translate: functions of two namespaces call each other: " (str/join ", " vars))
                               {:vars vars ::message (str "functions of two namespaces call each other: " (str/join ", " vars))})))
             {:vars vars
              :ns (first namespaces)
              :commands (into (if (= 1 (count commands)) commands [(list* 'mutual commands)]) predicates)
              :deps (reduce disj (into #{} (mapcat #(:deps (found %))) vars) vars)
              :calls (into {} (map (juxt identity #(:deps (found %)))) vars)
              :modules (into (sorted-set) (mapcat #(:modules (found %))) vars)})))))


(defn source
  "The Lean source of the models of `components`."
  [components]
  (str/join "\n\n"
            (for [group (partition-by :ns components)]
              (dsl/render (mapcat :commands group)))))


(defn clojure-command?
  "Whether `x` is the deflean command `(clojure f ...)`."
  [x]
  (and (seq? x) (= 'clojure (first x))))


(defn named
  "The symbols of the commands `(clojure f ...)` of the body of a block."
  [body]
  (distinct (mapcat rest (filter clojure-command? body))))
