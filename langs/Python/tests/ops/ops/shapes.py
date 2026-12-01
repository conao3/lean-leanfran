from typing import Annotated

from annotated_types import Interval
from pydantic import BaseModel, Field

from leanfran import Nat


class Item(BaseModel):
    x: int
    n: int = Field(ge=0)
    m: Annotated[int, Interval(ge=0)]
    xs: list[Nat]
    pair: tuple[int, Nat]
    least: Nat | None
    ratio: float


class Loose(BaseModel):
    x: int

    def __getattribute__(self, name):
        return super().__getattribute__(name)
