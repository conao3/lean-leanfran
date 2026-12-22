LEANFRAN_CLI ?= $(abspath ../../../.lake/build/bin/leanfran)
OUT := $(abspath ../test-out/samples)
RUNTIME := $(abspath ../src/Leanfran/Leanfran.csproj)

.PHONY: test verify
# The samples run in a copy, so that generated code and build outputs stay out of the sources.
test:
	rm -rf "$(OUT)"
	mkdir -p "$(OUT)"
	cp ../NuGet.config "$(OUT)/"
	set -e; for sample in pricing:Pricing sum-to:SumTo; do \
		dir="$${sample%%:*}"; project="$${sample##*:}"; \
		cp -R "$$dir" "$(OUT)/"; \
		(cd "$(OUT)/$$dir" && "$(LEANFRAN_CLI)" generate && \
			dotnet build "$$project.csproj" -c Release --artifacts-path "$(OUT)/artifacts" --disable-build-servers \
				-v quiet -warnaserror -p:NuGetAudit=false -p:LeanfranProject="$(RUNTIME)" && \
			dotnet "$(OUT)/artifacts/bin/$$project/release/$$project.dll"); \
	done

verify: ;
