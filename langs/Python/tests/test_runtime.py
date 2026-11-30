from leanfran import runtime


def test_mix_hash():
    assert runtime.lean_uint64_mix_hash(1, 2) == 16582581243253999004
    assert runtime.lean_uint64_mix_hash(2**64 - 1, 2**63 + 1) == 7213471192989788654
