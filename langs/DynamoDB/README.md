# DynamoDB

Generate DynamoDB `ConditionExpression` strings from Lean functions. DynamoDB then checks a rule that you proved in Lean in the same step as the write.

## Install

Install Lean 4.37.1 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). In a checkout of this repository, `nix develop` provides Lean, and `lake build leanfran` builds the compiler in `.lake/build/bin`. The generator does not connect to AWS.

## First Lean module

Create a Lake package with this `lakefile.toml`.

```toml
name = "stock"
defaultTargets = ["Stock"]

[[lean_lib]]
name = "Stock"
```

Write the function in `Stock.lean`. `reserved` is an attribute of the stored item, and `qty` and `limit` come with the request.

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

Lean checks the theorem when Lake builds the package. Name the item attributes with `--attrs` and generate the condition.

```sh
lake build
lake env leanfran --lang dynamodb module generate --module-name Stock \
  --attrs reserved --output-file stock.json
```

`stock.json` has the condition for each case of the request. For a request with `0 < qty` and `qty ≤ limit`, the expression is:

```text
attribute_not_exists(#reserved) OR (attribute_type(#reserved, :v0) AND #reserved >= :v1 AND #reserved <= :v2)
```

The client computes `limit - qty` for `:v2`, because DynamoDB has no arithmetic in conditions. A request with `limit < qty` needs no write.

## Next steps

The [DynamoDB guide](https://github.com/conao3/lean-leanfran/blob/master/docs/dynamodb-guide.md) describes the types, the supported definitions, the JSON format, and the definitions that stop with exit code 254.

The [sample](https://github.com/conao3/lean-leanfran/tree/master/langs/DynamoDB/samples/quota) has a quota counter and versioned records with theorems, and a Python client for boto3. [DynamoDB development](https://github.com/conao3/lean-leanfran/blob/master/docs/dynamodb-development.md) covers the design of the backend.
