"""``translate``: the ``@model`` functions of a project as Lean, for ``leanfran --lang python check``.

The packages are imported as usual, after ``sync`` placed its generated modules, so the
specifications are the functions of the generated modules. Every function becomes a definition of
``LeanPythonModel.<module>`` with one obligation per label (``<function>.obligation.<label>``); the
proofs in ``lean/Proofs/`` prove ``<function>.proof.<label>``.
"""

import ast
import inspect
import pathlib
import typing

from leanfran import marshal, models, runtime, scan, translate, verify


def model_module(module):
    return ["LeanPythonModel", *module.split(".")]


def function_name(fn):
    return models.dotted([*model_module(fn.__module__), fn.__qualname__])


def plain(name):
    return name.replace("«", "").replace("»", "")


def lean_name_of(spec_fn, label, fn):
    name = getattr(spec_fn, "__lean_name__", None)
    if name is None:
        raise translate.TranslateError(f"the {label} specification is not a function of a lean(...) block", fn)
    return name, getattr(spec_fn, "__lean_module__", None)


def obligations(spec, tfn):
    """The Lean statements of the obligations of one function, by label."""
    fn = spec.fn
    binders = []
    args = []
    for name, ann in tfn.params:
        t = translate.py_type(ann, fn)
        ty = "Nat" if translate.is_nat(ann) else translate.lean_type(t)
        binders.append(f"({translate.lean_ident(name)} : {ty})")
        args.append(translate.lean_ident(name))
    call = f"({tfn.lean_name} {' '.join(args)})"
    a = " ".join(args)
    imports = set()
    pre = ""
    if spec.requires is not None:
        r, m = lean_name_of(spec.requires, "requires", fn)
        imports.add(m)
        pre = f"{r} {a} = true → "
    out = {}

    def wrap(body):
        return f"∀ {' '.join(binders)}, {pre}{body}" if binders else f"{pre}{body}"

    if spec.refines is not None:
        s, m = lean_name_of(spec.refines, "refines", fn)
        imports.add(m)
        ret = getattr(spec.refines, "__annotations__", {}).get("return")
        expected = f"(({s} {a} : Nat) : Int)" if ret == "Nat" else f"({s} {a})"
        out["refines"] = wrap(f"{call} = Except.ok {expected}" if tfn.fails else f"{call} = {expected}")
    for label, e in spec.ensures.items():
        en, m = lean_name_of(e, label, fn)
        imports.add(m)
        out[label] = wrap(f"∀ r, {call} = Except.ok r → {en} {a} r = true" if tfn.fails else f"{en} {a} {call} = true")
    if tfn.ret_nat:
        out["returns_nat"] = wrap(f"∀ r, {call} = Except.ok r → 0 ≤ r" if tfn.fails else f"0 ≤ {call}")
    return out, {i for i in imports if i}


def parts(annotation):
    """The annotation without its constraints, and the alternatives of a union other than None."""
    base, _ = models._strip_annotated(annotation)
    args = models._union_args(base)
    return base, None if args is None else [a for a in args if a is not type(None)]


NUMBERS = (marshal._Nat, marshal._Int, marshal.FinD)


def carries(desc, annotation, ints):
    """Whether every Lean value of the descriptor is a value of the annotation, and converts back to itself."""
    base, rest = parts(annotation)
    if isinstance(desc, marshal.OptionD):
        if (
            rest is None
            or len(rest) == len(typing.get_args(base))
            or isinstance(desc.d, marshal.OptionD | marshal._Unit)
        ):
            return False
        return carries(desc.d, typing.Union[tuple(rest)], ints)  # noqa: UP007
    if isinstance(desc, marshal.NamedD):
        return carries_named(desc.info(), base, rest)
    if typing.get_origin(base) is list:
        return type(desc) is marshal.ListD and carries(desc.d, typing.get_args(base)[0], ints)
    if typing.get_origin(base) is tuple:
        args = typing.get_args(base)
        if not isinstance(desc, marshal.ProdD) or len(args) != 2:
            return False
        return carries(desc.a, args[0], ints) and carries(desc.b, args[1], ints)
    if base is int:
        return isinstance(desc, ints)
    scalars = {bool: marshal._Bool, str: marshal._String, float: marshal._Float, type(None): marshal._Unit}
    return base in scalars and type(desc) is scalars[base]


def carries_named(info, base, rest):
    if isinstance(info, marshal.ModelUnion):
        classes = [d.info().cls for _, d in info.alternatives]
        nested = any(a is not b and issubclass(a, b) for a in classes for b in classes)
        return rest is not None and set(classes) == set(rest) and not nested
    if isinstance(info, marshal.EnumInfo):
        return typing.get_origin(base) is typing.Literal if info.plain else info.cls is base
    if not isinstance(info, marshal.StructInfo) or info.cls is not base:
        return False
    fields = base.model_fields
    return all(f.name in fields and carries(f.desc, fields[f.name].annotation, NUMBERS) for f in info.ctor.fields)


