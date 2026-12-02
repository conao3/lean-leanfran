(ns leanfran.malli
  "malli instrumentation of `leanfran.typed/defn` functions from their Lean
  signatures. malli is the user's dependency; this namespace loads it when
  called."
  (:require
    [leanfran.types :as types]))


(set! *warn-on-reflection* true)


(defn register!
  "Register the Malli function schema (`leanfran.types/fn-schema`) of each
  Lean-signed function in `nss` that has no registered schema. Returns the
  newly registered vars; leaves user registrations such as `malli.core/=>` intact."
  [nss]
  (let [register (requiring-resolve 'malli.core/-register-function-schema!)
        schemas ((requiring-resolve 'malli.core/function-schemas))]
    (vec (for [ns nss
               :let [ns (the-ns ns)]
               [sym v] (ns-interns ns)
               :when (and (:lean/sig (meta v)) (not (get-in schemas [(ns-name ns) sym])))]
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
           opts))))
