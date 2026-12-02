"""Translation of a typed, pure Python function into a Lean definition (``leanfran check``).

The body becomes Lean ``do`` notation, which has Python's statements: ``let mut`` for local
variables, ``for``/``while`` with ``break``/``continue``, ``if``, early ``return``. A function that
may fail (indexing, ``//``, ``%``, ``raise``, ``while``, or a call of such a function) returns
``Py.M α`` (``Except Py.Exc α``); the others return ``α`` through ``Id.run do``. Python's ``int``
is ``Int``; a ``Nat`` parameter is converted to ``Int`` on entry.

Every expression has a type descriptor, and an operation is translated only for the types whose Lean
operation returns Python's value. A variable is in scope in the block of its first assignment, as in
Lean. A list is updated in place only while no other name reaches it.
"""

import ast
import builtins
import inspect
import textwrap
import types
import typing

from pydantic import BaseModel

from leanfran import models
from leanfran.types import Nat


class TranslateError(Exception):
    def __init__(self, msg, fn=None, node=None):
        self.message = msg
        self.file = None
        self.line = None
        self.column = 1
        where = ""
        if fn is not None:
            located = node is not None and hasattr(node, "lineno")
            self.file = fn.__code__.co_filename
            self.line = fn.__code__.co_firstlineno + (node.lineno - 1 if located else 0)
            if located:
                first = inspect.getsourcelines(fn)[0][0]
                self.column = node.col_offset + 1 + len(first) - len(first.lstrip())
            where = f"{self.file}:{self.line}: "
        super().__init__(f"{where}{msg}")


BUILTINS = {name: getattr(builtins, name) for name in ("abs", "len", "max", "min", "range", "sum")}

INT, BOOL, STR, FLOAT, NONE = "int", "bool", "str", "float", "none"
EMPTY = ("list", None)
NO_VALUE = ("opt", None)


def py_type(t, fn):
    """A small type descriptor of a Python annotation."""
    if t is Nat or (typing.get_origin(t) is typing.Annotated and typing.get_args(t)[0] is int):
        return INT
    if t is int:
        return INT
    if t is bool:
        return BOOL
    if t is str:
        return STR
    if t is float:
        return FLOAT
    if t is type(None) or t is None:
        return NONE
    origin = typing.get_origin(t)
    args = typing.get_args(t)
    if origin is list:
        return ("list", py_type(args[0], fn))
    if origin is tuple and args and Ellipsis not in args:
        return ("tuple", tuple(py_type(a, fn) for a in args))
    if origin in (typing.Union, types.UnionType) and type(None) in args and len(args) == 2:
        return ("opt", py_type(next(a for a in args if a is not type(None)), fn))
    if isinstance(t, type) and issubclass(t, BaseModel):
        return ("model", t)
    raise TranslateError(f"unsupported type {t!r}", fn)


def is_list(t):
    return isinstance(t, tuple) and t[0] == "list"


def is_tuple(t):
    return isinstance(t, tuple) and t[0] == "tuple"


def has_list(t):
    """Whether a value of the type can hold a list that its function can reach."""
    if not isinstance(t, tuple) or t == NO_VALUE:
        return False
    if t[0] == "tuple":
        return any(has_list(a) for a in t[1])
    if t[0] == "opt":
        return has_list(t[1])
    return True


def has_equality(t):
    """Whether Python's ``==`` inside a container of the type is the equality of the Lean values.

    A container compares its elements by identity first, so a NaN equals itself; a model has the
    ``__eq__`` of its class."""
    if t in (INT, BOOL, STR):
        return True
    if not isinstance(t, tuple):
        return False
    if t[0] == "tuple":
        return all(has_equality(a) for a in t[1])
    return t[0] in ("list", "opt") and (t[1] is None or has_equality(t[1]))


def has_order(t):
    """Whether the Lean order of the type is Python's ``<``."""
    if t in (INT, BOOL, STR):
        return True
    return is_list(t) and (t[1] is None or has_order(t[1]))


def type_name(t):
    if t == NO_VALUE:
        return "None"
    if not isinstance(t, tuple):
        return {NONE: "None"}.get(t, t)
    if t[0] == "list":
        return "list" if t[1] is None else f"list[{type_name(t[1])}]"
    if t[0] == "tuple":
        return f"tuple[{', '.join(type_name(a) for a in t[1])}]"
    if t[0] == "opt":
        return f"{type_name(t[1])} | None"
    return t[1].__name__


def lean_type(t):
    if t == INT:
        return "Int"
    if t == BOOL:
        return "Bool"
    if t == STR:
        return "String"
    if t == FLOAT:
        return "Float"
    if t == NONE:
        return "Unit"
    kind = t[0]
    if kind == "list":
        return f"(List {lean_type(t[1])})"
    if kind == "tuple":
        return "(" + " × ".join(lean_type(a) for a in t[1]) + ")"
    if kind == "opt":
        return f"(Option {lean_type(t[1])})"
    return models.class_name(t[1])


def is_nat(annotation):
    if annotation is Nat:
        return True
    if typing.get_origin(annotation) is typing.Annotated:
        import annotated_types as at

        base, *meta = typing.get_args(annotation)
        return base is int and any(isinstance(m, at.Ge) and m.ge >= 0 for m in meta)
    return False


def to_int(annotation, metadata, cls, name):
    """The Lean function that converts the `Nat`s of a field's value to `Int`s, or None when there are none."""
    base, inner = models._strip_annotated(annotation)
    if base is int:
        lean, _ = models.lean_field_type(base, [*metadata, *inner], models.Context(cls), name)
        return "fun (n : Nat) => (n : Int)" if lean == "Nat" else None
    if isinstance(base, type) and issubclass(base, BaseModel):
        return None
    parts = [to_int(a, (), cls, name) for a in typing.get_args(base)]
    if not any(parts):
        return None
    if typing.get_origin(base) is tuple:
        names = [f"x{i}" for i in range(len(parts))]
        items = [x if f is None else f"({f}) {x}" for x, f in zip(names, parts, strict=True)]
        lean = models.lean_type(base, models.Context(cls), name)
        return f"fun (({', '.join(names)}) : {lean}) => ({', '.join(items)})"
    f = next(f for f in parts if f is not None)
    return f"{'List' if typing.get_origin(base) is list else 'Option'}.map ({f})"