def replaces(spec, tfn):
    """Whether generated code can call the function for its ``refines`` on every argument of the specification."""
    fn = spec.fn
    if spec.refines is None or spec.requires is not None or hasattr(fn, "__wrapped__"):
        return False
    if runtime.lean_py_extern(fn.__module__, fn.__qualname__) is not fn:
        return False
    if any(
        p.kind not in (p.POSITIONAL_ONLY, p.POSITIONAL_OR_KEYWORD) for p in inspect.signature(fn).parameters.values()
    ):
        return False
    lean = getattr(spec.refines, "lean", None)
    params = getattr(lean, "params", None)
    if not isinstance(params, dict) or len(params) != len(tfn.params):
        return False
    exact = [(marshal._Nat,) if translate.is_nat(ann) else (marshal._Int,) for _, ann in tfn.params]
    return carries(lean.result.desc, tfn.hints["return"], NUMBERS) and all(
        carries(t.desc, ann, ints) for t, (_, ann), ints in zip(params.values(), tfn.params, exact, strict=True)
    )


def located(root, spec, error):
    fn = spec.fn
    known = isinstance(error, translate.TranslateError)
    file = (known and error.file) or fn.__code__.co_filename
    line = (known and error.line) or fn.__code__.co_firstlineno
    return {
        "file": scan.relative(root, file),
        "line": line,
        "column": error.column if known else 1,
        "message": error.message if known else f"{type(error).__name__}: {error}",
    }


def calls(tfn, by_name):
    return sorted(
        {
            by_name[n.func.id]
            for stmt in tfn.node.body
            for n in ast.walk(stmt)
            if isinstance(n, ast.Call) and isinstance(n.func, ast.Name) and n.func.id in by_name
        }
    )


def reached(graph, start):
    """What ``graph`` reaches from ``start``, with ``start``, the targets of an edge before its source."""
    out = []
    seen = set()

    def visit(n):
        if n in seen:
            return
        seen.add(n)
        for m in graph.get(n, []):
            visit(m)
        out.append(n)

    for n in start:
        visit(n)
    return out


def translate_module(root, module, ss):
    """The Lean module of the functions of one Python module, or None, and the entries of the functions."""
    errors = {}
    tfns = {}

    def attempt(s, action):
        try:
            return action()
        except Exception as e:
            errors[s.qualname] = located(root, s, e)
            return None

    for s in ss:
        tfn = attempt(s, lambda s=s: translate.Fn(s.fn, function_name(s.fn)))
        if tfn is not None:
            tfns[s.qualname] = tfn
    tr = translate.Translator(list(tfns.values()))
    ids = {s.fn.__name__: s.qualname for s in ss}
    dependencies = {q: [d for d in calls(t, ids) if d != q] for q, t in tfns.items()}
    callers = {}
    for q, deps in dependencies.items():
        for d in deps:
            callers.setdefault(d, []).append(q)

    def part(s, t):
        definition = tr.definition(t)
        obls, imports = obligations(s, t)
        classes = set()
        for _, ann in t.params:
            scan.collect_models(ann, classes)
        scan.collect_models(t.hints["return"], classes)
        props = (f"abbrev {t.lean_name}.obligation.{label} : Prop :=\n  {prop}" for label, prop in obls.items())
        return "\n\n".join([definition, *props]), imports, classes, replaces(s, t)

    parts = {}
    specs = {s.qualname: s for s in ss}
    for q in reached(dependencies, [s.qualname for s in ss]):
        if q not in tfns or any(d in errors for d in reached(dependencies, [q])):
            continue
        made = attempt(specs[q], lambda q=q: part(specs[q], tfns[q]))
        if made is not None:
            parts[q] = made
    defined = [q for q in parts if not any(d in errors for d in reached(dependencies, [q]))]
    entries = []
    for s in ss:
        q = s.qualname
        entry = {"id": q, "model": plain(function_name(s.fn)), "dependencies": dependencies.get(q, [])}
        if q in errors:
            entry["error"] = errors[q]
        elif q in defined and parts[q][3]:
            extern = f"py:{module}#{s.fn.__qualname__}"
            entry["csimp"] = [{"label": "refines", "spec": s.refines.__lean_name__, "extern": extern}]
        entries.append(entry)
    if not defined:
        return None, entries
    imports = {"LeanPythonLib.Py"}.union(*(parts[q][1] for q in defined))
    classes = set().union(*(parts[q][2] for q in defined))
    if classes:
        imports |= {models.dotted(models.models_namespace(m)) for m in models.modules_source(list(classes))}
    return {
        "module": ".".join(model_module(module)),
        "path": pathlib.PurePosixPath(*model_module(module)).with_suffix(".lean").as_posix(),
        "text": "".join(f"import {i}\n" for i in sorted(imports)) + "\n",
        "parts": [{"text": parts[q][0] + "\n\n", "functions": sorted(reached(callers, [q]))} for q in defined],
        "functions": defined,
    }, entries


def translate_project(root, request):
    root = pathlib.Path(root).resolve()
    packages = scan.package_dirs(root, request["config"])
    wanted = {f["id"] for f in request["scan"]["functions"]}
    verify.REGISTRY.clear()
    scan.import_packages(root, packages)
    specs = [s for s in scan.model_specs(packages) if s.qualname in wanted]

    by_module = {}
    for s in specs:
        by_module.setdefault(s.fn.__module__, []).append(s)
    modules = []
    functions = []
    for module, ss in sorted(by_module.items()):
        model, entries = translate_module(root, module, ss)
        if model is not None:
            modules.append(model)
        functions += entries

    aggregates = []
    if modules:
        aggregates.append(
            {
                "module": "LeanPythonModel",
                "path": "LeanPythonModel.lean",
                "text": "".join(f"import {m['module']}\n" for m in modules),
            }
        )
    return {"format": 1, "modules": modules, "aggregates": aggregates, "functions": functions}
