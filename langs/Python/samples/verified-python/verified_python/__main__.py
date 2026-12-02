from leanfran.verify import check_model

from .invert import invert

check_model(invert)
print(invert(True), invert(False))