def field(obj, name, fn, node):
    """The value of a field of a model."""
    cls = obj.type[1]
    f = cls.model_fields.get(name)
    if f is None:
        raise TranslateError(f"{cls.__name__} has no field {name}", fn, node)
    hidden = hidden_fields(cls)
    if name in hidden or "__getattribute__" in hidden:
        raise TranslateError(f"{cls.__name__}.{name} is not read from the field", fn, node)
    t = py_type(f.annotation, fn)
    src = f"{obj.src}.{models.ident(name)}"
    try:
        convert = to_int(f.annotation, f.metadata, cls, name)
    except models.ModelError as e:
        raise TranslateError(str(e), fn, node) from None
    if convert is not None:
        src = f"({src} : Int)" if t == INT else f"({convert} {src})" if convert[:3] != "fun" else f"(({convert}) {src})"
    return Expr(src, t, obj.fails)


def assigned_names(stmts):
    """The names that the statements bind in the function's scope."""
    names = set()

    class Visitor(ast.NodeVisitor):
        def visit_Name(self, node):
            if isinstance(node.ctx, ast.Store | ast.Del):
                names.add(node.id)

        def visit_comprehension(self, node):
            self.visit(node.iter)
            for cond in node.ifs:
                self.visit(cond)

    for s in stmts:
        Visitor().visit(s)
    return names


def breaks(stmts):
    """Whether a ``break`` in the body of a loop ends this loop."""
    for s in stmts:
        if isinstance(s, ast.Break):
            return True
        if isinstance(s, ast.If) and (breaks(s.body) or breaks(s.orelse)):
            return True
    return False


class Fn:
    """A function to translate: its signature and the names Lean knows it by."""

    def __init__(self, fn, lean_name):
        self.fn = fn
        self.lean_name = lean_name
        if not isinstance(fn, types.FunctionType):
            raise TranslateError("not a function")
        if hasattr(fn, "__wrapped__"):
            raise TranslateError("a decorator below @model wraps the function", fn)
        if fn.__code__.co_freevars:
            raise TranslateError(f"the function uses {fn.__code__.co_freevars[0]} of an outer function", fn)
        for part in (*fn.__module__.split("."), *fn.__qualname__.split(".")):
            if part in RESERVED:
                raise TranslateError(f"the name {part} is used by the translation", fn)
        try:
            self.hints = typing.get_type_hints(fn, include_extras=True)
        except Exception as e:  # noqa: BLE001
            raise TranslateError(f"the annotations do not evaluate: {type(e).__name__}: {e}", fn) from None
        sig = inspect.signature(fn)
        self.params = []
        for p in sig.parameters.values():
            if p.kind in (p.VAR_POSITIONAL, p.VAR_KEYWORD):
                raise TranslateError(f"unsupported parameter {p}", fn)
            if p.name not in self.hints:
                raise TranslateError(f"parameter {p.name} of {fn.__qualname__} has no type annotation", fn)
            self.params.append((p.name, self.hints[p.name]))
        self.positional = all(p.kind is not p.KEYWORD_ONLY for p in sig.parameters.values())
        if "return" not in self.hints:
            raise TranslateError(f"{fn.__qualname__} has no return annotation", fn)
        self.ret = py_type(self.hints["return"], fn)
        self.ret_nat = is_nat(self.hints["return"])
        try:
            tree = ast.parse(textwrap.dedent(inspect.getsource(fn)))
        except (OSError, SyntaxError) as e:
            raise TranslateError(f"no source: {e}") from None
        self.node = next((n for n in tree.body if isinstance(n, ast.FunctionDef)), None)
        if self.node is None:
            raise TranslateError("not a `def` statement", fn)
        loops = [n.target for n in ast.walk(self.node) if isinstance(n, ast.comprehension)]
        self.items = assigned_names(loops)
        self.locals = assigned_names(self.node.body) | self.items | {name for name, _ in self.params}
        self.fails = None

    def global_value(self, name, node):
        """The object that the global name refers to in the function."""
        if name in self.locals:
            raise TranslateError(f"the local variable {name} is called", self.fn, node)
        if name.startswith("__") and not name.endswith("__") and "." in self.fn.__qualname__:
            raise TranslateError(f"the name {name} in a class", self.fn, node)
        if name in self.fn.__globals__:
            if name in rebound_names(self.fn.__code__.co_filename):
                raise TranslateError(f"a function of the module assigns the global name {name}", self.fn, node)
            return self.fn.__globals__[name]
        return self.fn.__builtins__.get(name)

    def called(self):
        """The functions of the module that the function calls by name."""
        found = []
        for stmt in self.node.body:
            for n in ast.walk(stmt):
                if isinstance(n, ast.Call) and isinstance(n.func, ast.Name) and n.func.id not in self.locals:
                    g = self.fn.__globals__.get(n.func.id)
                    if isinstance(g, types.FunctionType):
                        found.append(g)
        return found

    def is_builtin(self, e, name):
        return (
            isinstance(e, ast.Call)
            and isinstance(e.func, ast.Name)
            and e.func.id == name
            and self.global_value(name, e) is BUILTINS[name]
        )


_REBOUND = {}


def rebound_names(file):
    """The names of the ``global`` statements of a file."""
    if file not in _REBOUND:
        try:
            with open(file, encoding="utf-8") as f:
                tree = ast.parse(f.read())
        except (OSError, SyntaxError, ValueError):
            tree = ast.Module([], [])
        _REBOUND[file] = {n for node in ast.walk(tree) if isinstance(node, ast.Global) for n in node.names}
    return _REBOUND[file]


def hidden_fields(cls):
    """The fields of a model that an attribute of the class hides, and ``__getattribute__`` of the class."""
    hidden = [n for n in cls.model_fields if any(n in vars(c) for c in cls.__mro__)]
    if any("__getattribute__" in vars(c) for c in cls.__mro__ if c not in (BaseModel, object)):
        hidden.append("__getattribute__")
    return hidden


