# SQL development

The [SQL guide](sql-guide.md) describes the types, the supported definitions, the command and the limits for users.

## Layout

- `langs/SQL/LeanSql/Ident.lean` has the dialects, the modes and the identifiers with their keywords.
- `langs/SQL/LeanSql/Ir.lean` is the graph: typed, total operations without `NULL`. It shares equal nodes, folds constants and keeps an interval for each integer. `Ir.eval` is its meaning.
- `langs/SQL/LeanSql/Sql.lean` is the syntax of SQL expressions, their size and their printer.
- `langs/SQL/LeanSql/Lower.lean` turns a graph into an expression of a dialect.
- `langs/SQL/LeanSql/Machine.lean` evaluates the kernel expressions of definitions to a graph. It takes the knowledge about Lean's library as a `Library` value.
- `langs/SQL/LeanSql/Domain.lean` is that knowledge: the table of primitives, the reasons for rejected functions and the opaque types.
- `langs/SQL/LeanSql/Analyze.lean` maps the parameters and the result of a definition to SQL parameters, checks axioms and replacements, and calls the machine.
- `langs/SQL/LeanSql/Emit.lean` writes the file and the data of the summary, and `langs/SQL/LeanSql/Cli.lean` holds the command line.
- `langs/SQL/LeanSqlDevMain.lean` is `leanfran-sql-dev`, the command line of this target alone. The tests and the samples use it, so they do not build the other backends.
- `langs/SQL/LeanSqlTest/` has the tests of the lowering (`CoreTest.lean`, `Model.lean`, `L3Gen.lean`), the test definitions with their vectors (`Operations.lean`, `Vectors.lean`), the rejected definitions (`Rejected.lean`), the end-to-end test (`EndToEndTest.lean`), and the oracles (`Oracle.lean`, `OracleMain.lean`, `SamplesMain.lean`).
- `langs/SQL/samples/orders/` is a Lake package with proofs, the committed output in `generated/`, and a schema for each database.
- `maint/SQL/` has the scripts that run the cases of `sql-l3-gen` in PostgreSQL and SQLite.

## Conventions

The scope is scalar expressions and the DDL of functions. The generator writes no `SELECT`, `FROM`, `JOIN` or other query, and no DDL of tables, triggers, views or types. The schemas of the sample are written by hand.

SQL is a synthesis target like Verilog, not a host language: it is not one of the `BACKENDS` of the root Makefile, it has no runtime, embedded blocks, `sync`, `check` and `status`, and `leanfran.toml` has no table for it.

### Evaluation

The input is `ConstantInfo.type` and `ConstantInfo.value?`, not the compiler's IR. The evaluator is a lazy abstract machine, as that of the Verilog target. It evaluates an argument when an operation or a match needs its value, so types and proofs are never evaluated. For a recursive function it uses the compiler's `_unsafe_rec` definition; it unfolds `WellFounded.fix` and recursors by their rules.

A `Bool`, a number and a `String` are nodes of the graph. The value of a number is the mathematical integer, for a fixed-width type too, and the conversions wrap. A value of another inductive type has one alternative for each constructor that it may have, with a condition and the fields. A match on an unknown constructor evaluates the branches and joins the results with `ite`.

A primitive is the function of one concrete type, such as `Int32.add`, and never the method of a class, such as `HAdd.hAdd`. Instances are unfolded, so that an instance of the user runs its own code. `Domain.checkPrimitives` checks that every primitive exists and has the types that the table expects. A function of the library without an entry is evaluated from its definition, and `reason?` stops those that would reach the representation of a string or a number. The message names the outermost function of the library that the user's code calls.

The constructors and fields of the types in `isOpaque` are not evaluated. The exception is `view?`: Lean compiles a match of a fixed-width number with literals to comparisons of its `BitVec`, whose value is the unsigned number, or the signed one for 64 bits. Do not add a primitive that reads the value of a `BitVec 64` or a `UInt64` in another way than equality.

A definition with `sorry`, an axiom other than `propext`, `Quot.sound` and `Classical.choice`, `unsafe`, or a function of the user with `extern`, `implemented_by` or a `csimp` replacement is rejected, because the compiled code and the theorems would be about different functions.

### Invariants

- Every subexpression has a value without an error for every input, also in a branch of `CASE` that is not selected, because a database may evaluate it early. A divisor goes through `NULLIF`, and `Interval` does not narrow in a branch.
- A node of the graph is never `NULL`. A nullable parameter is a flag (`paramValid`) and a value, which is a default for `NULL`. The root of the expression alone returns `NULL`: for a parameter outside its domain and for `none`.
- An integer node has an interval that holds its value for every input. The lowering picks the type of the operation from it, so an operation never overflows.
- SQLite does not enforce types, so the root checks `typeof`, the range and U+0000 of every parameter. PostgreSQL output checks `NULL` only.
- Every comparison of strings has the collation `pg_catalog."C"` or `BINARY`, and every function of PostgreSQL has the schema `pg_catalog`.
- The output has only printable ASCII without the backslash, and line breaks. A string literal has other characters as calls of `chr` or `char`. Names of modules and definitions in comments pass `validateCommentSafe`.
- `Ident.mkValid` is the only way to make an identifier.
- A file is written after every root of the job is lowered, so a rejected definition changes no file.

