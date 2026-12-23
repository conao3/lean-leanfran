# The JAR to publish and its checks. Included by ../Makefile.
.PHONY: jar-bundle check-publish

# pom.xml packs these two directories without compiling anything.
BUNDLE_CLASSES := test-out/bundle-classes
BUNDLE_JAVADOC := test-out/bundle-javadoc
# The time of the entries in the extractor JAR, as project.build.outputTimestamp in pom.xml.
BUNDLE_DATE := 2026-01-01T00:00:00Z

# translate needs build, so build cannot have this as a prerequisite.
# The extractor is packed again with sorted entries and a fixed time, so that equal classes give equal bytes.
jar-bundle: translate
	rm -rf $(BUNDLE_CLASSES) $(BUNDLE_JAVADOC)
	mkdir -p $(BUNDLE_CLASSES) $(BUNDLE_JAVADOC)/META-INF
	cp -R test-out/classes/. $(CLI_CLASSES)/. $(TRANSLATE_CLASSES)/. $(BUNDLE_CLASSES)/
	cd $(EXTRACTOR_CLASSES) && find . -type f | LC_ALL=C sort | sed 's|^\./||' > ../extractor-entries
	rm $(BUNDLE_CLASSES)/META-INF/leanfran-kotlin/extractor.jar
	cd $(EXTRACTOR_CLASSES) && jar --create --no-manifest --date=$(BUNDLE_DATE) \
	    --file ../bundle-classes/META-INF/leanfran-kotlin/extractor.jar @../extractor-entries
	jar --update --file $(JAR) -C $(BUNDLE_CLASSES) .
	cp src/javadoc/README $(BUNDLE_JAVADOC)/README
	cp ../../LICENSE $(BUNDLE_JAVADOC)/META-INF/LICENSE

check-cli: check-publish

check-publish: jar-bundle
	$(MAINT)/test-publish.sh