def global_names(fn):
    """What the global names of a function refer to."""
    found = {}
    for name in sorted(set(fn.__code__.co_names)):
        if name in fn.__globals__:
            v = fn.__globals__[name]
            if isinstance(v, types.FunctionType) and hasattr(v, "__lean_model__"):
                found[name] = v.__lean_model__.qualname if v.__lean_model__.fn is v else "function"
            elif isinstance(v, type) and issubclass(v, BaseException):
                found[name] = f"{v.__module__}.{v.__qualname__}"
            elif BUILTINS.get(name) is not v:
                found[name] = type(v).__name__
            if name in rebound_names(fn.__code__.co_filename):
                found[name] = f"global {found.get(name)}"
        elif name in BUILTINS and fn.__builtins__.get(name) is not BUILTINS[name]:
            found[name] = type(fn.__builtins__.get(name)).__name__
    return found


class Expr(typing.NamedTuple):
    src: str
    type: object
    fails: bool = False


NATURAL = "a Nat argument that is not a literal, len(), abs(), a Nat parameter or a Nat field"
CALLS = "unsupported call (only len, abs, min, max, sum and @model functions of the module)"
ORDER = {ast.Lt: "<", ast.LtE: "≤", ast.Gt: ">", ast.GtE: "≥"}


class Translator:
    def __init__(self, fns):
        self.fns = {f.fn: f for f in fns}
        for f in fns:
            f.fails = self._may_fail(f.node)
        changed = True
        while changed:
            changed = False
            for f in fns:
                if not f.fails and any(t.fails for t in self.callees(f)):
                    f.fails = True
                    changed = True
        self.counter = 0
        self.refused = {}

    def callees(self, f):
        """The translated functions that the function calls."""
        return [self.fns[g] for g in f.called() if g in self.fns]

    def _may_fail(self, node):
        for stmt in node.body:
            for n in ast.walk(stmt):
                if isinstance(n, (ast.Subscript, ast.Raise, ast.While)):
                    return True
                if isinstance(n, (ast.BinOp, ast.AugAssign)) and isinstance(n.op, (ast.FloorDiv, ast.Mod)):
                    return True
        return False

    # -- types -------------------------------------------------------------

    def join(self, a, b, node, fn):
        """The type of a value that is of one of two types."""
        if a == b or b == EMPTY and is_list(a):
            return a
        if a == EMPTY and is_list(b):
            return b
        if a == NO_VALUE and b != NONE:
            return b if isinstance(b, tuple) and b[0] == "opt" else ("opt", b)
        if b == NO_VALUE:
            return self.join(b, a, node, fn)
        if isinstance(a, tuple) and isinstance(b, tuple) and a[0] == b[0]:
            if a[0] in ("list", "opt"):
                return (a[0], self.join(a[1], b[1], node, fn))
            if a[0] == "tuple" and len(a[1]) == len(b[1]):
                return ("tuple", tuple(self.join(x, y, node, fn) for x, y in zip(a[1], b[1], strict=True)))
        if isinstance(a, tuple) and a[0] == "opt" and a[1] is not None and a[1] == b:
            return a
        if isinstance(b, tuple) and b[0] == "opt" and b[1] is not None and b[1] == a:
            return b
        raise TranslateError(f"values of the types {type_name(a)} and {type_name(b)}", fn.fn, node)

    def convert(self, e, t, node, fn):
        """The Lean source of an expression as a value of the type."""
        if e.type == t:
            return e.src
        if e.type == NO_VALUE and t == NONE:
            return "()"
        if isinstance(t, tuple) and t[0] == "opt" and e.type == NO_VALUE:
            return e.src
        if isinstance(t, tuple) and t[0] == "opt" and not (isinstance(e.type, tuple) and e.type[0] == "opt"):
            return f"(some {self.convert(e, t[1], node, fn)})"
        if is_list(t) and is_list(e.type) and isinstance(node, ast.List) and len(node.elts) == 0:
            return e.src
        raise TranslateError(f"a value of type {type_name(e.type)} in place of {type_name(t)}", fn.fn, node)

    def typed(self, node, t, env, fn):
        """An expression as a value of the type."""
        if isinstance(node, ast.List) and is_list(t) and t[1] is not None:
            parts = [self.typed(v, t[1], env, fn) for v in node.elts]
            return Expr("[" + ", ".join(p.src for p in parts) + "]", t, any(p.fails for p in parts))
        if isinstance(node, ast.BinOp) and isinstance(node.op, ast.Add) and is_list(t):
            a, b = self.typed(node.left, t, env, fn), self.typed(node.right, t, env, fn)
            return self.binary(node, node.op, a, b, fn)
        if isinstance(node, ast.Tuple) and is_tuple(t) and len(node.elts) == len(t[1]):
            parts = [self.typed(v, a, env, fn) for v, a in zip(node.elts, t[1], strict=True)]
            return Expr("(" + ", ".join(p.src for p in parts) + ")", t, any(p.fails for p in parts))
        if isinstance(node, ast.IfExp):
            c = self.condition(node.test, env, fn)
            a = self.typed(node.body, t, env, fn)
            b = self.typed(node.orelse, t, env, fn)
            return self.choose(c, a, b, t)
        e = self.expr(node, env, fn)
        return Expr(self.convert(e, t, node, fn), t, e.fails)

    # -- expressions -------------------------------------------------------

    def choose(self, c, a, b, t):
        if a.fails or b.fails:
            src = f"(← (do if {c.src} then return {a.src} else return {b.src} : Py.M {lean_type(t)}))"
            return Expr(src, t, True)
        return Expr(f"(if {c.src} then {a.src} else {b.src})", t, c.fails)

    def condition(self, node, env, fn):
        e = self.expr(node, env, fn)
        if e.type != BOOL:
            raise TranslateError(f"a condition of type {type_name(e.type)}", fn.fn, node)
        return e

    def conjunction(self, parts, conj):
        """``and`` (``or``) of conditions, which evaluates a condition only when those before it are true (false)."""
        out = parts[-1]
        for p in reversed(parts[:-1]):
            if out.fails:
                stop = Expr("false" if conj else "true", BOOL)
                out = self.choose(p, out, stop, BOOL) if conj else self.choose(p, stop, out, BOOL)
            else:
                out = Expr(f"({p.src} {'&&' if conj else '||'} {out.src})", BOOL, p.fails)
        return out

    def expr(self, e, env, fn):
        """Lean source and type of a Python expression."""
        f = fn.fn
        if isinstance(e, ast.Constant):
            return Expr(*constant(e.value, f, e))
        if isinstance(e, ast.Name):
            if e.id not in env:
                if e.id in fn.locals:
                    raise TranslateError(f"{e.id} is not assigned in this block before", f, e)
                raise TranslateError(f"unknown name {e.id}", f, e)
            return Expr(lean_ident(e.id), env[e.id])
        if isinstance(e, ast.BinOp):
            a = self.expr(e.left, env, fn)
            b = self.expr(e.right, env, fn)
            return self.binary(e, e.op, a, b, fn)
        if isinstance(e, ast.UnaryOp):
            a = self.expr(e.operand, env, fn)
            if isinstance(e.op, ast.USub) and a.type in (INT, FLOAT):
                return Expr(f"(-{a.src})", a.type, a.fails)
            if isinstance(e.op, ast.Not) and a.type == BOOL:
                return Expr(f"(!{a.src})", BOOL, a.fails)
            raise TranslateError(f"unsupported unary operator {type(e.op).__name__} on {type_name(a.type)}", f, e)
        if isinstance(e, ast.BoolOp):
            return self.conjunction([self.condition(v, env, fn) for v in e.values], isinstance(e.op, ast.And))
        if isinstance(e, ast.Compare):
            parts = []
            left_node, left = e.left, self.expr(e.left, env, fn)
            for op, node in zip(e.ops, e.comparators, strict=True):
                right = self.expr(node, env, fn)
                parts.append(self.compare(op, left_node, left, node, right, env, fn, e))
                left_node, left = node, right
            return parts[0] if len(parts) == 1 else self.conjunction(parts, True)
        if isinstance(e, ast.IfExp):
            c = self.condition(e.test, env, fn)
            a = self.expr(e.body, env, fn)
            b = self.expr(e.orelse, env, fn)
            t = self.join(a.type, b.type, e, fn)
            a = Expr(self.convert(a, t, e.body, fn), t, a.fails)
            b = Expr(self.convert(b, t, e.orelse, fn), t, b.fails)
            if a.fails or b.fails:
                self.resolved(t, e, fn)
            return self.choose(c, a, b, t)
        if isinstance(e, ast.Attribute):
            obj = self.expr(e.value, env, fn)
            if isinstance(obj.type, tuple) and obj.type[0] == "model":
                return field(obj, e.attr, f, e)
            raise TranslateError(f"attribute {e.attr} of a non-model value", f, e)
        if isinstance(e, ast.Subscript):
            obj = self.expr(e.value, env, fn)
            if is_tuple(obj.type):
                return Expr(*project(obj.src, obj.type[1], tuple_index(e.slice, len(obj.type[1]), f, e)), obj.fails)
            if is_list(obj.type):
                obj = self.items(obj, e.value, fn)
                i = self.typed(e.slice, INT, env, fn)
                return Expr(f"(← Py.getItem {obj.src} {i.src})", obj.type[1], True)
            raise TranslateError("unsupported subscript", f, e)
        if isinstance(e, ast.Tuple):
            parts = [self.expr(v, env, fn) for v in e.elts]
            if not parts:
                raise TranslateError("the empty tuple", f, e)
            for p, v in zip(parts, e.elts, strict=True):
                self.resolved(p.type, v, fn)
            src = "(" + ", ".join(p.src for p in parts) + ")"
            return Expr(src, ("tuple", tuple(p.type for p in parts)), any(p.fails for p in parts))
        if isinstance(e, ast.List):
            parts = [self.expr(v, env, fn) for v in e.elts]
            if not parts:
                return Expr("[]", EMPTY)
            t = parts[0].type
            for p, v in zip(parts[1:], e.elts[1:], strict=True):
                t = self.join(t, p.type, v, fn)
            src = "[" + ", ".join(self.convert(p, t, v, fn) for p, v in zip(parts, e.elts, strict=True)) + "]"
            return Expr(src, ("list", t), any(p.fails for p in parts))
        if isinstance(e, ast.ListComp):
            return self.listcomp(e, env, fn)
        if isinstance(e, ast.Call):
            return self.call(e, env, fn)
        raise TranslateError(f"unsupported expression {type(e).__name__}", f, e)

    def items(self, e, node, fn):
        """A list expression; the elements of ``[]`` are ``int`` when nothing else gives their type."""
        if e.type == EMPTY:
            return Expr("([] : List Int)", ("list", INT))
        if is_list(e.type):
            self.resolved(e.type, node, fn)
        return e

    def resolved(self, t, node, fn):
        """Refuses the types of ``None`` and ``[]``, which no Lean type is known for."""
        if t in (EMPTY, NO_VALUE):
            raise TranslateError(f"the type of {type_name(t)} is unknown", fn.fn, node)
        if isinstance(t, tuple):
            for a in t[1] if t[0] == "tuple" else () if t[0] == "model" else (t[1],):
                self.resolved(a, node, fn)

    def binary(self, e, op, a, b, fn):
        fails = a.fails or b.fails
        if isinstance(op, ast.Add) and is_list(a.type) and is_list(b.type):
            return Expr(f"({a.src} ++ {b.src})", self.join(a.type, b.type, e, fn), fails)
        if a.type == b.type:
            if isinstance(op, ast.Add) and a.type == STR:
                return Expr(f"({a.src} ++ {b.src})", STR, fails)
            sym = {ast.Add: "+", ast.Sub: "-", ast.Mult: "*"}.get(type(op))
            if sym is not None and a.type in (INT, FLOAT):
                return Expr(f"({a.src} {sym} {b.src})", a.type, fails)
            name = {ast.FloorDiv: "floordiv", ast.Mod: "mod"}.get(type(op))
            if name is not None and a.type == INT:
                return Expr(f"(← Py.{name} {a.src} {b.src})", INT, True)
        raise TranslateError(
            f"unsupported operator {type(op).__name__} on {type_name(a.type)} and {type_name(b.type)}", fn.fn, e
        )

    def compare(self, op, left_node, left, right_node, right, env, fn, e):
        fails = left.fails or right.fails
        a, b = left.type, right.type
        shown = f"unsupported comparison {type(op).__name__} of {type_name(a)} and {type_name(b)}"
        error = TranslateError(shown, fn.fn, e)
        if isinstance(op, (ast.In, ast.NotIn)):
            if a == STR and b == STR:
                found = f"(Py.strIn {left.src} {right.src})" if fails else f"({right.src}.contains {left.src})"
            elif is_list(b) and has_equality(a if b == EMPTY else b[1]):
                t = a if b == EMPTY else b[1]
                item, items = self.typed(left_node, t, env, fn).src, self.typed(right_node, ("list", t), env, fn).src
                found = f"(Py.isIn {item} {items})" if fails else f"({items}.contains {item})"
            else:
                raise error
            return Expr(f"(!{found})" if isinstance(op, ast.NotIn) else found, BOOL, fails)
        if isinstance(op, (ast.Eq, ast.NotEq)):
            t = self.join(a, b, e, fn)
            inner = t[1] if isinstance(t, tuple) and t[0] == "opt" else t
            if inner is None or not (inner == FLOAT or has_equality(inner)) or t == EMPTY:
                raise error
            x, y = self.typed(left_node, t, env, fn).src, self.typed(right_node, t, env, fn).src
            return Expr(f"({x} {'==' if isinstance(op, ast.Eq) else '!='} {y})", BOOL, fails)
        sym = ORDER.get(type(op))
        if is_list(a) and is_list(b):
            a = b = self.join(a, b, e, fn)
        if sym is None or a != b or a == EMPTY or not (a == FLOAT or has_order(a)):
            raise error
        x, y = self.typed(left_node, a, env, fn).src, self.typed(right_node, a, env, fn).src
        return Expr(f"(decide ({x} {sym} {y}))", BOOL, fails)

    def listcomp(self, e, env, fn):
        if len(e.generators) != 1 or e.generators[0].is_async or not isinstance(e.generators[0].target, ast.Name):
            raise TranslateError("only list comprehensions with one `for x in ...` are supported", fn.fn, e)
        g = e.generators[0]
        src, ts, fails = self.iterable(g.iter, env, fn)
        x = g.target.id
        inner = {**env, x: ts}
        for cond in g.ifs:
            c = self.condition(cond, inner, fn)
            if c.fails:
                raise TranslateError("a list comprehension must not fail", fn.fn, cond)
            src = f"({src}.filter (fun {lean_ident(x)} => {c.src}))"
        body = self.expr(e.elt, inner, fn)
        if body.fails:
            raise TranslateError("a list comprehension must not fail", fn.fn, e)
        self.resolved(body.type, e.elt, fn)
        return Expr(f"({src}.map (fun {lean_ident(x)} => {body.src}))", ("list", body.type), fails)

    def iterable(self, e, env, fn):
        if fn.is_builtin(e, "range"):
            args = [self.typed(a, INT, env, fn) for a in e.args]
            if e.keywords or len(args) not in (1, 2):
                raise TranslateError("range with a step is not supported", fn.fn, e)
            start = args[0].src if len(args) == 2 else "0"
            return Expr(f"(Py.range {start} {args[-1].src})", INT, any(a.fails for a in args))
        v = self.items(self.expr(e, env, fn), e, fn)
        if is_list(v.type):
            return Expr(v.src, v.type[1], v.fails)
        raise TranslateError("iteration over a non-list", fn.fn, e)

    def call(self, e, env, fn):
        f = fn.fn
        if not isinstance(e.func, ast.Name):
            raise TranslateError(CALLS, f, e)
        if e.keywords:
            raise TranslateError("keyword arguments are not supported", f, e)
        name = e.func.id
        callee = fn.global_value(name, e)
        if isinstance(callee, types.FunctionType) and callee in self.fns:
            return self.call_function(self.fns[callee], e, env, fn)
        if name == "range" or name not in BUILTINS or callee is not BUILTINS[name]:
            raise TranslateError(CALLS, f, e)
        args = [self.expr(a, env, fn) for a in e.args]
        types_ = [a.type for a in args]
        fails = any(a.fails for a in args)
        one = args[0].src if args else ""
        if name == "len" and types_ == [STR]:
            return Expr(f"(Py.strLen {one})", INT, fails)
        if name == "len" and len(args) == 1 and is_list(types_[0]):
            return Expr(f"(Py.len {self.items(args[0], e, fn).src})", INT, fails)
        if name == "abs" and types_ == [INT]:
            return Expr(f"(Py.abs {one})", INT, fails)
        if name == "sum" and types_ in ([("list", INT)], [EMPTY]):
            return Expr(f"(Py.sum {one})", INT, fails)
        if name in ("min", "max") and len(args) == 2 and types_[0] == types_[1]:
            lean = {INT: f"{name.title()}.{name}", BOOL: f"{name.title()}.{name}", FLOAT: f"Py.{name}Float"}.get(
                types_[0]
            )
            if lean is not None:
                return Expr(f"({lean} {one} {args[1].src})", types_[0], fails)
        shown = ", ".join(type_name(t) for t in types_)
        raise TranslateError(f"unsupported call {name}({shown})", f, e)

    def call_function(self, target, e, env, fn):
        f = fn.fn
        if target is fn or fn in self.reachable(target):
            raise TranslateError("a recursive call, which Python ends at its recursion limit", f, e)
        if not target.positional or len(e.args) != len(target.params):
            raise TranslateError(f"{e.func.id} takes {len(target.params)} positional arguments", f, e)
        args = []
        fails = False
        for a, (_, ann) in zip(e.args, target.params, strict=True):
            v = self.typed(a, py_type(ann, f), env, fn)
            fails = fails or v.fails
            if is_nat(ann) and not self.natural(a, env, fn):
                raise TranslateError(NATURAL, f, a)
            args.append(f"{v.src}.toNat" if is_nat(ann) else v.src)
        call = f"({' '.join([target.lean_name, *args])})"
        return Expr(f"(← {call})" if target.fails else call, target.ret, fails or target.fails)

    def reachable(self, f):
        found, todo = [], [f]
        while todo:
            for t in self.callees(todo.pop()):
                if t not in found:
                    found.append(t)
                    todo.append(t)
        return found

    def natural(self, e, env, fn):
        """Whether an expression is an int that is never negative."""
        if isinstance(e, ast.Constant):
            return e.value >= 0
        if isinstance(e, ast.Name):
            changed = assigned_names(fn.node.body) | fn.items
            return e.id not in changed and any(n == e.id and is_nat(ann) for n, ann in fn.params)
        if isinstance(e, ast.BinOp) and isinstance(e.op, (ast.Add, ast.Mult)):
            return self.natural(e.left, env, fn) and self.natural(e.right, env, fn)
        if isinstance(e, ast.Attribute):
            return self.expr(e, env, fn).src.endswith(" : Int)")
        return fn.is_builtin(e, "len") or fn.is_builtin(e, "abs")

    # -- statements --------------------------------------------------------

    def body(self, stmts, env, fn, indent, mutable):
        """The Lean lines of a block and whether control reaches its end. ``env`` has the variables that
        are assigned here, ``mutable`` those that Lean can assign."""
        env, mutable = dict(env), set(mutable)
        out = []
        ends = True
        for s in stmts:
            lines, falls = self.statement(s, env, fn, indent, mutable)
            if ends:
                out.extend(lines)
                ends = falls
        return out or ["  " * indent + "pure ()"], ends

    def statement(self, s, env, fn, indent, mutable):
        pad = "  " * indent
        if isinstance(s, ast.Return):
            node = s.value or ast.copy_location(ast.Constant(None), s)
            return [f"{pad}return {self.typed(node, fn.ret, env, fn).src}"], False
        if isinstance(s, (ast.Assign, ast.AnnAssign, ast.AugAssign)):
            return self.assign(s, env, fn, pad, mutable), True
        if isinstance(s, ast.If):
            c = self.condition(s.test, env, fn)
            then, falls = self.body(s.body, env, fn, indent + 1, mutable)
            out = [f"{pad}if {c.src} then", *then]
            if not s.orelse:
                return out, True
            orelse, falls_else = self.body(s.orelse, env, fn, indent + 1, mutable)
            return [*out, f"{pad}else", *orelse], falls or falls_else
        if isinstance(s, (ast.For, ast.While)) and s.orelse:
            raise TranslateError("unsupported else of a loop", fn.fn, s.orelse[0])
        if isinstance(s, ast.For):
            return self.for_loop(s, env, fn, indent, mutable), True
        if isinstance(s, ast.While):
            c = self.condition(s.test, env, fn)
            body, _ = self.body(s.body, env, fn, indent + 1, mutable)
            stop = [f"{pad}  if !{c.src} then", f"{pad}    break"]
            if isinstance(s.test, ast.Constant) and s.test.value and not breaks(s.body):
                return [f"{pad}for _ in Py.loop do", *body, f"{pad}throw .nonTermination"], False
            return [f"{pad}for _ in Py.loop do", *stop, *body], True
        if isinstance(s, ast.Break):
            return [f"{pad}break"], False
        if isinstance(s, ast.Continue):
            return [f"{pad}continue"], False
        if isinstance(s, ast.Pass):
            return [f"{pad}pure ()"], True
        if isinstance(s, ast.Assert):
            raise TranslateError("assert does nothing under `python -O`; use `if` and `raise`", fn.fn, s)
        if isinstance(s, ast.Raise):
            return [f"{pad}throw {self.exception(s, env, fn)}"], False
        if isinstance(s, ast.Expr) and isinstance(s.value, ast.Constant) and isinstance(s.value.value, str):
            return [], True
        if (
            isinstance(s, ast.Expr)
            and isinstance(s.value, ast.Call)
            and isinstance(s.value.func, ast.Attribute)
            and s.value.func.attr == "append"
        ):
            target = s.value.func.value
            if not (isinstance(target, ast.Name) and target.id in mutable and is_list(env[target.id])):
                raise TranslateError("append only to a list created in the function", fn.fn, s)
            if len(s.value.args) != 1 or s.value.keywords:
                raise TranslateError("append takes one argument", fn.fn, s)
            if s in self.refused:
                raise TranslateError(self.refused[s], fn.fn, s)
            v = self.typed(s.value.args[0], env[target.id][1], env, fn)
            return [f"{pad}{lean_ident(target.id)} := {lean_ident(target.id)} ++ [{v.src}]"], True
        raise TranslateError(f"unsupported statement {type(s).__name__}", fn.fn, s)

    def for_loop(self, s, env, fn, indent, mutable):
        pad = "  " * indent
        if not isinstance(s.target, ast.Name):
            raise TranslateError("only `for x in ...` is supported", fn.fn, s)
        src, t, _ = self.iterable(s.iter, env, fn)
        name = s.target.id
        x = lean_ident(name)
        inner, inner_mutable = {**env, name: t}, set(mutable)
        head = []
        if name in env:
            if env[name] != t or name not in mutable:
                raise TranslateError(f"{name} has the types {type_name(env[name])} and {type_name(t)}", fn.fn, s)
            self.counter += 1
            item = f"it'{self.counter}"
            head = [f"{pad}  {x} := {item}"]
        else:
            item = x
            if name in assigned_names(s.body):
                head = [f"{pad}  let mut {x} := {x}"]
                inner_mutable.add(name)
        body, _ = self.body(s.body, inner, fn, indent + 1, inner_mutable)
        return [f"{pad}for {item} in {src} do", *head, *body]

    def exception(self, s, env, fn):
        """The Lean value of the exception of a ``raise`` statement."""
        f = fn.fn
        if s.cause is not None and not (isinstance(s.cause, ast.Constant) and s.cause.value is None):
            raise TranslateError("raise with a cause", f, s)
        call = s.exc if isinstance(s.exc, ast.Call) else None
        name = s.exc if call is None else call.func
        cls = fn.global_value(name.id, s) if isinstance(name, ast.Name) else None
        if not (isinstance(cls, type) and issubclass(cls, BaseException)):
            raise TranslateError("raise of a value that is not an exception class or a call of one", f, s)
        args = [] if call is None else call.args
        if call is not None and call.keywords:
            raise TranslateError("keyword arguments are not supported", f, s)
        for a in args:
            self.message(a, env, fn, (BOOL, STR, FLOAT, INT) if cls is ValueError else (BOOL, STR, FLOAT))
        constant_ = all(isinstance(a, ast.Constant) for a in args) and len(args) <= 1
        if cls is ValueError and constant_:
            return f"(.valueError {string(str(args[0].value) if args else '', f, args[0] if args else s)})"
        plain = {IndexError: ".indexError", ZeroDivisionError: ".zeroDivisionError", AssertionError: ".assertionError"}
        return plain.get(cls) or f"(.other {string(cls.__name__, f, s)})"

    def message(self, e, env, fn, shown):
        """Accepts the arguments of exceptions whose evaluation does not fail with another exception. An
        ``int`` of too many digits has no ``str`` (``ValueError``)."""
        if isinstance(e, ast.Constant):
            return
        if isinstance(e, ast.JoinedStr):
            for v in e.values:
                self.message(v, env, fn, shown)
        elif isinstance(e, ast.FormattedValue) and e.format_spec is None:
            self.message(e.value, env, fn, shown)
        elif isinstance(e, (ast.Name, ast.Attribute)) and self.expr(e, env, fn).type in shown:
            return
        else:
            raise TranslateError(
                "raise with an argument that is not a constant, a str, bool or float variable or an f-string of them",
                fn.fn,
                e,
            )

    def assign(self, s, env, fn, pad, mutable):
        if isinstance(s, ast.AugAssign):
            target = s.target
            if not isinstance(target, ast.Name) or target.id not in mutable:
                raise TranslateError("augmented assignment to an undefined local", fn.fn, s)
            t = env[target.id]
            if is_list(t) and s in self.refused:
                raise TranslateError(self.refused[s], fn.fn, s)
            v = self.typed(s.value, t, env, fn) if is_list(t) else self.expr(s.value, env, fn)
            x = lean_ident(target.id)
            return [f"{pad}{x} := {self.binary(s, s.op, Expr(x, t), v, fn).src}"]
        targets = [s.target] if isinstance(s, ast.AnnAssign) else s.targets
        if len(targets) != 1:
            raise TranslateError("chained assignment is not supported", fn.fn, s)
        target = targets[0]
        names = [target] if isinstance(target, ast.Name) else target.elts if isinstance(target, ast.Tuple) else []
        if not names or not all(isinstance(n, ast.Name) for n in names):
            raise TranslateError("only assignment to names is supported", fn.fn, s)
        if s.value is None:
            raise TranslateError("a declaration without a value", fn.fn, s)
        if isinstance(target, ast.Tuple):
            v = self.expr(s.value, env, fn)
            if not is_tuple(v.type) or len(v.type[1]) != len(names):
                raise TranslateError(f"{len(names)} names for a value of type {type_name(v.type)}", fn.fn, s)
            out = [f"{pad}let t' := {v.src}"]
            for i, n in enumerate(names):
                out.extend(self._bind(n.id, Expr(*project("t'", v.type[1], i)), s.value, env, pad, mutable, fn))
            return out
        declared = env.get(target.id)
        if isinstance(s, ast.AnnAssign):
            annotated = local_type(s.annotation, fn)
            if declared is not None and declared != annotated:
                raise TranslateError(f"{target.id} has the type {type_name(declared)}", fn.fn, s)
            declared = annotated
        if declared is not None:
            v = self.typed(s.value, declared, env, fn)
        else:
            v = self.expr(s.value, env, fn)
            if v.type == EMPTY:
                v = Expr(v.src, ("list", INT))
        return self._bind(target.id, v, s.value, env, pad, mutable, fn)

    def _bind(self, name, v, node, env, pad, mutable, fn):
        x = lean_ident(name)
        if name in env:
            if name not in mutable:
                raise TranslateError(f"assignment to {name}", fn.fn, node)
            return [f"{pad}{x} := {self.convert(v, env[name], node, fn)}"]
        mutable.add(name)
        env[name] = v.type
        if v.type == NO_VALUE:
            return [f"{pad}let mut {x} := {v.src}"]
        self.resolved(v.type, node, fn)
        return [f"{pad}let mut {x} : {lean_type(v.type)} := {v.src}"]

    # -- definitions -------------------------------------------------------

    def definition(self, fn):
        self.counter = 0
        env = {}
        mutable = set()
        binders = []
        prelude = []
        changed = assigned_names(fn.node.body)
        for name, ann in fn.params:
            t = py_type(ann, fn.fn)
            x = lean_ident(name)
            env[name] = t
            mut = "mut " if name in changed else ""
            if mut:
                mutable.add(name)
            if is_nat(ann):
                binders.append(f"({x} : Nat)")
                prelude.append(f"  let {mut}{x} : Int := {x}")
            else:
                binders.append(f"({x} : {lean_type(t)})")
                if mut:
                    prelude.append(f"  let mut {x} := {x}")
        self.refused = Aliases(self, fn).refused
        ret = lean_type(fn.ret)
        rty = f"Py.M {ret}" if fn.fails else ret
        head = "do" if fn.fails else "Id.run do"
        lines, ends = self.body(fn.node.body, env, fn, 1, mutable)
        if ends:
            if fn.ret != NONE and not (isinstance(fn.ret, tuple) and fn.ret[0] == "opt"):
                raise TranslateError("the function can end without a return", fn.fn, fn.node.body[-1])
            lines.append(f"  return {'()' if fn.ret == NONE else 'none'}")
        doc = f"/-- `{fn.fn.__module__}.{fn.fn.__qualname__}`, translated from Python. -/"
        return "\n".join([doc, f"def {' '.join([fn.lean_name, *binders])} : {rty} := {head}", *prelude, *lines])


