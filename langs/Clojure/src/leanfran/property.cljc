(ns leanfran.property
  "The random test of a `leanfran.typed/defn` function against the Lean
  specifications of its marks, which `leanfran.typed/check` runs."
  (:require
    [clojure.string :as str]
    [clojure.test.check.generators :as gen]
    [clojure.test.check.random :as random]
    [clojure.test.check.rose-tree :as rose]
    [leanfran.core :as core]
    #?(:clj [leanfran.marks :as marks])
    [leanfran.runtime :as runtime]
    #?(:clj [leanfran.translate :as translate])
    [leanfran.types :as types]))


#?(:clj (set! *warn-on-reflection* true))


(defn env
  "The environment variable `name`."
  ^String [name]
  #?(:clj (System/getenv name) :cljs (when (exists? js/process) (aget js/process "env" name))))


(defn setting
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


(defn runs
  "The number of inputs, given the option `:num-tests`."
  [value]
  (setting value :num-tests "LEANFRAN_RUNS" 200 1 2147483647))


(defn seed
  "The seed, given the option `:seed`."
  [value]
  (setting value :seed "LEANFRAN_SEED" 1 0 #?(:clj Long/MAX_VALUE :cljs js/Number.MAX_SAFE_INTEGER)))


(defn shown-input
  "The line of a failure with the values `args` of the parameters `params`."
  [params args]
  (str "  input: " (str/join ", " (map (fn [p a] (str (pr-str p) "=" (pr-str a))) params args))))


(defn sizes
  "The sizes of the inputs that test.check generates."
  [max-size]
  (cycle (range 0 max-size)))


;; Calls

(def ^:private shrink-calls
  "How often shrinking calls the function at most."
  1000)


(defn- attempt
  "`[:value x]` for the result `x` of `(f)`, or `[:failed e]`."
  [f]
  (try
    [:value (f)]
    #?@(:clj [(catch Exception e [:failed e])
              (catch AssertionError e [:failed e])
              (catch StackOverflowError e [:failed e])]
        :cljs [(catch :default e [:failed e])])))


(defn- call-spec
  "The result of the specification `spec` as `attempt` returns it, where a Lean
  panic fails."
  [{:keys [var pred]} args]
  (attempt #(binding [runtime/*raise-panics* true]
              (let [value (apply (or pred (core/lean-function var)) args)]
                (if pred (true? value) value)))))


(defn- shown-error
  [e]
  (if (::runtime/panic (ex-data e))
    (str "panic: " (ex-message e))
    (str e)))


(defn- spec-failed
  [label e]
  {:label label :problem "the spec failed" :detail (str "error: " (shown-error e))
   :kind [label :spec]})


(defn- compared
  "The failure of the result `[state actual]` of the function at `args`, or nil."
  [{:keys [refines ensures valid?]} args [state actual]]
  (let [failed? (= :failed state)
        shown (if failed? (str "failed: " (shown-error actual)) (pr-str actual))
        shape (if failed? :failed :value)
        valid? (and (not failed?) (valid? actual))
        refined (when refines
                  (let [[state expected] (call-spec refines args)]
                    (cond
                      (= :failed state) (spec-failed "refines" expected)
                      (not (and valid? (types/same? expected actual)))
                      {:label "refines" :problem "mismatch" :detail (str "expected: " (pr-str expected) ", got: " shown)
                       :expected expected :kind ["refines" shape]})))]
    (or refined
        (some (fn [[label {:keys [name] :as spec}]]
                (let [[state holds?] (when valid? (call-spec spec (concat args [actual])))]
                  (cond
                    (= :failed state) (spec-failed label holds?)
                    (not holds?) {:label label :problem (str name " does not hold") :detail (str "result: " shown)
                                  :kind [label shape]})))
              ensures)
        (when (and (nil? refines) (empty? ensures) failed?)
          {:label nil :problem "the function failed" :detail (str "error: " (shown-error actual)) :kind [nil :failed]}))))


(defn- judge
  "What the function does at `args`: `:rejected`, `[:accepted actual]` with its
  result, or its failure."
  [{:keys [call requires] :as test} args]
  (let [[state accepted?] (if requires (call-spec requires args) [:value true])]
    (cond
      (= :failed state) (assoc (spec-failed "requires" accepted?) :args args)
      (not accepted?) :rejected
      :else (let [[_ actual :as result] (attempt #(let [x (call args) _ #?(:clj (hash x) :cljs nil)] x))]
              (if-let [failure (compared test args result)]
                (assoc failure :args args :actual actual)
                [:accepted actual])))))


;; Predicates that some input reaches

(defn zero-counts
  "The count 0 by label of the predicates of `:sometimes`."
  [sometimes]
  (into {} (for [[label] sometimes] [label 0])))


(defn- label-text
  [label]
  (if (ident? label) (name label) (str label)))


(defn reach
  "Adds the predicates of `:sometimes` that hold for the arguments `args` and the
  result `actual` to the counts `reached`: `[reached failure]`, where `failure`
  is that of the first predicate that throws, or nil."
  [sometimes reached args actual]
  (reduce (fn [[reached] [label pred]]
            (let [[state x] (attempt #(binding [runtime/*raise-panics* true]
                                        (apply pred (conj (vec args) actual))))]
              (if (= :failed state)
                (reduced [reached {:label (label-text label) :problem "the sometimes predicate failed"
                                   :detail (str "error: " (shown-error x)) :args args :actual actual}])
                [(cond-> reached x (update label inc)) nil])))
          [reached nil]
          sometimes))


(defn reached-result
  "The passing `result` of the test `id` on `compared` inputs with the counts
  `reached` of `:sometimes`, or its failure when no input reaches a predicate."
  [result id sometimes reached compared]
  (let [labels (vec (for [[label] sometimes :when (zero? (get reached label))] label))]
    (cond
      (empty? sometimes) result
      (empty? labels) (assoc result :reached reached)
      :else (assoc result
                   :pass? false :verdict :unknown :reason :unreached-sometimes :unreached labels :reached reached
                   :message (str id " [" (label-text (first labels)) "]: sometimes predicate was not reached in "
                                 compared " inputs (seed " (:seed result) ")")))))


;; Inputs

(defn- tree
  "The value `x` of the Lean type `t` with the smaller values that shrinking
  tries: `{:value x :smaller trees}`."
  [t x]
  {:value x :smaller (map #(tree t %) (types/smaller t x))})


(defn- rose-tree
  [r]
  {:value (rose/root r) :smaller (map rose-tree (rose/children r))})


(defn- input
  "The trees of the arguments that `generators` make from `rng` at `size`, given
  the types of the parameters, or nil for those whose generators the caller
  gives. Some arguments are equal to the one before of their type."
  [generators ts rng size]
  (reduce (fn [trees [g t r]]
            (let [[chance r] (random/split r)
                  before (when t (last (keep (fn [[u x]] (when (= t u) x)) (map vector ts trees))))
                  generated (gen/call-gen g r size)]
              (conj trees (cond
                            (and before (< (random/rand-double chance) 0.125)) before
                            t (tree t (rose/root generated))
                            :else (rose-tree generated)))))
          []
          (map vector generators ts (random/split-n rng (count generators)))))


(defn- shrink
  "The smallest failure found like `failure`, at the trees of arguments
  `trees`: each step takes the first smaller input with the same label and kind."
  [judge trees failure]
  (loop [trees trees failure failure calls shrink-calls]
    (let [candidates (for [i (range (count trees)) smaller (:smaller (trees i))] (assoc trees i smaller))
          [calls found] (loop [candidates candidates calls calls]
                          (if (or (zero? calls) (empty? candidates))
                            [calls nil]
                            (let [trees (first candidates)
                                  result (judge (mapv :value trees))]
                              (if (and (map? result) (= (:kind failure) (:kind result)))
                                [(dec calls) [trees result]]
                                (recur (rest candidates) (if (= :rejected result) calls (dec calls)))))))]
      (if-let [[trees failure] found]
        (recur trees failure calls)
        failure))))


;; Functions

(defn- fail
  [id text]
  (throw (ex-info (str "leanfran: " id ": " text) {:function id})))


#?(:clj (defn- spec
          "The specification that the symbol `s` of a mark names: its var and its name
  in its block. Loads the namespaces of the blocks that it uses, which stop when
  one is out of date."
          [id sig s]
          (let [{:keys [var name module]} (try
                                            (translate/spec sig s)
                                            (catch clojure.lang.ExceptionInfo e (fail id (ex-message e))))]
            (core/load-used! module)
            {:var var :name (marks/local-name name module)}))
   :cljs (defn- spec
           [_ sig s]
           {:var (get (:specs sig) s) :name (str s)}))


(defn- property
  "The test of the function `v`: its parameters, its generators and its
  specifications."
  [v {:keys [gens big-ints?]}]
  (let [id (subs (str v) 2)
        descriptor #?(:clj (meta v) :cljs (runtime/descriptor v))
        {:keys [marks arities] :as sig} (:lean/sig descriptor)
        _ (when-not marks
            (fail id "check needs :refines, :requires or :ensures; check-translation compares a function with its model"))
        _ (when-let [problem #?(:clj (translate/marks-problem sig) :cljs (:problem marks))] (fail id problem))
        [{:keys [binders ret]}] arities
        {:keys [params rest]} (types/binder-parts binders)
        ps (cond-> params rest (conj rest))
        spec #(spec id sig %)]
    {:id id
     :params (map first ps)
     :types (mapv (fn [[p t]] (when-not (contains? gens p) t)) ps)
     :generators (binding [types/*big-ints* (boolean big-ints?)]
                   (mapv (fn [[p t]] (or (get gens p) (types/gen t))) ps))
     :valid? #(types/valid? ret %)
     :call (fn [args]
             (apply #?(:clj @v :cljs (if (var? v) @v v))
                    (if rest (concat (butlast args) (last args)) args)))
     :refines (some-> (:refines marks) spec)
     :requires (some-> (:requires marks) spec)
     :ensures (vec (for [[label s] (:ensures marks)]
                     [label (if (seq? s)
                              {:name label :pred (get-in descriptor [:lean/inline-preds label])}
                              (spec s))]))}))


(defn failed
  "The result of a test whose input number `run` fails."
  [{:keys [id params]} seed run {:keys [label problem detail args] :as failure}]
  (merge {:pass? false :num-tests (inc run) :seed seed
          :counterexample (merge {:args args} (select-keys failure [:label :actual :expected]))
          :message (str id (when label (str " [" label "]")) ": " problem " (seed " seed ", run " run ")\n"
                        (shown-input params args) "\n  " detail)}))


(defn check
  "Run the random test of the function `v` with the options of
  `leanfran.typed/check`."
  [v {:keys [num-tests max-size sometimes] seed' :seed :or {max-size 200} :as opts}]
  (let [runs (runs num-tests)
        seed (seed seed')
        {:keys [id types generators] :as test} (property v opts)
        judge #(judge test %)]
    (loop [accepted 0 rejected 0 reached (zero-counts sometimes) rng (random/make-random seed) sizes (sizes max-size)]
      (cond
        (= accepted runs) (reached-result {:pass? true :num-tests runs :seed seed} id sometimes reached runs)

        (> rejected (* 100 runs))
        {:pass? false :num-tests accepted :seed seed
         :message (str id ": only " accepted " of " runs " inputs satisfied requires (seed " seed ")")}

        :else
        (let [[r next] (random/split rng)
              trees (input generators types r (first sizes))
              args (mapv :value trees)
              result (judge args)]
          (cond
            (= :rejected result) (recur accepted (inc rejected) reached next (rest sizes))
            (map? result) (failed test seed accepted (shrink judge trees result))
            :else (let [[_ actual] result
                        [reached failure] (reach sometimes reached args actual)]
                    (if failure
                      (assoc (failed test seed accepted failure) :verdict :unknown :reason :sometimes-failed)
                      (recur (inc accepted) rejected reached next (rest sizes))))))))))
