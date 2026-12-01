from leanfran.verify import model
from text.spec import spec


@model(refines=spec.joined)
def joined(s: str, t: str) -> str:
    out = s
    out += t
    return out


@model(refines=spec.length)
def length(s: str) -> int:
    return len(s)


@model(refines=spec.same)
def same(s: str, t: str) -> bool:
    return s == t


@model(refines=spec.differs)
def differs(s: str, t: str) -> bool:
    return s != t


@model(refines=spec.before)
def before(s: str, t: str) -> bool:
    return s < t


@model(refines=spec.atMost)
def at_most(s: str, t: str) -> bool:
    return s <= t


@model(refines=spec.after)
def after(s: str, t: str) -> bool:
    return s > t


@model(refines=spec.atLeast)
def at_least(s: str, t: str) -> bool:
    return s >= t


@model(refines=spec.within)
def within(s: str, t: str) -> bool:
    return s in t


@model(refines=spec.outside)
def outside(s: str, t: str) -> bool:
    return s not in t


@model(refines=spec.member)
def member(s: str, xs: list[str]) -> bool:
    return s in xs


@model(refines=spec.literal)
def literal(s: str) -> str:
    return s + '\x00\x01\t\r\n\x1f\x7f"\\{}é\u0301ßİ｡😀'