class Aliases:
    """The updates of a list that another name or value may reach, or that a loop runs over.

    ``shared`` has the names that may refer to a value that is reachable in another way: the parameters,
    the names bound to something other than a new list, and the names whose value is stored.
    ``running`` has the names of the values that the loops around a statement run over."""

    def __init__(self, translator, fn):
        self.translator = translator
        self.fn = fn
        self.refused = {}
        self.block(fn.node.body, {name for name, _ in fn.params}, frozenset())

    def block(self, stmts, shared, running):
        """The shared names after the statements and at a jump out of them."""
        left = set()
        for s in stmts:
            shared, jumped = self.statement(s, set(shared), running)
            left |= jumped
        return shared, left

    def statement(self, s, shared, running):
        if isinstance(s, ast.If):
            a, left = self.block(s.body, shared, running)
            b, left_else = self.block(s.orelse, shared, running)
            return a | b, left | left_else
        if isinstance(s, (ast.For, ast.While)):
            if isinstance(s, ast.For):
                held = self.reached(s.iter)
                running |= held
                shared |= assigned_names([s.target]) | (set() if isinstance(s.iter, ast.Name) else held)
            while True:
                after, left = self.block(s.body, shared, running)
                if after | left <= shared:
                    return shared, set()
                shared = shared | after | left
        if isinstance(s, (ast.Break, ast.Continue)):
            return shared, set(shared)
        if isinstance(s, (ast.Assign, ast.AnnAssign)) and s.value is not None:
            for target in s.targets if isinstance(s, ast.Assign) else [s.target]:
                pairs = [(target, s.value)]
                tuples = isinstance(target, ast.Tuple) and isinstance(s.value, ast.Tuple)
                if tuples and len(target.elts) == len(s.value.elts):
                    pairs = list(zip(target.elts, s.value.elts, strict=True))
                for _, v in pairs:
                    shared |= self.reached(v)
                for t, v in pairs:
                    if isinstance(t, ast.Name) and self.new(v):
                        shared.discard(t.id)
                    else:
                        shared |= assigned_names([t])
        if isinstance(s, ast.AugAssign) and isinstance(s.target, ast.Name):
            shared |= self.elements(s.value)
            self.update(s, s.target.id, shared, running)
        if isinstance(s, ast.Expr) and isinstance(s.value, ast.Call) and isinstance(s.value.func, ast.Attribute):
            for a in s.value.args:
                shared |= self.reached(a)
            if isinstance(s.value.func.value, ast.Name):
                self.update(s, s.value.func.value.id, shared, running)
        return shared, set()

    def update(self, s, name, shared, running):
        if name in running:
            self.refused[s] = f"an update of {name} in a loop over it"
        elif name in shared:
            self.refused[s] = f"an update in place of {name}, which another name or value may refer to"

    def reached(self, e):
        """The names whose value the value of an expression may be or hold."""
        if isinstance(e, ast.Name):
            return {e.id}
        if isinstance(e, (ast.Tuple, ast.List)):
            return set().union(*(self.reached(v) for v in e.elts))
        if isinstance(e, ast.IfExp):
            return self.reached(e.body) | self.reached(e.orelse)
        if isinstance(e, ast.BinOp):
            return self.elements(e.left) | self.elements(e.right)
        if isinstance(e, ast.Subscript):
            return self.elements(e.value)
        if isinstance(e, ast.ListComp) and len(e.generators) == 1:
            g = e.generators[0]
            return (self.reached(e.elt) - assigned_names([g.target])) | self.elements(g.iter)
        if isinstance(e, ast.Call) and isinstance(e.func, ast.Name):
            target = self.callee(e)
            if has_list(target.ret) if target is not None else e.func.id not in BUILTINS:
                return set().union(*(self.reached(a) for a in e.args))
            return set()
        if isinstance(e, (ast.Constant, ast.Compare, ast.BoolOp, ast.UnaryOp, ast.Attribute)):
            return set()
        return {n.id for n in ast.walk(e) if isinstance(n, ast.Name)}

    def elements(self, e):
        """The names whose value an element of the value of an expression may be."""
        return set() if isinstance(e, ast.Name) else self.reached(e)

    def new(self, e):
        """Whether the value of an expression is a list that nothing else refers to."""
        if isinstance(e, ast.IfExp):
            return self.new(e.body) and self.new(e.orelse)
        if isinstance(e, ast.Call):
            target = self.callee(e)
            return target is not None and not any(has_list(py_type(ann, None)) for _, ann in target.params)
        return isinstance(e, (ast.List, ast.ListComp, ast.BinOp))

    def callee(self, e):
        if not isinstance(e.func, ast.Name) or e.func.id in self.fn.locals:
            return None
        target = self.fn.fn.__globals__.get(e.func.id)
        return self.translator.fns.get(target) if isinstance(target, types.FunctionType) else None


