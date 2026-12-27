# The JAR to publish and its checks. Included by ../Makefile.
.PHONY: jar-bundle check-publish

# pom.xml packs these two directories without compiling anything.
BUNDLE_CLASSES := test-out/bundle-classes
BUNDLE_JAVADOC := test-out/bundle-javadoc

# The host JARs need no Lean, so the publish job and the shared tests can build them without Lake.
jar-bundle: $(BUNDLE_JAVADOC).built

$(BUNDLE_JAVADOC).built: $(JAR) src/javadoc/README ../../LICENSE
	rm -rf $(BUNDLE_CLASSES) $(BUNDLE_JAVADOC)
	mkdir -p $(BUNDLE_CLASSES) $(BUNDLE_JAVADOC)/META-INF
	cp -R $(API_CLASSES)/. $(CLI_CLASSES)/. $(TRANSLATE_CLASSES)/. $(BUNDLE_CLASSES)/
	cp src/javadoc/README $(BUNDLE_JAVADOC)/README
	cp ../../LICENSE $(BUNDLE_JAVADOC)/META-INF/LICENSE
	touch $@

check-cli: check-publish

PUBLISH_SCRIPTS = $(MAINT)/test-publish.sh
check-publish: jar-bundle
	$(PUBLISH_SCRIPTS)
