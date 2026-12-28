(ns leanfran.registry
  "Lightweight shared state and pure helpers used by `leanfran.core`,
  `leanfran.scan`, `leanfran.types`, and `leanfran.translate`, kept free of
  heavy runtime and test.check dependencies so CLI startup stays fast."
  (:require
    [clojure.string :as str]
    [leanfran.dsl :as dsl]))


#?(:clj (set! *warn-on-reflection* true))


(defonce ^{:doc "Structures and enumerations by full Lean name:
  `{:kind :struct :module m :fields [[field type] ...]}` or
  `{:kind :enum :module m :ctors [ctor ...]}`."}
  types
  (atom {}))


(defn- register-command!
  [module prefix tag-key cmd]
  (when (seq? cmd)
    (let [[head & args] cmd]
      (case head
        structure (let [[nm & more] args
                        vs (filter vector? more)
                        fs (if (= 2 (count vs)) (second vs) (first vs))]
                    (when (= 1 (count vs))
                      (swap! types assoc (str module "." prefix (dsl/ident nm))
                             {:kind :struct :module module :fields (mapv vec (partition 2 fs))})))
        inductive (let [[nm & more] args
                        ctors (remove #(and (seq? %) (= 'deriving (first %))) more)]
                    (cond
                      (and (seq ctors) (every? symbol? ctors))
                      (swap! types assoc (str module "." prefix (dsl/ident nm))
                             {:kind :enum :module module :ctors (vec ctors)})

                      (and (seq ctors) (not (vector? (first more))))
                      (swap! types assoc (str module "." prefix (dsl/ident nm))
                             (cond-> {:kind :sum :module module
                                      :ctors (mapv (fn [c]
                                                     (if (symbol? c)
                                                       {:name c :fields []}
                                                       {:name (first c) :fields (mapv vec (partition 2 (second c)))}))
                                                   ctors)}
                               tag-key (assoc :tag-key tag-key)))))
        namespace (doseq [c (rest args)]
                    (register-command! module (str prefix (dsl/ident (first args)) ".") tag-key c))
        mutual (doseq [c args] (register-command! module prefix tag-key c))
        nil))))


(defn register-commands!
  "Record the monomorphic structures and enumerations among the
  `leanfran.dsl` commands of the Lean module `module`."
  ([module cmds] (register-commands! module cmds nil))
  ([module cmds tag-key]
   (doseq [c cmds] (register-command! module "" tag-key c))))


(defn binder-parts
  "The parts of a `leanfran.typed` binder vector `[x T ... & xs (List T)]`:
  `:params`, the `[name type]` pairs of the fixed parameters, `:rest`, the pair
  after `&`, `:type-params`, the binder lists (`(implicit α Type)`,
  `(inst (BEq α))`) that are not Clojure parameters, `:type-vars`, the names
  they bind, and `:args`, the Clojure argument vector."
  [bs]
  (loop [bs (seq bs) params [] specials [] rest-param nil]
    (if-not bs
      {:params params
       :rest rest-param
       :type-params specials
       :type-vars (set (keep (fn [[kind x]] (when (#{'implicit 'strict} kind) x)) specials))
       :args (vec (concat (map first params) (when rest-param ['& (first rest-param)])))}
      (let [b (first bs)]
        (cond
          (seq? b) (recur (next bs) params (conj specials b) rest-param)
          (= '& b) (let [[_ n t & more] bs]
                     (when (or (nil? t) (seq more))
                       (throw (ex-info "leanfran.types: & takes one name and its List type, last" {:binders bs})))
                     (recur nil params specials [n t]))
          (nil? (next bs)) (throw (ex-info (str "leanfran.types: binder " b " has no type") {:binders bs}))
          :else (recur (nnext bs) (conj params [b (second bs)]) specials rest-param))))))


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


(def ^:private primitives
  '#{long double int float short byte char boolean void longs doubles ints floats shorts bytes chars booleans objects})


(defn hint
  "A primitive type hint in `forms`, with which Clojure converts the numbers."
  [forms]
  (some #(let [tag (:tag (meta %))]
           (primitives (cond (symbol? tag) tag (string? tag) (symbol tag) #?@(:clj [(class? tag) (symbol (.getName ^Class tag))]))))
        (tree-seq coll? seq forms)))


(defn clojure-command?
  "Whether `x` is the deflean command `(clojure f ...)`."
  [x]
  (and (seq? x) (= 'clojure (first x))))


(defn named
  "The symbols of the commands `(clojure f ...)` of the body of a block."
  [body]
  (distinct (mapcat rest (filter clojure-command? body))))
