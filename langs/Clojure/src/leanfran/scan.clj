(ns leanfran.scan
  "Read the `deflean` blocks of Clojure files without loading their namespaces."
  (:import
    (clojure.lang
      LineNumberingPushbackReader
      LispReader$Resolver)
    (java.io
      StringReader)))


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
                       env)
                     env))
                 {:ns (second form) :aliases {} :refers {} :all [] :libs #{}}
                 (drop 2 form))
      in-ns {:ns (unquoted (second form)) :aliases {} :refers {} :all [] :libs #{}}
      require (add-specs env false (map unquoted (rest form)))
      use (add-specs env true (map unquoted (rest form)))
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
                      (when (= lib 'leanfran.core) (symbol (str lib) (name original))))))
                (:all env))))))


(defn- resolver
  [env]
  (reify LispReader$Resolver
    (currentNS [_] (or (:ns @env) 'user))

    (resolveClass [_ _] nil)

    (resolveAlias [_ sym] (get (:aliases @env) sym sym))

    (resolveVar [_ _] nil)))


(defn read-source
  "The top-level forms of the Clojure source `text`, each with the environment
  it is read in: `[env form]`."
  [text]
  (let [env (atom {:ns 'user :aliases {} :refers {} :all [] :libs #{}})
        r (LineNumberingPushbackReader. (StringReader. text))]
    (binding [*read-eval* false
              *reader-resolver* (resolver env)
              *data-readers* {}
              *default-data-reader-fn* tagged-literal]
      (loop [acc []]
        (let [form (read {:eof ::eof :read-cond :allow :features #{:clj}} r)]
          (if (= form ::eof)
            acc
            (recur (into acc (for [f (tree-seq #(and (seq? %) (= 'do (first %))) rest form)
                                   :when (not (and (seq? f) (= 'do (first f))))]
                               [(swap! env enter f) f])))))))))
