import contract
from external import choice as external_choice
from external import deep, deep_inner, settings
from generated import area, choice, nested, report, same, shapes

point = shapes.Point(x=1, y=2)
template = shapes.Template(seed=shapes.Area_Seed(point=point))
rect = area.place(template.seed)
assert type(rect) is area.Rect
assert type(rect.origin) is shapes.Point
assert report.total([report.Line(label="", origin=point, size=rect)]) == 12
assert area.count(shapes.Counter(value=4)) == shapes.Counter(value=5)
assert area.shapeCount(shapes.Shapes(count=6)) == 6

packet = area.packet(shapes.Status.ready)
assert type(packet) is area.Shapes_Packet_Shapes_Status
assert report.status(packet) is shapes.Status.ready
assert report.boolean(report.Shapes_Packet_Bool(payload=True)) is True

assert type(area.mainFlag(choice.Flag(enabled=True))) is choice.Flag
assert (
    type(report.externalFlag(external_choice.Flag(enabled=True)))
    is external_choice.Flag
)
assert type(report.setting(settings.Level(value=3))) is settings.Level
assert report.grams(area.weigh(7)) == 7

assert same.Same(1) == 2
assert same.twice(1) == 3
assert type(nested.into(deep.Point(x=1))) is deep_inner.Point
assert nested.out(deep_inner.Point(y=1)) == deep.Point(x=2)


assert contract.containers([[None, 0, 255]]) == [[None, 0, 255]]
for name in ("nested", "aliasResult", "patchValue", "optionalUnit", "Patch"):
    assert not hasattr(contract, name)
assert contract.finite(0) == 0
assert contract.finite(255) == 255
assert contract.widths(255, -128, 2**64 - 1, -(2**63)) == (
    255,
    (-128, (2**64 - 1, -(2**63))),
)
for n, label in [(1, ""), (7, "猫猫猫")]:
    ticket = contract.Ticket(count=n, label=label)
    assert contract.checked(ticket) == ticket
for reject in [
    lambda: contract.finite(256),
    lambda: contract.Ticket(count=0, label=""),
    lambda: contract.Ticket(count=4, label=""),
    lambda: contract.Ticket(count=8, label=""),
    lambda: contract.Ticket(count=1, label="abcd"),
]:
    try:
        reject()
    except ValueError:
        continue
    raise AssertionError("invalid input accepted")
