(ns leanfran.cli
  "The commands `scan` and `translate` that `leanfran --lang clojure sync`,
  `check` and `status` run.

  Both read a JSON object with `root` and `config`, the `[embed.clojure]` table
  of `leanfran.toml`, on the standard input and print JSON. `scan` prints the
  Lean blocks and the functions of the project without loading its namespaces,
  and `translate` loads them and prints the models of the functions. They write
  no file. Errors of the project with a position are printed as
  `<file>:<line>:<column>: error: ...`, other errors as `leanfran: ...`."
  (:require
    [clojure.string :as str]))


(set! *warn-on-reflection* true)


(def version
  "The release of the library."
  "0.17.0")


(def ^:private place "clojure -M -m leanfran.cli")

(def ^:private ok 0)
(def ^:private usage 252)
(def ^:private content 254)
(def ^:private environment 255)


(def ^:private codes
  (str "exit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), "
       "252 invalid parameters, 254 input that cannot be converted, 255 other errors"))


(def ^:private commands
  {"scan" ["Print the Lean blocks of a project as JSON."
           "The standard input is a JSON object with the project root as \"root\" and [embed.clojure] as \"config\"."]
   "translate" ["Print the Lean models of the functions of a project as JSON."
                "The standard input is a JSON object with the project root as \"root\", [embed.clojure] as \"config\" and the\noutput of scan as \"scan\"."]})


(defn- message
  [text]
  (binding [*out* *err*] (println (str "leanfran: " text))))


(defn- usage-error
  [place text]
  (message text)
  (message (str "see '" place " --help'"))
  usage)


(defn- program-usage
  []
  (str "usage: " place " <command> [options]\n\ncommands:\n"
       (str/join (for [[name [summary _]] commands] (str "  " name "\n      " summary "\n")))
       "\nleanfran --lang clojure sync, check and status run these commands.\n\n"
       "`" place " <command> --help` prints the options of a command.\n\n" codes "\n"))


(defn- command-usage
  [command]
  (let [[summary details] (commands command)]
    (str "usage: " place " " command " [options]\n\n" summary "\n\noptions:\n"
         "  --help, -h\n      Print this help.\n\n" details "\n\n" codes "\n")))


(defn- check-versions
  "The message for a compiler that is not of the release of the library."
  []
  (let [generator-version @(requiring-resolve 'leanfran.core/generator-version)
        lean-version @(requiring-resolve 'leanfran.core/lean-version)]
    (first
      (for [[name variable expected] [["release version" "LEANFRAN_VERSION" version]
                                      ["generator version" "LEANFRAN_GENERATOR_VERSION" generator-version]
                                      ["Lean version" "LEANFRAN_LEAN_VERSION" lean-version]]
            :let [got (System/getenv variable)]
            :when (not= got expected)]
        (if (nil? got)
          "run leanfran --lang clojure sync, check or status in the Clojure project"
          (str "compiler " name " \"" got "\", expected " expected
               "; use the leanfran Clojure library and the leanfran compiler of the same release"))))))


(defn- input-error
  [text]
  (throw (ex-info text {::input true})))


(defn- read-input
  "The JSON object of the standard input, with the fields that the command
  reads checked."
  [command]
  (let [read-str (requiring-resolve 'clojure.data.json/read-str)
        request (try
                  (read-str (slurp *in*))
                  (catch Exception e (input-error (str "is not JSON: " (ex-message e)))))
        root (when (map? request) (get request "root"))
        config (when (map? request) (get request "config"))
        paths (when (map? config) (get config "paths"))
        tag-key (when (map? config) (get config "tag-key"))]
    (when-not (and (string? root) (seq root)) (input-error "must be an object with the string \"root\""))
    (when-not (map? config) (input-error "must be an object with the object \"config\""))
    (when-not (or (not (contains? config "paths"))
                  (and (vector? paths) (seq paths) (every? string? paths)))
      (input-error "must have an array of strings as \"paths\" of \"config\""))
    (when-not (or (not (contains? config "tag-key"))
                  (string? tag-key))
      (input-error "must have a string as \"tag-key\" of \"config\""))
    (when-not (or (= "scan" command) (map? (get request "scan")))
      (input-error "must have the object \"scan\""))
    request))


(defn- run
  [command]
  (try
    (let [{:strs [root config] :as request} (read-input command)
          write-json (requiring-resolve 'clojure.data.json/write)
          result (binding [*out* *err*]
                   (if (= "scan" command)
                     ((requiring-resolve 'leanfran.scan/scan) root config)
                     ((requiring-resolve 'leanfran.load/translate) root config (get request "scan"))))]
      (write-json result *out* :escape-unicode false :escape-slash false)
      (println)
      ok)
    (catch Exception e
      (let [data (ex-data e)]
        (cond
          (::input data) (do (message (str "the input of " command " " (ex-message e))) usage)
          (:leanfran.scan/position data) (do (binding [*out* *err*] (println (ex-message e))) content)
          (:leanfran.scan/project data) (do (message (ex-message e)) content)
          :else (do (message (str (.getName (class e)) ": " (ex-message e))) environment))))))


(defn main
  "The exit code of the command line `args`."
  [[command & args]]
  (cond
    (nil? command) (do (binding [*out* *err*] (print (program-usage)) (flush)) usage)
    (#{"--help" "-h"} command) (do (print (program-usage)) ok)
    (not (contains? commands command)) (usage-error place (str "unknown command '" command "'"))
    (some #{"--help" "-h"} args) (do (print (command-usage command)) ok)
    :else (if-let [error (check-versions)]
            (do (message error) environment)
            (if (seq args)
              (usage-error (str place " " command) (str "unknown option '" (first args) "' for " command))
              (run command)))))


(def ^:private stack-size
  "The bytes of the stack of the commands, which walk nested forms."
  (* 512 1024 1024))


(defn- on-large-stack
  "The value of `f`, which runs on a thread of its own."
  [f]
  (let [result (promise)
        run (bound-fn [] (deliver result (try {:value (f)} (catch Throwable e {:error e}))))]
    (doto (Thread. nil run "leanfran" stack-size) (.start) (.join))
    (if-let [e (:error @result)] (throw e) (:value @result))))


(defn -main
  [& args]
  (let [code (on-large-stack #(main args))]
    (flush)
    (shutdown-agents)
    (System/exit code)))
