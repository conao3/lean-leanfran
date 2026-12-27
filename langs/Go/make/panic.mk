.PHONY: test-panic

GO_SOURCES += testdata/panic

test-panic:
	bash ../../maint/Go/test-panic.sh
