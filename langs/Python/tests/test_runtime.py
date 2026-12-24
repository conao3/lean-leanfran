import ast

from leanfran import runtime, scan


def test_mix_hash():
    assert runtime.lean_uint64_mix_hash(1, 2) == 16582581243253999004
    assert runtime.lean_uint64_mix_hash(2**64 - 1, 2**63 + 1) == 7213471192989788654


def test_rounding_keeps_the_sign_and_is_exact():
    assert [str(f(-0.0)) for f in (runtime.floor, runtime.ceil, runtime.round)] == ["-0.0"] * 3
    assert str(runtime.ceil(-0.5)) == "-0.0"
    assert (runtime.floor(-0.5), runtime.floor(0.5), runtime.ceil(0.5)) == (-1.0, 0.0, 1.0)
    assert runtime.round(0.49999999999999994) == 0.0
    assert runtime.round(4503599627370497.0) == 4503599627370497.0
    assert (runtime.round(2.5), runtime.round(-2.5), runtime.round(-0.4)) == (3.0, -3.0, 0.0)


def test_fma_rounds_once_on_every_supported_python():
    inf = float("inf")
    assert runtime.fma(1 + 2.0**-52, 1 - 2.0**-52, -1.0) == -(2.0**-104)
    assert runtime.fma(1e308, 10.0, -inf) == -inf
    assert runtime.fma(1e308, 10.0, 0.0) == inf
    assert runtime.fma(-1e308, 10.0, 0.0) == -inf
    assert str(runtime.fma(-0.0, 1.0, -0.0)) == "-0.0"
    assert str(runtime.fma(-5e-324, 0.25, 0.0)) == "-0.0"
    assert runtime.fma(inf, 0.0, 1.0) != runtime.fma(inf, 0.0, 1.0)


def test_the_dump_of_a_function_does_not_depend_on_the_python_version():
    tree = ast.parse("def f(x: int) -> None:\n    return g(None, [], x)\n")
    assert scan.dump_tree(tree) == (
        "Module(body=[FunctionDef(name='f', args=arguments(args=[arg(arg='x', annotation=Name(id='int', ctx=Load()))]), "
        "body=[Return(value=Call(func=Name(id='g', ctx=Load()), args=[Constant(value=None), List(ctx=Load()), "
        "Name(id='x', ctx=Load())]))], returns=Constant(value=None))])"
    )
