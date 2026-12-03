(ns leanfran.tools
  "Saved-project commands for Clojure CLI exec and tool aliases."
  (:refer-clojure :exclude [sync])
  (:require
    [leanfran.repl :as repl]))


(defn- report!
  [{:keys [exit] :as result}]
  (prn result)
  (flush)
  (when-not (zero? exit) (System/exit exit)))


(defn sync
  "Generate code for the saved project."
  [opts]
  (report! (repl/sync! opts)))


(defn check
  "Check the saved project. Pass `:require-proved true` to require proofs."
  [{:keys [require-proved] :as opts}]
  (report! (repl/check! (assoc opts :require-proved? (true? require-proved)))))


(defn status
  "Print the saved project's proof and generation status."
  [opts]
  (report! (repl/status opts)))
