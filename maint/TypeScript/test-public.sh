#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/TypeScript"
lake --dir ../.. build leanfran
lake build LeanTsTest oracle-json
mkdir -p test-out
gen=(../../.lake/build/bin/leanfran --lang typescript module generate --module-name LeanTsTest.Public
  --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --runtime-path ../src/runtime/index.ts --output json)
"${gen[@]}" --output-file test-out/public.ts > test-out/public.summary.json
"${gen[@]}" --output-file test-out/public-alt.ts --tag-key _tag --option undefined > test-out/public-alt.summary.json
"${gen[@]}" --roots LeanTsTest.Public.parseObject --output-file test-out/public-parse-object.ts > test-out/public-parse-object.summary.json
../../.lake/build/bin/leanfran --lang typescript module generate --module-name LeanTsTest.Public \
  --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --roots LeanTsTest.Public.parseObject \
  --runtime-path '../src/runtime/"quoted".ts' --output-file test-out/public-quoted-runtime.txt --output json > /dev/null
cat > test-out/tsconfig.unused.json << 'EOF'
{
  "extends": "../tsconfig.json",
  "compilerOptions": {
    "noUnusedLocals": true
  },
  "include": ["public-parse-object.ts"]
}
EOF
vp lint --type-check --tsconfig test-out/tsconfig.unused.json test-out/public-parse-object.ts
../../.lake/build/bin/leanfran --lang typescript module generate --module-name LeanTsTest.Json --search-path .lake/build/lib/lean ../../.lake/build/lib/lean \
  --runtime-path ../src/runtime/index.ts --output-file test-out/json.ts --output json > test-out/json.summary.json
.lake/build/bin/oracle-json > test-out/json.oracle.txt
../../.lake/build/bin/leanfran --lang typescript module generate --module-name LeanTsTest.TsModel --search-path .lake/build/lib/lean ../../.lake/build/lib/lean \
  --runtime-path ../src/runtime/index.ts --output-file test-out/ts-model.ts --output json > test-out/ts-model.summary.json
set +e
"${gen[@]}" --output-file test-out/public-clash.ts --tag-key amount > test-out/public-clash.summary.json
echo $? > test-out/public-clash.status
"${gen[@]}" --output-file test-out/public-badkey.ts --tag-key not-an-identifier 2> test-out/public-badkey.stderr
echo $? > test-out/public-badkey.status
"${gen[@]}" --output-file test-out/public-badopt.ts --option none 2> test-out/public-badopt.stderr
echo $? > test-out/public-badopt.status
set -e
vp test test/public.test.ts test/json.test.ts test/schema.test.ts test/verify/ts-model.test.ts
echo "PUBLIC PASS"
