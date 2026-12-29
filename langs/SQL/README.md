# SQL

Generate PostgreSQL functions, scalar expressions and `CHECK` constraints from Lean functions. SQLite supports the expression and constraint modes. The generated SQL needs no extension and no runtime.

## Install

Install Lean 4.37.1 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). In a checkout of this repository, `nix develop` provides Lean, and `lake build leanfran` builds the compiler in `.lake/build/bin`. The generator does not connect to a database.

## First Lean module

Create a Lake package with this `lakefile.toml`.

```toml
name = "stock"
defaultTargets = ["Stock"]

[[lean_lib]]
name = "Stock"
```

Write the functions in `Stock.lean`. `canShip` computes with `Int`, so the sum does not overflow.

```lean
namespace Stock

def canShip (stock reserved qty : Int32) : Bool :=
  0 < qty && reserved.toInt + qty.toInt ≤ stock.toInt

theorem canShip_le {stock reserved qty : Int32} (h : canShip stock reserved qty) :
    reserved.toInt + qty.toInt ≤ stock.toInt := by
  simp [canShip] at h
  exact h.2

end Stock
```

Lean checks the theorem when Lake builds the package. Then generate a function for PostgreSQL and a constraint for SQLite.

```sh
lake build
lake env leanfran --lang sql module generate --module-name Stock \
  --dialect postgresql --output-file stock.pg.sql
lake env leanfran --lang sql module generate --module-name Stock \
  --dialect sqlite --mode check --output-file can_ship.sqlite.sql
```

`stock.pg.sql` creates the function `can_ship(stock integer, reserved integer, qty integer)`. `can_ship.sqlite.sql` has a `CHECK` constraint on the columns `stock`, `reserved` and `qty`. Without `--roots`, every public definition of the module becomes a function in PostgreSQL, whose name cannot be that of a built-in function such as `abs`. The `expr` and `check` modes take one definition in either dialect.

## Next steps

The [SQL guide](https://github.com/conao3/lean-leanfran/blob/master/docs/sql-guide.md) describes the types, the supported definitions, the definitions that stop with exit code 254, and the use of the generated SQL in tables.

The [sample](https://github.com/conao3/lean-leanfran/tree/master/langs/SQL/samples/orders) validates and prices orders, with theorems and a table for each database. [SQL development](https://github.com/conao3/lean-leanfran/blob/master/docs/sql-development.md) covers the design of the backend.
