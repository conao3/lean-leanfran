(ns leanfran.core
  (:require-macros
    [leanfran.core])
  #?(:cljs
     (:require
       [leanfran.runtime :as runtime])))


(def generator-version "4")


#?(:cljs (defn lean-function
           [v]
           (let [f (if (var? v) @v v)]
             (or (:lean/spec (runtime/descriptor f)) f))))