### Lowering

| Operation | PostgreSQL | SQLite |
| --- | --- | --- |
| Integer up to 64 bits | `bigint` | `INTEGER` |
| Integer up to 128 bits | `numeric` | Rejected |
| `add`, `sub`, `mul`, `neg` | The operator in the widest type of the operands and the result | The operator |
| `tdiv`, `tmod` | `/` and `%`, or `div` and `mod` of `numeric`, with `CASE` for a divisor that can be 0 | `/` and `%` with the same `CASE` |
| `ediv`, `emod` | The truncated operation with a correction by the signs | The same |
| `intMin`, `intMax` | `LEAST`, `GREATEST` | `min`, `max` |
| `wrap` where 64 bits hold the operand and the offset | `&` with a mask, with an offset for a signed result | The same |
| `wrap` of other operands | `mod` of `numeric` | Rejected |
| `wrap 64` of `neg`, `tdiv` or `tmod` of 64-bit operands | `NULLIF` and `COALESCE` or `CASE`, without `numeric` | The same |
| `strEq`, `strLt`, `strLe` | The operator with `COLLATE pg_catalog."C"` | The operator with `COLLATE BINARY` |
| `strAppend` | `\|\|` | `\|\|` |
| `strCharLen` | `char_length` | `length` |
| `strByteLen` | `octet_length` | `length` of the value as a `BLOB` |
| `ite` | `CASE` | `CASE` |

The rules of `Lower.lean` are written once for the class `SqlAlg`. The first run computes the size of the expression in time linear in the graph, and the second one builds the expression if the size is within the limits. SQL does not share values, so an expression can be exponentially larger than its graph. The functions of `Build`, such as `mux`, `conj`, `equal` and `decided`, simplify conditions for this reason.

### Limits

| Constant | Value | File |
| --- | --- | --- |
| `maxSqlNodes`, `maxSqlDepth`, `maxSqlBytes` | 4096, 200, 65536 | `Sql.lean` |
| `maxParams` | 100 | `Sql.lean` |
| `maxIdentBytes` | 63 | `Ident.lean` |
| `maxIrNodes`, `maxIntervalBits`, `maxStringBytes` | 200000, 4096, 65536 | `Ir.lean` |
| `maxRecursion`, `maxSteps`, `maxDepth` | 1024, 1000000, 20000 | `Machine.lean` |
| `maxExponent` | 1024 | `Domain.lean` |

`maxDepth` bounds the stack, so raise it only with a test of a deep definition. A definition that exceeds a limit is an error with exit code 254, as is any other definition outside the subset.

Raise `generatorVersion` in `Cli.lean` once between two releases when the generated SQL changes.

## Testing

Run these commands from the repository root.

```sh
make -C langs/SQL check
make -C langs/SQL test-core
make -C langs/SQL test-e2e
```

`check` runs every check that needs no database:

- `sql-core-test` checks the graph, the lowering and the printer. `Model.lean` evaluates the generated expressions as each database would, and reports an error for an overflow or a division by 0 in any branch.
- `sql-e2e-test` evaluates the graph of every definition in `Operations.lean` for all its vectors and compares the values with Lean's C backend. It runs the command line for each dialect and mode, with one definition, with several ones and with `--batch`, twice to compare the output. It checks the exit code and the reason of every definition in `Rejected.lean`, and that its output file does not change. Each command is a process of its own, and four run at the same time.
- `sql-oracle` prints the vectors of `Operations.lean` with the values from Lean's C backend as JSON, for a script that compares them with the generated SQL in a database. A 64-bit integer is a decimal string, and a string is UTF-8 in hexadecimal digits. The cases in `known` are computed by hand, so they also check the oracle.
- `check-samples` evaluates the sample orders with Lean's C backend. `check-verify` builds the theorems, compares the files in `generated/` with the output of the generator, and checks that `schema.sqlite.sql` contains them.

`maint/SQL/test-l3.sh` runs the cases of `sql-l3-gen` in PostgreSQL and SQLite. It needs both databases on `PATH`, and a user other than root for PostgreSQL. It starts a server of its own in a temporary directory, with an ICU collation that shows a missing `COLLATE`.

Add a definition to `Operations.lean` and its name to `entries` in `Vectors.lean`; the test fails for a definition without an entry. Add a rejected definition to `Rejected.lean` and its reason to `rejections` in `EndToEndTest.lean`.

When the generated SQL changes, run `make -C langs/SQL/samples generate`, copy the files of `langs/SQL/test-out/samples/` with the extension `.sql` to `langs/SQL/samples/orders/generated/`, and replace the two expressions in `schema.sqlite.sql`.

`docs/sql-guide.md` and `langs/SQL/README.md` show commands, generated SQL and a message. No script compares them, so run their commands in a new directory when one of them changes.

## Publishing

The target is part of the leanfran compiler and has no package of its own, so `Release` sets no version for it and `Publish` has no job for it. A release of the compiler distributes it, and its version is that of `Leanfran/Version.lean`.
