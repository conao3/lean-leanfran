# A verified function on the JVM and Node.js

Run `make test` with JDK 21, the Clojure CLI and Node.js 22 or later.
The committed code runs without Lean. To rebuild and verify the proof, run
`leanfran --lang clojure check --require proved` in this directory.

[The portable namespace](src/demo/portable.cljc) defines `twice` in Lean and
`double-n` in Clojure, and [the proof](lean/Proofs/Portable.lean) establishes
that they agree. The generated bridge calls `double-n`, while `typed/check`
compares it to the original specification on 200 inputs. The program also
validates the argument schema with Malli and round-trips a 64-bit integer
through JSON.

Run `clojure -M -m demo.portable` for the JVM program. The Makefile also compiles
the same source for Node.js and runs [a negative test](test/demo/checks.cljc)
that shrinks a counterexample to `[1]`.
