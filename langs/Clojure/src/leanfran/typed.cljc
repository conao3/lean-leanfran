(ns leanfran.typed
  (:require-macros
    [leanfran.typed])
  #?(:cljs
     (:require
       [leanfran.property :as property]
       [leanfran.registry :as registry]
       [leanfran.runtime :as runtime]
       [leanfran.types :as types])))


#?(:cljs (defn check
           ([v] (check v {}))
           ([v opts]
            (let [sig (:lean/sig (runtime/descriptor v))]
              (binding [types/*preferred-module-prefix* (registry/lean-namespace "LeanCljEmbed" (:ns sig))]
                (property/check v opts))))))
