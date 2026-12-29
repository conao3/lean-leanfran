# DynamoDB target

[leanfran](../README.md) | [DynamoDB quick start](../langs/DynamoDB/README.md) | [DynamoDB development](dynamodb-development.md)

Compile Lean functions with a `Bool` result into DynamoDB `ConditionExpression` strings. DynamoDB evaluates the condition and writes the item in one atomic step, so concurrent clients cannot break the rule.

The output is a JSON document that a client in any language can read. It has one expression for each case of the request, and the client computes the values.

The theorems are about the Lean function. The generator is trusted code without a proof, and its tests compare it with Lean's C backend. See [Limits](#limits).

## Install

You need Lean 4.37.1 with Lake and the [leanfran compiler](../README.md#get-started). A repository checkout with Nix provides both:

```sh
git clone https://github.com/conao3/lean-leanfran
cd lean-leanfran
nix develop
```

In the shell that opens, build the compiler and add it to `PATH`:

```sh
lake build -v leanfran
export PATH="$PWD/.lake/build/bin:$PATH"
leanfran --lang dynamodb --version
```

Run the commands below in the same shell, in a new directory outside the checkout. The generator needs only Lean and does not connect to AWS.

## Quick start

Create a Lake package with this `lakefile.toml`:

```toml
name = "stock"
defaultTargets = ["Stock"]

[[lean_lib]]
name = "Stock"
```

Write the function and its theorem in `Stock.lean`:

```lean
namespace Stock

/-- Whether `qty` units can be reserved. The attribute `reserved` does not exist before the first reservation. -/
def canReserve (reserved : Option Nat) (qty limit : Nat) : Bool :=
  0 < qty && reserved.getD 0 + qty ≤ limit

/-- An allowed reservation keeps the total within the limit. -/
theorem canReserve_le {reserved : Option Nat} {qty limit : Nat} (h : canReserve reserved qty limit) :
    reserved.getD 0 + qty ≤ limit := by
  simp [canReserve] at h
  exact h.2

end Stock
```

Name the parameters that are attributes of the stored item with `--attrs`. The others, `qty` and `limit`, are parameters of the request.

```sh
lake build -v
lake env leanfran --lang dynamodb module generate --module-name Stock \
  --attrs reserved --output-file stock.json
```

`stock.json` has 2 branches for `canReserve`. The first one is for requests with `0 < qty` and `qty ≤ limit`:

```json
{
  "when": {
    "op": "and",
    "args": [
      {"op": "lt", "args": [{"const": {"N": "0"}}, {"param": "qty"}]},
      {"op": "le", "args": [{"param": "qty"}, {"param": "limit"}]},
      {
        "op": "lt",
        "args": [
          {"op": "sub", "args": [{"param": "limit"}, {"param": "qty"}]},
          {"const": {"N": "100000000000000000000000000000000000000"}}
        ]
      }
    ]
  },
  "allow": true,
  "conditionExpression": "attribute_not_exists(#reserved) OR (attribute_type(#reserved, :v0) AND #reserved >= :v1 AND #reserved <= :v2)",
  "expressionAttributeNames": {"#reserved": "reserved"},
  "expressionAttributeValues": {
    ":v0": {"ddbType": "S", "expr": {"const": {"S": "N"}}},
    ":v1": {"ddbType": "N", "expr": {"const": {"N": "0"}}},
    ":v2": {"ddbType": "N", "expr": {"op": "sub", "args": [{"param": "limit"}, {"param": "qty"}]}}
  }
}
```

The second one has `"allow": false`. No stored item allows a request with `qty = 0` or `limit < qty`, so the client skips the write.

With `qty = 3` and `limit = 5`, the client sends this call:

```python
dynamodb.update_item(
    TableName="stock",
    Key={"pk": {"S": "item-1"}},
    UpdateExpression="ADD #reserved :qty",
    ConditionExpression="attribute_not_exists(#reserved) OR "
    "(attribute_type(#reserved, :v0) AND #reserved >= :v1 AND #reserved <= :v2)",
    ExpressionAttributeNames={"#reserved": "reserved"},
    ExpressionAttributeValues={
        ":v0": {"S": "N"},
        ":v1": {"N": "0"},
        ":v2": {"N": "2"},
        ":qty": {"N": "3"},
    },
)
```

DynamoDB raises `ConditionalCheckFailedException` if the item does not satisfy the condition. [`client.py`](../langs/DynamoDB/samples/quota/client.py) of the sample evaluates the branches and builds these arguments in Python.

## Command

```sh
lake env leanfran --lang dynamodb module generate --module-name <Name> --attrs <name>,<name> [options]
```

| Option | Meaning |
| --- | --- |
| `--module-name <Name>` | The Lean module. |
| `--attrs <name>,<name>` | The parameters that are attributes of the stored item. Required without `--batch`. |
| `--roots <Name> ...` | The definitions. The default is every public definition of the module with a `Bool` result. |
| `--namespace <Name>` | Namespace prefix stripped from condition names. The default is the module name. |
| `--output-file <path>` | The output file. The default is the standard output. |
| `--batch <file>` | Run the jobs of a JSON array. |
| `--import <Name> ...`, `--search-path <dir> ...` | More modules and directories of `.olean` files. Write several values after one flag. |
| `--output json\|text` | The format of the summary. The default is `json`. |

`--attrs` applies to all definitions of the command. Each name must be a parameter of at least one of them, and a definition can have some of the names. A parameter that `--attrs` does not name is a request parameter.

The names of the attributes in the table are those of the Lean parameters. Write a name that is no Lean identifier in `«»`, such as `«data-type»`, and pass `data-type` in `--attrs`.

A batch file has a job for each output:

```json
[
  {"module": "Stock", "attrs": ["reserved"], "output_file": "stock.json"},
  {"module": "Orders", "roots": ["Orders.canPay"], "attrs": ["status", "version"], "output_file": "orders.json"}
]
```

A job accepts the keys `module`, `roots`, `namespace`, `output_file` and `attrs`. A `[[generate]]` table of `leanfran.toml` with `lang = "dynamodb"` runs the same jobs, as the [generation guide](generate-guide.md#names-and-files) shows.

| Exit code | Meaning |
| --- | --- |
| 0 | The output is complete. |
| 252 | The arguments or the batch file are invalid, for example without `--attrs`. |
| 254 | The generator rejects a definition, a name in `attrs` is invalid, or the module does not exist. |
| 255 | Another error, for example when the generator cannot write the output file. |

With exit code 254 the job writes nothing and keeps an existing output file. The message names each rejected definition with the reason.

## Types

The result is a `Bool`. A parameter has one of these types:

| Lean | DynamoDB type | Values of an item attribute |
| --- | --- | --- |
| `Bool` | `BOOL` | `true` and `false` |
| `String` | `S` | Every string |
| `Nat` | `N` | Numbers from 0 |
| `Int` | `N` | Every number |
| `Int8` to `Int64`, `UInt8` to `UInt64` | `N` | The range of the type |
| An inductive type whose constructors have no arguments | `S` | The name of a constructor, such as `active` for `Status.active` |
| `Option` of one of these | The same type | The attribute does not exist for `none` |
| A nonrecursive structure | `M` | A map of field names to attribute values |

### Nested attributes

Use a nonrecursive structure with named fields to describe a DynamoDB map. For example:

```lean
structure Limits where
  remaining : Nat

def fits (stock : Limits) (order : Limits) : Bool :=
  order.remaining ≤ stock.remaining
```

With `--attrs stock`, store `{"stock": {"M": {"remaining": {"N": "4"}}}}` and pass the request as `**{"order.remaining": 2}` to the Python client. The document lists scalar fields in declaration order. Use the exact names in `requestParams` as keys.

The expression checks `attribute_type(#stock, :v0)` with `:v0` bound to `{"S": "M"}` before testing `#stock.#remaining`. Every parent must be a map, even when its fields are optional. A single attribute named `stock.remaining` uses one placeholder mapped to the entire name. Resolve each placeholder separately without splitting its mapped name on dots.

The condition is false if an attribute of the function has a value outside its type. This holds for a missing attribute without `Option`, for a value of another DynamoDB type, for a number outside the range, and for an unknown name of a constructor. It also holds for an attribute that the function does not use.

Each expression therefore tests the types with `attribute_type`, which is false for a missing attribute. The operators `NOT` and `<>` alone would accept such an item.

DynamoDB has no test for whole numbers. Store only integers in attributes with a type of this table, because a condition compares a stored `1.5` as the number that it is.

## Conditions of a request

DynamoDB cannot add, subtract or call a function in a condition. The generator divides the work:

- An expression on request parameters alone runs in the client. It becomes the `when` of a branch or the `expr` of a value.
- A comparison of an attribute with the request keeps the attribute on the left and moves the other terms to the client. `reserved + qty ≤ limit` becomes `#reserved <= :v`, where the client computes `limit - qty`.
- A `Nat` cannot be negative, so `reserved + qty ≤ limit` is false for `limit < qty`. That case is a branch of its own.

An `Option` parameter of the request also makes branches. This condition creates a record without an expected version, and replaces a known version otherwise:

```lean
def writeCondition (pk : Option String) (version : Option Nat) (expected : Option Nat) : Bool :=
  match expected with
  | none => pk.isNone
  | some v => version == some v
```

With `--attrs pk,version` it has 2 branches, one for each case of `expected`.

## JSON format

The file has the format `leanfran.dynamodb.v1`:

| Key | Value |
| --- | --- |
| `format` | `"leanfran.dynamodb.v1"` |
| `generator` | The version of the generator |
| `module` | The Lean module |
| `conditions` | One object for each definition |

A condition has these keys:

| Key | Value |
| --- | --- |
| `name` | The name of the definition without its namespace |
| `leanName` | The full name of the definition |
| `itemAttributes` | The attributes of the stored item, in the order of the Lean parameters |
| `requestParams` | The other parameters, in their order |
| `branches` | The cases of the request |

An entry of `itemAttributes` and `requestParams` has the `name`, the `leanType` such as `"Option Nat"`, the `ddbType` (`"N"`, `"S"` or `"BOOL"`), and `optional`, which is `true` for an `Option`.

The CLI summary lists `data.metrics` in the same order as `data.branches`. Each condition reports `maxExpressionBytes` (UTF-8), `maxOperators`, and the first zero-based branch index for each maximum in `maxExpressionBytesBranch` and `maxOperatorsBranch`. A null expression contributes zero. `requestNodes` counts all nodes in the emitted `when` and value expressions across branches, counting each value placeholder once per branch.

A branch has these keys:

| Key | Value |
| --- | --- |
| `when` | An expression on the request with a Boolean value |
| `allow` | `false` if no stored item allows the request |
| `conditionExpression` | The `ConditionExpression`, or `null` if the stored item has no part in the decision |
| `expressionAttributeNames` | The `ExpressionAttributeNames`, which also cover the reserved words of DynamoDB |
| `expressionAttributeValues` | For each placeholder, the `ddbType` of the value and the `expr` that computes it |

### Using a branch

Check first that each value of the request belongs to the `leanType` of its parameter. The theorems say nothing about other values: a negative `qty` for a `Nat` would allow a write above the limit. `client.py` raises an error for a number outside the range.

1. Evaluate the `when` of each branch with the parameters of the request. At most one of them is true.
2. If none is true, deny the write. The request needs a number of more than 38 digits, which DynamoDB cannot compare.
3. If `allow` is `false`, deny the write.
4. If `conditionExpression` is `null`, write without a condition. This happens only for a definition without item attributes.
5. Otherwise evaluate each `expr`, wrap the value in its `ddbType`, and send the expression with both maps. Numbers are strings in `{"N": "2"}`.

Every placeholder of the maps occurs in the expression. You can add your own names and values for an `UpdateExpression`, except for value placeholders of the form `:v0`.

### Query and Scan filters

Select a branch as for a write. If the client denies the request, return no items without reading the table. For an allowed branch with a condition, use the same names and evaluated values with `FilterExpression`. For example, given the boto3 arguments from `client.condition_arguments` for the stock example:

```python
options = dict(arguments)
if "ConditionExpression" in options:
    options["FilterExpression"] = options.pop("ConditionExpression")
page = dynamodb.scan(TableName="stock", **options)

query = dict(options)
query["ExpressionAttributeNames"] = {**options.get("ExpressionAttributeNames", {}), "#pk": "pk"}
query["ExpressionAttributeValues"] = {**options.get("ExpressionAttributeValues", {}), ":pk": {"S": "item-1"}}
page = dynamodb.query(TableName="stock", KeyConditionExpression="#pk = :pk", **query)
```

Choose unused placeholders for the key condition. A Query filter cannot reference the partition key or sort key. DynamoDB applies filters after reading a page. Follow `LastEvaluatedKey` even when the page has no matches. A filter does not protect a subsequent write.

### Expressions on the request

An expression has one of these forms:

| Node | Value |
| --- | --- |
| `{"param": "qty"}` | The parameter of the request |
| `{"const": {"N": "5"}}` | A constant in the form of an attribute value: `N` has a decimal string, `S` a string, and `BOOL` a Boolean |
| `{"op": "<name>", "args": [...]}` | An operation on the values of its arguments |

Integers have no limit, so use a type with arbitrary precision. The value of an enumeration is the name of its constructor.

| Operations | Arguments | Value |
| --- | --- | --- |
| `and`, `or` | 2 or more Booleans | The connective |
| `not` | 1 Boolean | The negation |
| `eq`, `ne` | 2 values of one type | Whether they are equal or different |
| `lt`, `le` | 2 integers or 2 strings | The order; strings compare by code points |
| `add`, `sub`, `mul`, `min`, `max` | 2 integers | The exact result |
| `neg` | 1 integer | The number with the other sign |
| `tdiv`, `tmod` | 2 integers | The quotient rounded toward 0, and its remainder |
| `ediv`, `emod` | 2 integers | The quotient whose remainder is not negative, and that remainder |
| `wrap` | 1 integer, with the keys `bits` and `signed` | The low `bits` bits as an unsigned or a two's complement number |
| `concat` | 2 strings | The concatenation |
| `length` | 1 string | The number of code points |
| `utf8_byte_size` | 1 string | The number of bytes in UTF-8 |
| `starts_with` | 2 strings | Whether the first one starts with the second one |
| `isSome` | 1 `param` | Whether the optional parameter is present |
| `getD` | 1 `param` and a constant | The optional parameter, or the constant if it is absent |
| `ite` | 1 Boolean and 2 values | The second argument if the first one is true, and the third one otherwise |

A quotient by 0 is 0, and a remainder by 0 is the dividend, as in Lean. The schema in [`maint/DynamoDB/schema.json`](../maint/DynamoDB/schema.json) describes the whole document.

## Supported definitions

The generator evaluates a definition with unknown parameters. A definition can use helper functions, structures and types of its own inside, as long as its parameters have the types above.

An item attribute can occur in these places:

- `Bool`: every Boolean operation, `if` and `match`.
- Numbers: `==`, `!=`, `<`, `≤`, `>`, `≥`, `min` and `max`, after adding or subtracting an expression on the request. A comparison of 2 attributes with each other has no other terms.
- `String`: comparisons with the request or another attribute, `isEmpty`, and `startsWith` or `isPrefixOf` with a prefix of the request.
- Enumerations: `==`, `!=` and `match`.
- `Option`: `isNone`, `isSome`, `getD`, `all`, `any`, `map`, `==` and `match`.

A fixed-width operation on an attribute must not wrap. `reserved.toNat + qty.toNat ≤ limit.toNat` on `UInt32` is exact, while the generator rejects `reserved + qty ≤ limit` on `UInt32`.

An expression on the request alone can use all operations of the table above, also `*`, `/`, `%` and fixed-width arithmetic that wraps. Loops and recursion need a constant bound, such as `(List.range 4).any`.

## Rejected definitions

A definition outside the subset stops with exit code 254 and a reason. For example, `def Even.isEven (n : Nat) : Bool := n % 2 == 0` in the module `Even` prints:

```text
leanfran: Even: Even.isEven: uses a remainder of an item attribute, which a condition of DynamoDB cannot compute
```

| Rejected | Use instead |
| --- | --- |
| `a + b ≤ limit` with 2 attributes, `a * 2 == r`, `a / 2`, `a % 2` | A stored attribute with the computed value |
| Fixed-width arithmetic on an attribute that may wrap | `Nat` or `Int`, or `toNat` and `toInt` before the operation |
| `++`, `length` and `utf8ByteSize` on an attribute | `startsWith`, `isEmpty` or a stored numeric attribute |
| `endsWith`, characters and positions of strings, `toString` of a number | Comparisons and `startsWith` |
| `Float`, `USize`, `ISize`, `Char`, `BitVec` | `Int`, `Nat` or `String` |
| Recursive structures, arrays, lists, functions, proofs and type parameters as parameters | One parameter for each attribute |
| A result that is not a `Bool` | `decide` for a proposition |
| Bitwise operations and shifts | `/`, `%` and `*` by powers of 2 on the request |
| Recursion whose bound depends on a parameter, `partial` functions | A constant bound |
| `panic!`, `Option.get!`, `sorry`, `unsafe`, `opaque`, and axioms other than `propext`, `Quot.sound` and `Classical.choice` | A total definition |
| `extern`, `implemented_by` and `csimp` replacements of your own functions, also with `@[local csimp]` | The plain definition |

The check includes a value that the result does not use, because Lean evaluates an argument before a call. The generator rejects a definition with an unused `panic!` or `partial` call.

## Sample

[`langs/DynamoDB/samples/quota`](../langs/DynamoDB/samples/quota) has a counter with a quota and versioned records:

- `Quota.lean` has `allowQuotaAdd` and `writeCondition`. Its theorems state that an allowed addition stays within the quota, and that a write replaces only the expected version.
- `generated/quota.json` is the output of the generator.
- `client.py` evaluates the branches and builds the arguments of boto3. It has no dependency and works with every generated file.
- `repository.py` writes with `update_item` (`ADD ops_count :delta`) and `put_item`.

In a checkout, `nix develop .#dynamodb -c make -C langs/DynamoDB check-samples check-verify` builds the proofs, runs the writes in [moto](https://github.com/getmoto/moto), and compares `generated/quota.json` with the output of the generator.

## Limits

- The generator has no proof of its own. Its tests compare each branch with Lean's C backend, in an evaluator for typed attribute values and in conditional writes to moto. `maint/DynamoDB/test-aws-live.py` runs the same comparison in a table of your AWS account.
- DynamoDB stores numbers with 38 digits. A branch needs every number that it compares to be less than 10^38 in absolute value, and the client denies a request beyond that even if Lean allows it.
- An expression has at most 4096 bytes and 300 operators and functions, which are limits of DynamoDB. `IN` takes 100 values, so an enumeration has at most 100 constructors. The name of an attribute has at most 255 bytes.
- A definition has at most 256 cases of the request before the generator merges equal ones, 4096 tests of the item, and 8192 nodes in its request expressions.
- DynamoDB's `size` function counts UTF-16 code units on a string, so neither `String.length` nor `String.utf8ByteSize` on an item attribute has a translation. Both operations work on request parameters.
- The generator unrolls recursion up to 1024 nested calls and caps exponents at 1024.
- Map paths allow up to 32 dereferences. Use concrete structures without type parameters and with at least one field. Only scalar fields can be optional. List indexing is unsupported.
- The same condition can serve as a write condition or a read filter. Supply key conditions, updates and transactions in the client.
