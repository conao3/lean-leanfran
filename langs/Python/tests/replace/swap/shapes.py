from pydantic import BaseModel, Field


class Point(BaseModel):
    x: int
    y: int | None
    tags: list[tuple[str, bool]]


class Small(BaseModel):
    n: int = Field(le=100)


class Deep(BaseModel):
    path: tuple[int, int, int]
