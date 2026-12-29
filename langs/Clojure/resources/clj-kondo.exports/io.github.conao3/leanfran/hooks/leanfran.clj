(ns hooks.leanfran
  (:require
    [clj-kondo.hooks-api :as api]
    [clojure.string :as str]))


(defn- camel
  [s]
  (if (str/includes? s "-")
    (let [[head & tail] (str/split s #"-")]
      (apply str head (map str/capitalize tail)))
    s))


(defn- kebab
  [s]
  (-> s
      (str/replace #"([a-z0-9])([A-Z])" "$1-$2")
      (str/replace #"([A-Z]+)([A-Z][a-z])" "$1-$2")
      str/lower-case))


(defn- public-name
  [lean-name]
  (str/join "-" (map (comp kebab camel) (str/split lean-name #"\."))))


(defn- names-in-source
  [src]
  (->> (re-seq #"(?m)^\s*(?:@\[[^\]]*\]\s*)?(?:(?:private|protected|partial|noncomputable|unsafe)\s+)*(?:def|abbrev)\s+([^\s(:{\[]+)" src)
       (map second)))


(defn- names-in-form
  [prefix form]
  (cond
    (string? form) (map #(str prefix %) (names-in-source form))
    (seq? form) (case (first form)
                  (def abbrev) [(str prefix (second form))]
                  export (let [[_ f {:keys [at as]}] form]
                           [(str prefix (or as (str f "-" (str/join "-" (map #(str/lower-case (str %)) (vals (merge {'α 'Int} at)))))))])
                  mutual (mapcat #(names-in-form prefix %) (rest form))
                  namespace (mapcat #(names-in-form (str prefix (second form) ".") %) (nnext form))
                  nil)
    :else nil))


(defn deflean
  [{:keys [node]}]
  (let [[_ block & args] (:children node)
        body (if (and (seq args) (api/map-node? (first args))) (rest args) args)
        constructors (for [node body
                           :let [form (api/sexpr node)]
                           :when (and (seq? form) (#{'def 'abbrev} (first form)) (vector? (nth form 2 nil)))
                           i (range (quot (count (nth form 2)) 2))]
                       (str "construct--" (public-name (str (second form))) "--" i))
        names (->> body
                   (mapcat #(names-in-form "" (api/sexpr %)))
                   (map public-name)
                   (mapcat #(vector % (str "direct--" %)))
                   (concat constructors)
                   distinct)]
    {:node (api/list-node
             (list* (api/token-node 'do)
                    (api/list-node [(api/token-node 'declare) block])
                    (for [n names]
                      (api/list-node [(api/token-node 'declare) (api/token-node (symbol n))]))))}))


(defn- clojure-args
  "The Clojure parameters of a binder vector node: names before their types,
  `&` and the rest name, without the type-parameter lists."
  [bs]
  (loop [cs (:children bs) acc []]
    (if-let [c (first cs)]
      (cond
        (api/list-node? c) (recur (rest cs) acc)
        (= '& (api/sexpr c)) (recur (drop 3 cs) (conj acc c (second cs)))
        :else (recur (drop 2 cs) (conj acc c)))
      (api/vector-node acc))))


(defn- inline-form
  [attrs]
  (let [ensures (some (fn [[k v]] (when (= :ensures (api/sexpr k)) v))
                      (partition 2 (:children attrs)))
        [label form & extra] (:children ensures)]
    (when (and label form (empty? extra) (api/list-node? form))
      form)))


(defn- attributes
  "The attribute map node without the verification marks, whose specifications
  a later block may define, and with the specifications of other namespaces."
  [attrs]
  (let [entries (partition 2 (:children attrs))
        mark? (fn [[k _]] (#{:refines :requires :ensures} (api/sexpr k)))
        specs (->> (filter mark? entries)
                   (remove (fn [[k _]] (and (= :ensures (api/sexpr k)) (inline-form attrs))))
                   (mapcat #(tree-seq :children :children (second %)))
                   (filter #(and (api/token-node? %) (qualified-symbol? (api/sexpr %)))))]
    (api/map-node (concat (mapcat identity (remove mark? entries))
                          (when (seq specs) [(api/keyword-node :leanfran/specs) (api/vector-node specs)])))))


(defn- predicate
  [args form]
  (api/list-node
    [(api/token-node 'clojure.core/fn)
     (api/vector-node (conj (vec args) (api/token-node '%)))
     form]))


(defn typed-defn
  [{:keys [node]}]
  (let [[_ nm & more] (:children node)
        [doc more] (if (api/string-node? (first more)) [(first more) (rest more)] [nil more])
        [attrs more] (if (api/map-node? (first more)) [(first more) (rest more)] [nil more])
        arities (if (api/vector-node? (first more)) [more] (map :children more))
        inline (inline-form attrs)]
    {:node (api/list-node
             (concat [(api/token-node 'clojure.core/defn) (api/token-node (with-meta (api/sexpr nm) nil))]
                     (when doc [doc])
                     (when attrs [(attributes attrs)])
                     (for [[bs _ret & body] arities
                           :let [args (clojure-args bs)]]
                       (api/list-node (concat [args]
                                              (when (and inline (= 1 (count arities)))
                                                [(predicate (remove #(= '& (api/sexpr %)) (:children args)) inline)])
                                              body)))))}))


(def ^:private ordinary-args (atom {}))


(defn ordinary-defn
  [{:keys [node filename ns lang]}]
  (let [[_ nm & more] (:children node)
        args (first (drop-while #(or (api/string-node? %) (api/map-node? %)) more))]
    (when nm
      (swap! ordinary-args assoc [filename ns lang (api/sexpr nm)]
             {:row (:row (meta node)) :args (when (api/vector-node? args) (api/sexpr args))})))
  nil)


(defn verify
  [{:keys [node filename ns lang]}]
  (let [[_ nm attrs] (:children node)
        id (when nm (api/sexpr nm))
        local (when (symbol? id) (symbol (name id)))
        {:keys [row args]} (get @ordinary-args [filename ns lang local])
        inline (inline-form attrs)]
    {:node (if (and inline args row (< row (:row (meta node))))
             (api/list-node [(api/token-node 'do) nm (predicate (map api/coerce args) inline)])
             (or nm node))}))


(defn typed-loop
  [{:keys [node]}]
  (let [[_ bs & body] (:children node)]
    {:node (api/list-node
             (list* (api/token-node 'clojure.core/loop)
                    (api/vector-node (mapcat (fn [[n _ v]] [n v]) (partition 3 (:children bs))))
                    body))}))


(defn typed-letfn
  [{:keys [node]}]
  (let [[_ fns & body] (:children node)]
    {:node (api/list-node
             (list* (api/token-node 'clojure.core/letfn)
                    (api/vector-node
                      (for [f (:children fns)
                            :let [[nm bs _ & fbody] (:children f)]]
                        (api/list-node (list* nm (api/vector-node (take-nth 2 (:children bs))) fbody))))
                    body))}))
