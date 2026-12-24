import json
import sys

from jsonschema.validators import validator_for

for line in sys.stdin:
    case = json.loads(line)
    validator = validator_for(case["schema"], default=None)
    validator.check_schema(case["schema"])
    if not validator(case["schema"]).is_valid(case["valid"]) or validator(
        case["schema"]
    ).is_valid(case["invalid"]):
        sys.exit(f"the schema and from_json disagree: {line}")
