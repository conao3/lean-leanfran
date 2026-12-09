(ns leanfran.scan-test
  (:require
    [clojure.java.io :as io]
    [clojure.string :as str]
    [clojure.test :as t]
    [leanfran.core :as lean]
    [leanfran.scan :as scan]))


(defn- fresh-dir
  [name]
  (let [dir (io/file "test-out" name)]
    (run! io/delete-file (reverse (filter #(.exists ^java.io.File %) (file-seq dir))))
    (.mkdirs dir)
    (.getAbsoluteFile dir)))


(defn- project
  "A project with the files of `sources`, by path."
  [sources]
  (let [dir (fresh-dir "scan")]
    (doseq [[path text] sources]
      (io/make-parents (io/file dir path))
      (spit (io/file dir path) text))
    dir))


(defn- scanned
  ([sources] (scanned sources {}))
  ([sources config] (scan/scan (str (project sources)) config)))


(defn- error
  [sources & [config]]
  (try
    (scanned sources (or config {}))
    nil
    (catch clojure.lang.ExceptionInfo e (ex-message e))))


(defn- names
  [text]
  (mapv #(get % "name") (get (scanned {"src/a.clj" text}) "blocks")))


(t/deftest blocks-are-found-through-the-names-of-the-namespace
  (doseq [text ["(ns a (:require [leanfran.core :as lean]))\n(lean/deflean b)"
                "(ns a (:require [leanfran.core :refer [deflean]]))\n(deflean b)"
                "(ns a (:require [leanfran.core :refer :all]))\n(deflean b)"
                "(ns a (:require [leanfran.core :refer [deflean] :rename {deflean lean}]))\n(lean b)"
                "(ns a (:require [leanfran [core :as lean]]))\n(lean/deflean b)"
                "(ns a (:require leanfran.core))\n(leanfran.core/deflean b)"
                "(ns a (:use leanfran.core))\n(deflean b)"
                "(ns a (:use [leanfran.core :only [deflean]]))\n(deflean b)"
                "(ns a)\n(require '[leanfran.core :as lean])\n(lean/deflean b)"
                "(in-ns 'a)\n(require 'leanfran.core)\n(alias 'lean 'leanfran.core)\n(lean/deflean b)"
                "(ns a (:require [leanfran.core :as lean]))\n(do (do (lean/deflean b)))"
                "(ns a (:require [leanfran.core :as lean]))\n#?(:clj (lean/deflean b) :cljs (lean/deflean c))"]]
    (t/is (= ["a/b"] (names text)) text))
  (doseq [text ["(ns a (:require [leanfran.core :refer [source]]))\n(deflean b)"
                "(ns a (:use [leanfran.core :exclude [deflean]]))\n(deflean b)"
                "(ns a (:require [leanfran.core :as lean]))\n(comment (lean/deflean b))\n#_(lean/deflean b)"
                "(ns a (:require [leanfran.core :as lean]))\n(other/deflean b)"
                "(ns a (:require [other.core :as lean]))\n;; leanfran\n(lean/deflean b)"]]
    (t/is (= [] (names text)) text)))


(t/deftest files-are-read-without-their-namespaces
  (t/is (= ["a/b"] (names (str "(ns a (:require [leanfran.core :as lean] [not.there :as there]))\n"
                               "(def k [::there/x ::y #::there{:z 1} #not.there/tag [1] #inst \"2026-01-01\" `there/w #'there/v #\"re\"])\n"
                               "(lean/deflean b)")))))


(t/deftest blocks-have-the-source-that-deflean-renders
  (let [text (str "(ns a.b-c (:require [leanfran.core :as lean]))\n"
                  "(lean/deflean types (structure P [x Nat]))\n"
                  "(lean/deflean my-block {:imports [\"Std.Data.HashMap\"] :uses [types] :opens [\"Std\"]}\n"
                  "  (def ^:private f [p P] Nat (.x p))\n"
                  "  (def g [(implicit α Type) xs (List α)] Nat (.length xs))\n"
                  "  (export g {:at {α String}})\n"
                  "  \"def h : Nat := 1\")\n")
        [types block] (get (scanned {"src/a/b_c.clj" text}) "blocks")
        ns (create-ns 'a.b-c)
        body '[(def ^:private f [p P] Nat (.x p))
               (def g [(implicit α Type) xs (List α)] Nat (.length xs))
               (export g {:at {α String}})
               "def h : Nat := 1"]
        source (:source (lean/render ns 'my-block body))
        opts (lean/options ns 'my-block '{:imports ["Std.Data.HashMap"] :uses [types] :opens ["Std"]} body)]
    (t/is (= {"name" "a.b-c/my-block"
              "module" "LeanCljEmbed.A.BC.MyBlock"
              "path" "LeanCljEmbed/A/BC/MyBlock.lean"
              "prelude" (str "import Std.Data.HashMap\nimport LeanCljEmbed.A.BC.Types\nnamespace LeanCljEmbed.A.BC.MyBlock\n\n"
                             "open Std\nopen LeanCljEmbed.A.BC.Types\n\n")
              "needs_models" false
              "text" source
              "postlude" "\n\nend LeanCljEmbed.A.BC.MyBlock\n"
              "origin" {"file" "src/a/b_c.clj" "line" 3 "column" 1}
              "uses" ["a.b-c/types"]
              "hash" (lean/block-hash 'a.b-c 'my-block opts source)
              "job" {"path" "a.b-c"}
              "output" {"file" "src/a/b_c/_lean/my_block.clj"}
              "functions" []}
             (dissoc block "map")))
    (t/is (= "a.b-c/types" (get types "name")))
    (t/is (= "a/b_c/_lean/my_block.clj" (lean/generated-path 'a.b-c 'my-block)))))


(def ^:private functions-source
  (str "(ns a.b (:require [leanfran.core :as lean] [leanfran.typed :as lt] [a.macros :as m] [a.c :refer [d]]))\n"
       "(lt/defn ^{:at [{α String}]} f \"f.\" [n Nat] Nat (m/twice (g n)))\n"
       "(lt/defn g ([n Nat] Nat (d n)) ([n Nat k Nat] Nat (map #(+ % n) [k])))\n"
       "(lt/defn unused [n Nat] Nat n)\n"
       "(lean/deflean own (def k [] Nat 1))\n"
       "(lean/deflean late {:uses [own]} (clojure f) (def j [] Nat (f k)) (clojure g))\n"))


(def ^:private functions-sources
  {"src/a/b.clj" functions-source
   "src/a/c.clj" "(ns a.c (:require [leanfran.typed :as lt]))\n(lt/defn d [n Nat] Nat n)\n"
   "src/a/macros.clj" "(ns a.macros)\n(defn- plus [x] `(+ ~x ~x))\n(defmacro twice [x] (plus x))\n(def other 1)\n"})


(t/deftest blocks-with-functions-import-their-models
  (let [{:strs [blocks functions proof_inputs]} (scanned functions-sources)
        [_ late check check-c] blocks]
    (t/is (= [[] ["a.b/f" "a.b/g" "a.c/d"] ["a.b/f" "a.b/g"] ["a.c/d"]] (map #(get % "functions") blocks)))
    (t/is (= ["a.b/own" "a.b/late" "a.b/leanfran.typed" "a.c/leanfran.typed"] (map #(get % "name") blocks)))
    (t/is (= [false true true true] (map #(get % "needs_models") blocks)))
    (t/is (= {"prelude" (str "import Clj\nimport LeanCljModel.A.B.b_late\nimport LeanCljEmbed.A.B.Own\nnamespace LeanCljEmbed.A.B.Late\n\n"
                             "open Clj (Map Set)\nopen LeanCljModel.A.B\nopen LeanCljEmbed.A.B.Own\n\n")
              "text" "-- (clojure f)\n\ndef j : Nat := (f k)\n\n-- (clojure g)"
              "uses" ["a.b/own"]}
             (select-keys late ["prelude" "text" "uses"])))
    (t/is (= {"module" "LeanCljEmbed.A.B.Leanfran.typed"
              "prelude" "import Clj\nimport LeanCljModel.A.B.check_models\nnamespace LeanCljEmbed.A.B.Leanfran.typed\n\n"
              "text" "clj_checks LeanCljChecks.A.B"
              "origin" {"file" "src/a/b.clj" "line" 2 "column" 1}
              "output" {"file" "src/a/b/_lean/leanfran.typed.clj"}}
             (select-keys check ["module" "prelude" "text" "origin" "output"])))
    (t/is (= {"file" "src/a/c/_lean/leanfran.typed.clj"} (get check-c "output")))
    (t/is (= ["a.b/f" "a.b/g" "a.c/d"] (map #(get % "id") functions)))
    (t/is (= {"file" "src/a/b.clj" "line" 3 "column" 1} (get (second functions) "origin")))
    (t/is (= "" proof_inputs))))


(t/deftest the-hash-of-a-function-is-that-of-what-its-model-needs
  (let [hashes (fn [path a b]
                 (into {} (map (juxt #(get % "id") #(get % "hash")))
                       (get (scanned (update functions-sources path str/replace a b)) "functions")))
        before (hashes "src/a/b.clj" "" "")
        changed (fn [& edit]
                  (let [after (apply hashes edit)]
                    (sort (filter #(not= (before %) (after %)) (keys before)))))]
    (t/is (= before (hashes "src/a/b.clj" "" "")))
    (t/is (= [] (changed "src/a/b.clj" "\"f.\"" "\"Another text.\" ; a comment\n ")))
    (t/is (= ["a.b/f"] (changed "src/a/b.clj" "(g n)" "(g n 1)")))
    (t/is (= ["a.b/f" "a.b/g"] (changed "src/a/b.clj" "#(+ % n)" "#(+ n %)")))
    (t/is (= ["a.b/f" "a.b/g" "a.c/d"] (changed "src/a/c.clj" "Nat n" "Nat (inc n)")))
    (t/is (= ["a.b/f" "a.b/g" "a.c/d"] (changed "src/a/b.clj" "Nat 1" "Nat 2")))
    (t/is (= ["a.b/f"] (changed "src/a/macros.clj" "~x ~x" "~x 1")))
    (t/is (= [] (changed "src/a/macros.clj" "other 1" "other 2")))
    (t/is (= [] (changed "src/a/b.clj" "unused [n Nat] Nat n" "unused [n Nat] Nat (inc n)")))))


(def ^:private marked-sources
  {"src/a/b.clj" (str "(ns a.b (:require [leanfran.core :as lean] [leanfran.typed :as lt] [a.c :as c]))\n"
                      "(lt/defn f \"f.\" {:refines c/spec :requires pre :ensures {b c/post a post2}} [n Nat] Nat n)\n"
                      "(lt/defn ^{:refines pre} g [n Nat] Nat (f n))\n"
                      "(lt/defn bad {:ensures {Bad post2}} [n Nat] Nat n)\n"
                      "(lt/defn takes {:refines c/spec2} [p Pair] Nat (:a p))\n"
                      "(lean/deflean own (def pre [n Nat] Bool true))\n"
                      "(lean/deflean unused (def other [] Nat 1))\n")
   "src/a/c.clj" (str "(ns a.c (:require [leanfran.core :as lean]))\n"
                      "(lean/deflean base (def k [] Nat 1) (structure Pair [a Nat]))\n"
                      "(lean/deflean specs {:uses [base]} (def spec [n Nat] Nat (+ n k)))\n")
   "src/a/b/_lean/own.clj" "(clojure.core/defn ^{:lean/name \"LeanCljEmbed.A.B.Own.pre\" :lean/module \"LeanCljEmbed.A.B.Own\"} pre\n [a0])"
   "src/a/b/_lean/unused.clj" "(clojure.core/defn ^{:lean/name \"LeanCljEmbed.A.B.Unused.other\" :lean/module \"LeanCljEmbed.A.B.Unused\"} other\n [])"
   "src/a/c/_lean/specs.clj" "(clojure.core/defn ^{:lean/name \"LeanCljEmbed.A.C.Specs.spec\" :lean/module \"LeanCljEmbed.A.C.Specs\"} spec\n [a0])"})


(t/deftest functions-with-marks
  (let [by-id (fn [sources] (into {} (map (juxt #(get % "id") identity)) (get (scanned sources) "functions")))
        before (by-id marked-sources)
        changed (fn [path a b]
                  (let [after (by-id (update marked-sources path str/replace a b))]
                    (sort (filter #(not= (get-in before [% "hash"]) (get-in after [% "hash"])) (keys before)))))]
    (t/is (= {"a.b/f" ["refines" "b" "a"] "a.b/g" ["refines"] "a.b/bad" ["model"] "a.b/takes" ["refines"]}
             (update-vals before #(get % "labels"))))
    (t/is (= [] (changed "src/a/b.clj" "\"f.\"" "\"Another text.\"")))
    (t/is (= ["a.b/f" "a.b/g"] (changed "src/a/b.clj" ":requires pre" ":requires post2")))
    (t/is (= ["a.b/g"] (changed "src/a/b.clj" "^{:refines pre}" "^{:refines other}")))
    (t/is (= ["a.b/f" "a.b/g"] (changed "src/a/b.clj" "Bool true" "Bool false")))
    (t/is (= [] (changed "src/a/b.clj" "Nat 1" "Nat 2")))
    (t/is (= ["a.b/f" "a.b/g"] (changed "src/a/c.clj" "(+ n k)" "(+ k n)")))
    (t/is (= ["a.b/f" "a.b/g" "a.b/takes"] (changed "src/a/c.clj" "Nat 1" "Nat 2")))))


(defn- located
  "The position in the Clojure file of the first `marker` in the Lean source of
  the only block of `text`."
  [text marker]
  (let [[{:strs [map] lean "text"}] (get (scanned {"src/a.clj" text}) "blocks")
        offset (count (.getBytes ^String (subs lean 0 (str/index-of lean marker)) "UTF-8"))
        [start line column] (last (take-while #(<= (first %) offset) map))]
    [line (+ column (- offset start))]))


(t/deftest lean-positions-map-to-the-clojure-file
  (let [text (str "(ns a (:require [leanfran.core :as lean]))\n"
                  "(lean/deflean b {:opens [\"Std\"]} ; a comment )\n"
                  "  (def f [n Nat] Nat\n"
                  "    (+ n 1)) #_ignored\n"
                  "  \"def g : String := \\\"α\\\" ++ here1\n"
                  "\n"
                  "     def h : Nat :=\n"
                  "       here2\n"
                  "     def i := \\u0041here3\" , \"def here4 := 1\")\n")]
    (t/is (= [3 3] (located text "def f")))
    (t/is (= [3 3] (located text "n + 1")))
    (t/is (= [5 4] (located text "def g")))
    (t/is (= [5 (+ 4 (count "def g : String := \\\"α\\\" ++ "))] (located text "here1")))
    (t/is (= [7 6] (located text "def h")))
    (t/is (= [8 8] (located text "here2")))
    (t/is (= [9 21] (located text "here3")))
    (t/is (= [9 35] (located text "here4"))))
  (t/testing "a file with the line ends of Windows"
    (t/is (= [3 5] (located "(ns a (:require [leanfran.core :as lean]))\r\n(lean/deflean b \"def f := 1\r\n    def g := 2\")" "def g")))))


(t/deftest mistakes-have-positions
  (let [head "(ns a (:require [leanfran.core :as lean]))\n"
        mistake (fn [& text] (error {"src/a.clj" (str head (str/join text))}))]
    (t/is (= "src/a.clj:3:1: error: EOF while reading, starting at line 2" (mistake "(lean/deflean b\n")))
    (t/is (= "src/a.clj:2:10: error: EvalReader not allowed when *read-eval* is false." (mistake "(def x #=(+ 1 2))")))
    (t/is (= "src/a.clj:2:3: error: leanfran: unknown deflean option :use; the options are :imports, :uses, :opens and :tag-key"
             (mistake "  (lean/deflean b {:use [c]})")))
    (t/is (= "src/a.clj:2:1: error: lean block a/b uses the unknown block LeanCljEmbed.A.C" (mistake "(lean/deflean b {:uses [c]})")))
    (t/is (= "src/a.clj:3:1: error: lean block a/b is defined twice" (mistake "(lean/deflean b)\n(lean/deflean b)")))
    (t/is (= "src/a.clj:3:1: error: lean blocks a/b-c and a/bC have the same Lean module LeanCljEmbed.A.BC"
             (mistake "(lean/deflean b-c)\n(lean/deflean bC)")))
    (t/is (= "src/a.clj:2:1: error: leanfran.dsl: unknown command frob" (mistake "(lean/deflean b (frob x))")))
    (t/is (= "src/a.clj:2:1: error: deflean takes the name of the block" (mistake "(lean/deflean \"b\")")))))


(t/deftest the-files-are-those-of-the-paths
  (let [block (fn [ns] (str "(ns " ns " (:require [leanfran.core :as lean]))\n(lean/deflean b)\n"))
        sources {"src/a.clj" (block "a") "lib/c.cljc" (block "c") "src/d.cljs" (block "d")
                 "src/.hidden/e.clj" (block "e") "src/broken.clj" "(("
                 "src/a/_lean/b.clj" (block "f")}
        blocks (fn [config] (mapv #(get % "name") (get (scanned sources config) "blocks")))]
    (t/is (= ["a/b"] (blocks {})))
    (t/is (= ["c/b" "a/b"] (blocks {"paths" ["src" "lib"]})))
    (t/is (= ["src/a/_lean/b.clj"] (get (scanned sources) "stray")))
    (t/is (= "lib/c/_lean/b.clj" (get-in (scanned sources {"paths" ["./lib/"]}) ["blocks" 0 "output" "file"])))
    (t/is (= "a/_lean/b.clj" (get-in (scanned {"a.clj" (block "a")} {"paths" ["."]}) ["blocks" 0 "output" "file"])))
    (t/is (= "'src' and 'src/a' of paths of [embed.clojure] contain each other" (error sources {"paths" ["src" "src/a"]})))
    (t/is (= "'.' and 'src' of paths of [embed.clojure] contain each other" (error sources {"paths" ["." "src"]})))
    (t/is (= "leanfran.toml [embed.clojure] paths: expected a directory: other" (error sources {"paths" ["other"]})))))
