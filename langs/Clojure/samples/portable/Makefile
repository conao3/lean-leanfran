.PHONY: test
test:
	clojure -M:test -m demo.checks
	clojure -J-XX:TieredStopAtLevel=4 -J-Xmx3g -M:test:cljs -m cljs.main -t nodejs -O advanced -d ../../test-out/portable-adv -o ../../test-out/portable-adv.js -c demo.checks
	node ../../test-out/portable-adv.js
