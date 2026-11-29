.PHONY: check-samples

GO_SOURCES += samples/value-server/main.go
CHECK_TARGETS += check-samples

check-samples:
	bash ../../maint/Go/test-samples.sh
