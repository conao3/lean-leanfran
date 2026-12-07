# Python

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for Python: embed Lean 4 blocks with `lean(...)`, expose Lean structures and proof fields as Pydantic v2 validators, and verify Python functions against Lean specifications.

## Install

```sh
uv add leanfran
```

The Python package includes a `leanfran` CLI wrapper that resolves a matching compiler on `PATH` or downloads the verified prebuilt binary on first run (or run `uv run leanfran setup` / `uv run leanfran doctor`; set `LEANFRAN_NO_AUTO_INSTALL=1` to disable automatic downloads).

You can also install the compiler directly (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Or with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`). Generation requires Lean 4.35.0 (`lean` and `lake`) on `PATH`. Generated code runs with only the Python package and Pydantic, without Lean.

## First Lean block

Create `src/myapp/__init__.py` and put this in `src/myapp/pricing.py`:

```python
from leanfran import lean

pricing = lean(
    "pricing",
    r"""
structure Discount where
  percent : Nat
  ok : percent ≤ 100

def applyDiscount (price : Nat) (d : Discount) : Nat :=
  price - price * d.percent / 100

theorem applyDiscount_le (price : Nat) (d : Discount) :
    applyDiscount price d ≤ price := by
  unfold applyDiscount; omega
""",
)
```

Generate the Python module and call it with runtime Pydantic validation:

```sh
uv run leanfran --lang python sync
```

```python
from myapp.pricing import pricing

d = pricing.Discount(percent=20)
assert pricing.apply_discount(100, d) == 80
# pricing.Discount(percent=120) raises ValidationError (fails `ok : percent <= 100`)
```

### Verifying Python functions

Bind a Python function to a Lean specification with `@model(...)` to run deterministic random model tests with shrinking (`check_model`) and prove obligations in `lean/Proofs/`:

```python
from leanfran.verify import model

@model(refines=pricing.applyDiscount)
def fast_apply_discount(price: int, d: pricing.Discount) -> int:
    return price - (price * d.percent) // 100
```

Run `uv run leanfran --lang python check --require proved` to translate the model, check proofs, and write `leanfran.lock`. Commit `src/myapp/_lean/`, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (the workspace lives in `.leanfran/python/workspace`). Configure paths and dependencies in the project file `leanfran.toml`, and run `uv run leanfran --lang python status` in CI without Lean.

## Next steps

- [Full Python guide](https://github.com/conao3/lean-leanfran/blob/master/docs/python-guide.md): Pydantic models, JSON, `@model`, verification, commands, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/blob/master/langs/Python/samples/README.md), including a FastAPI pricing API, word count and step-by-step examples.
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/python-development.md).
