(ns leanfran.marks
  "The verification marks of a `leanfran.typed/defn` function: `:refines`,
  `:requires` and `:ensures`, with named specifications or an inline postcondition."
  (:require
    [clojure.string :as str]))


#?(:clj (set! *warn-on-reflection* true))


(def names
  "The keys of the marks."
  [:refines :requires :ensures])


(defn- ensures-entries
  "The entries of the value `x` of `:ensures`, in the order that they are
  written in: `[label spec]`."
  [x]
  (cond
    (map? x) (seq x)
    (and (vector? x) (even? (count x))) (map vec (partition 2 x))
    :else nil))


(defn- label-problem
  [seen label]
  (let [shown (if (ident? label) (name label) (pr-str label))]
    (cond
      (not (and (ident? label) (re-matches #"[a-z][a-z0-9_]*" shown)))
      (str "invalid ensures label '" shown "'; expected lowercase letters, digits and underscores after a lowercase letter")
      (= "refines" shown) "the ensures label 'refines' is reserved"
      (contains? seen shown) (str "duplicate ensures label '" shown "'"))))


(defn- value-problem
  [what x]
  (when-not (symbol? x)
    (str what " takes the name of a function of a deflean block, not " (pr-str x))))


(defn of
  "The marks of the map `m` of a function: `:refines`, `:requires` and
  `:ensures`, the `[label spec]` entries in the order that they are written in,
  without the ones that are wrong, and `:problem`, what is wrong. Nil without
  marks."
  [{:keys [refines requires ensures] :as m}]
  (when (some #(contains? m %) names)
    (let [entries (ensures-entries ensures)
          inline? (= 1 (count entries))
          judged (second (reduce (fn [[seen acc] [label spec]]
                                   (let [problem (or (label-problem seen label)
                                                     (cond
                                                       (and (seq? spec) (not inline?))
                                                       "an inline :ensures needs exactly one label"
                                                       (and (seq? spec) (seq spec)) nil
                                                       :else (value-problem (str ":ensures " (name label)) spec)))]
                                     [(cond-> seen (nil? problem) (conj (name label)))
                                      (conj acc {:label label :spec spec :problem problem})]))
                                 [#{} []] entries))
          problem (some identity
                        (concat [(when (contains? m :refines) (value-problem ":refines" refines))
                                 (when (contains? m :requires) (value-problem ":requires" requires))
                                 (when (and (contains? m :ensures) (nil? entries) (not= {} ensures) (not= [] ensures))
                                   ":ensures takes labels paired with specification names or an inline Bool expression")]
                                (map :problem judged)))]
      (cond-> {:ensures (vec (for [{:keys [label spec problem]} judged :when (nil? problem)] [(name label) spec]))}
        (symbol? refines) (assoc :refines refines)
        (symbol? requires) (assoc :requires requires)
        problem (assoc :problem problem)))))


(defn labels
  "The labels of the obligations of `marks`: `model` for the marks that state
  none because they are wrong."
  [{:keys [refines ensures problem]}]
  (let [labels (cond->> (map first ensures) refines (cons "refines"))]
    (vec (if (and problem (empty? labels)) ["model"] labels))))


(defn specs
  "The names of the specifications of `marks`."
  [{:keys [refines requires ensures]}]
  (filter symbol? (concat [refines requires] (map second ensures))))


(defn inline
  "The label and source of the inline postcondition, if present."
  [{:keys [ensures]}]
  (first (filter (comp seq? second) ensures)))


(defn inline-name
  [name label]
  (symbol (str name ".inline." label)))


(defn local-name
  "The Lean name `name` of a function of the module `module` as its block
  writes it."
  [name module]
  (if (str/starts-with? (str name) (str module "."))
    (subs name (inc (count module)))
    name))


(defn attributes
  "The metadata and the arities of the arguments `args` of
  `leanfran.typed/defn`: `[metadata arities]`, where an attribute map after the
  documentation adds to the metadata of the name."
  [[nm & args]]
  (let [[doc args] (if (string? (first args)) [(first args) (rest args)] [nil args])
        [attrs args] (if (map? (first args)) [(first args) (rest args)] [nil args])]
    [(merge (meta nm) (when doc {:doc doc}) attrs) args]))
