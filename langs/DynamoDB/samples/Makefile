.DEFAULT_GOAL := test
.PHONY: test verify generate

DYNAMODB_CLI ?= $(abspath ../.lake/build/bin/leanfran-dynamodb-dev)
MAINT := $(abspath ../../../maint/DynamoDB)
OUT := $(abspath ../test-out/samples)

# Lake checks the theorems of the sample when it builds it.
generate:
	mkdir -p "$(OUT)"
	stdbuf -oL lake -d .. build -v leanfran-dynamodb-dev
	stdbuf -oL lake -d quota build -v
	cd quota && lake env $(DYNAMODB_CLI) module generate --module-name Quota --attrs ops_count,pk,version \
		--output text --output-file "$(OUT)/quota.json"

# The writes of the sample to moto, and the comparison of its conditions with Lean's C backend.
test: generate
	python3 quota/test_quota.py "$(OUT)/quota.json"
	stdbuf -oL lake -d .. build -v dynamodb-samples-oracle
	../.lake/build/bin/dynamodb-samples-oracle > "$(OUT)/oracle.json"
	python3 "$(MAINT)/run-diff.py" "$(DYNAMODB_CLI)" quota "$(OUT)/oracle.json"

# The committed file is the one that the generator writes.
verify: generate
	cmp "$(OUT)/quota.json" quota/generated/quota.json
	! grep -rnw sorry --include='*.lean' --exclude-dir=.lake quota
