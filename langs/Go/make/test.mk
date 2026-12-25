.PHONY: test test-diff test-runtime lint test-determinism

CHECK_TARGETS += test

test: test-runtime lint test-diff test-determinism

test-runtime:
	go vet ./...
	go vet ../../maint/Go/gen-externs/main.go
	go vet ../../maint/Go/fuzz-gen/main.go
	go vet ../../maint/Go/numeric/main.go
	CGO_ENABLED=0 go test ./...

# The findings do not depend on the version of Go, so only the first version runs the linter.
lint:
	golangci-lint run ../../maint/Go/gen-externs/main.go
	golangci-lint run ../../maint/Go/fuzz-gen/main.go
	golangci-lint run ../../maint/Go/numeric/main.go
	golangci-lint run

test-diff:
	bash ../../maint/Go/test-diff.sh

test-determinism:
	bash ../../maint/Go/test-determinism.sh