RESERVED = {
    "Bool", "Except", "Float", "Id", "Int", "LeanPythonEmbed", "LeanPythonModel", "LeanPythonModels", "List", "Max",
    "Min", "Nat", "Option", "Py", "String", "Unit", "decide", "false", "none", "pure", "some", "true",
}  # fmt: skip


def lean_ident(name):
    """The Lean name of a variable. ``RESERVED`` has the names that the translation of a function or its
    obligations may refer to; Python has no name with a prime."""
    return f"{name}'" if name in RESERVED or name == "_" else models.ident(name)


def constant(v, fn, node):
    if isinstance(v, bool):
        return ("true" if v else "false"), BOOL
    if isinstance(v, int):
        return f"({v if abs(v) < 10**1000 else hex(v)} : Int)", INT
    if isinstance(v, str):
        return string(v, fn, node), STR
    if isinstance(v, float):
        return ("Float.inf" if v == float("inf") else repr(v).replace("e+", "e")), FLOAT
    if v is None:
        return "none", NO_VALUE
    raise TranslateError(f"unsupported constant {v!r}", fn, node)


def tuple_index(e, n, fn, node):
    if isinstance(e, ast.Constant) and isinstance(e.value, int) and 0 <= e.value < n:
        return int(e.value)
    raise TranslateError(f"the index of a tuple of {n} elements is not a literal from 0 to {n - 1}", fn, node)


def project(src, types_, i):
    """An element of a tuple and its type."""
    return src + ".2" * i + (".1" if i < len(types_) - 1 else ""), types_[i]


def local_type(annotation, fn):
    try:
        t = eval(compile(ast.Expression(annotation), "<annotation>", "eval"), fn.fn.__globals__)
    except Exception as e:  # noqa: BLE001
        message = f"the annotation does not evaluate: {type(e).__name__}: {e}"
        raise TranslateError(message, fn.fn, annotation) from None
    return py_type(t, fn.fn)


def string(s, fn, node):
    """The Lean literal of a Python string."""
    out = '"'
    for c in s:
        if "\ud800" <= c <= "\udfff":
            raise TranslateError("a str with a surrogate is not a Lean String", fn, node)
        if c in '"\\':
            out += f"\\{c}"
        elif c < " " or c == "\x7f":
            out += f"\\x{ord(c):02x}"
        else:
            out += c
    return out + '"'
