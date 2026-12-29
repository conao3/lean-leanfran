# DynamoDB development

The [DynamoDB guide](dynamodb-guide.md) describes the types, the supported definitions, the command, the JSON format and the limits for users.

## Layout

- `langs/DynamoDB/LeanDynamo/Ir.lean` is the graph of typed, total operations. Each node has a range with optional bounds, built on `Leanfran.Synth.Interval`, and a flag that tells whether it depends on the stored item.
- `langs/DynamoDB/LeanDynamo/Domain.lean` holds the table of primitives, the reasons for rejected functions, and the opaque types.
- `langs/DynamoDB/LeanDynamo/Machine.lean` connects `Leanfran/Synth/Machine.lean` to the graph.
- `langs/DynamoDB/LeanDynamo/Analyze.lean` maps the parameters of a definition to attributes and request parameters, calls the machine, and runs `Leanfran/Synth/Audit.lean`.
- `langs/DynamoDB/LeanDynamo/Condition.lean` turns the result node into a formula of tests, adds the tests of the types, and divides the formula into the cases of the request.
- `langs/DynamoDB/LeanDynamo/Emit.lean` prints the expressions and the JSON document, and checks the limits of DynamoDB. `langs/DynamoDB/LeanDynamo/Cli.lean` holds the command line.
- `langs/DynamoDB/LeanDynamoDevMain.lean` is `leanfran-dynamodb-dev`, the command line of this target alone. The samples use it by default, so they do not build the other backends.
- `langs/DynamoDB/LeanDynamoTest/` has the test definitions (`Operations.lean`), their vectors (`Oracle.lean`, `OracleMain.lean`), the rejected definitions (`Rejected.lean`), the checks of the table and the names (`CoreTest.lean`), and the oracle of the sample (`SamplesMain.lean`).
- `langs/DynamoDB/samples/quota/` is a Lake package with proofs, the committed output in `generated/`, and a Python client.
- `maint/DynamoDB/` has the JSON Schema, the strict evaluator and the scripts of the tests.

## Conventions

The scope is `ConditionExpression`. DynamoDB is a synthesis target like SQL and Verilog: it is not one of the `BACKENDS` of the root Makefile, it has no runtime, embedded blocks, `sync`, `check` and `status`, and it has no `[embed]` table in `leanfran.toml`. `[[generate]]` generates JSON files from a Lake package.

The output is JSON, which has no comments, so it has no line of `Leanfran/Header.lean`. The keys `format`, `generator` and `module` identify it.

### Evaluation

