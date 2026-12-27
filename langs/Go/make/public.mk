.PHONY: test-public

GO_SOURCES += testdata/public

test-public:
	bash ../../maint/Go/test-public.sh