The input is `ConstantInfo.type` and `ConstantInfo.value?`, the definitions that the kernel checked. The machine and the audit are those of the SQL target, and [SQL development](sql-development.md#evaluation) describes both. An enumeration has one alternative for each constructor, whose condition compares the text of the attribute with the name.

`String.startsWith` takes a pattern of any type with a `ForwardPattern` instance. `Machine.startsWith` accepts only the instance of Lean for `String`, whose name is in `Domain.stringPattern`. The core test fails if the name does not exist in a new version of Lean.

### Formulas

A formula has no negation. `Cond.lower` passes the wanted value down, and each test has an opposite: `<=` becomes `>`, and a set of constructors becomes the others. `begins_with` is the only test that needs `NOT`.

`Cond.numbers` isolates the attribute. It moves request terms to the other side, flips the comparison under a negation, and divides `min`, `max` and conditionals into cases. A term that still depends on an attribute has no translation.

For an attribute without negative values, `Cond.number` adds a comparison of the request with 0. The client then decides `a + req <= rhs` for `rhs < req`, and never sends a negative number.

### Types of the item

`Cond.closed` makes the formula false for an item outside the types. The test `typed` stands for `attribute_type` with the range or the names, and `absent` for `attribute_not_exists`. In a disjunction with the case of a missing attribute, the test goes into the other cases.

Keep these rules when you change a formula:

- `attribute_type` stays in front of every other test of the attribute, except in a case for a missing one. DynamoDB compares an attribute only with its own type.
- The range of the type disappears only next to a test that implies it, such as `=` with a natural number. `Emit.bounds` decides this.
- The payload of an absent parameter is 0, `""`, `false` or the first constructor. A formula must not depend on it.

### Cases of the request

`Cond.cases` takes the first request node of a formula, and rewrites the rest with the value true and with the value false. It repeats this until each formula depends on the item only, then joins the cases with equal formulas. The `when` nodes exclude each other.

`Emit.bounded` adds the bound of 38 digits to a `when` for each value whose range is not known to be within it. The client denies any request that no `when` accepts, so the bound can only deny a write.

### Limits

| Limit | Value | Constant |
| --- | --- | --- |
| Bytes of an expression | 4096 | `Emit.maxExpressionBytes` |
| Operators and functions of an expression | 300 | `Emit.maxOperators` |
| Nodes of the request expressions of a definition | 8192 | `Emit.maxRequestNodes` |
| Cases of the request | 256 | `Cond.maxCases` |
| Tests while building a formula | 4096 | `maxTests` |
| Constructors of an enumeration | 100 | `maxConstructors` |
| Bytes of the name of an attribute | 255 | `maxAttributeBytes` |

## Testing

`make test-dynamodb` at the root runs all checks in the `.#dynamodb` shell, which has boto3, moto and jsonschema. Set `LEANFRAN_COMPILER_BUILT=1` to use the compiler in `.lake/build/bin` without a build. The tests need no AWS account.

| Target of `langs/DynamoDB/Makefile` | Check |
| --- | --- |
| `test-core` | The primitives exist with the types of the table, and the ranges, the names and the JSON printer have the expected results. |
| `test-diff` | The conditions of `Operations.lean` agree with Lean's C backend. |
| `test-determinism` | 2 runs, a batch and `[[generate]]` give the same bytes, and invalid tables exit with 254. |
| `check-samples` | The sample writes to moto, and its conditions agree with Lean's C backend. |
| `check-verify` | The committed output of the sample is up to date, and its proofs have no `sorry`. |
| `check-cli` | Each definition of `Rejected.lean` exits with 254 and its reason, and writes no file. |

`dynamodb-oracle` computes the expected results in compiled Lean code, for combinations of small values and for random ones. `maint/DynamoDB/vectors.py` adds items with missing attributes, other DynamoDB types and numbers outside the range, for which the condition must be false. `run-diff.py` compares every vector in `strict_eval.py`, and about 4000 of them in conditional writes to moto.

`strict_eval.py` shares no code with the generator. It keeps the types of attribute values apart and reports the errors of DynamoDB for unused placeholders, redundant parentheses and operands of a wrong type. DynamoDB's `size` function counts UTF-16 code units on a string, matching neither `String.length` nor `String.utf8ByteSize`, so the generator rejects both on item attributes.

Add a definition to `Operations.lean` and `Oracle.lean` for each new operation, and one to `Rejected.lean` with its reason in `test-reject.sh` for each new limit.

### Amazon DynamoDB

`maint/DynamoDB/test-aws-live.py` runs the vectors in a real table. It takes the credentials of boto3 and is not a part of `make test-dynamodb`.

```sh
nix develop .#dynamodb -c make -C langs/DynamoDB build
nix develop .#dynamodb -c maint/DynamoDB/test-aws-live.py --create-ephemeral-table --region us-east-1
```

`--create-ephemeral-table` creates a table with on-demand capacity and deletes it at the end, also after a failure. `--table <name>` uses an existing table whose only key is a string, and deletes the items that the script wrote. The default of about 4000 vectors takes up to 8000 writes; `--vectors` changes the number.

`test-diff` runs this script against moto, so that `make test-dynamodb` covers its table handling and its cleanup.

## Publishing

The target is part of the `leanfran` compiler and has no package of its own. `Release` runs `make test-dynamodb` on the tag. Raise `generatorVersion` in `LeanDynamo/Cli.lean` once between 2 releases when the generated file of an unchanged definition changes, and commit the new `generated/quota.json` of the sample.
