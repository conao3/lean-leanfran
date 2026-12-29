.DEFAULT_GOAL := test
.PHONY: test verify generate

SQL_CLI ?= $(abspath ../.lake/build/bin/leanfran-sql-dev)
OUT := $(abspath ../test-out/samples)
FILES := orders.pg.sql order_valid.sqlite.sql order_total.sqlite.sql

# generate <options> <output file>
orders = cd orders && lake env $(SQL_CLI) module generate --module-name Orders $(1) --output text --output-file "$(OUT)/$(2)"

# Lake checks the theorems of the samples when it builds them.
generate:
	mkdir -p "$(OUT)"
	lake -d .. build -v leanfran-sql-dev
	lake -d orders build -v
	$(call orders,--dialect postgresql --roots Orders.orderValid Orders.orderTotal,orders.pg.sql)
	$(call orders,--dialect sqlite --mode check --roots Orders.orderValid,order_valid.sqlite.sql)
	$(call orders,--dialect sqlite --mode expr --roots Orders.orderTotal,order_total.sqlite.sql)

# The oracle computes the results of the sample orders with Lean's C backend and compares the known ones.
test: generate
	lake -d .. build -v sql-samples-oracle
	../.lake/build/bin/sql-samples-oracle > "$(OUT)/orders.json"
	test -s "$(OUT)/orders.json"

# The committed files are those that the generator writes, and the SQLite schema contains them.
verify: generate
	set -e; for file in $(FILES); do cmp "$(OUT)/$$file" "orders/generated/$$file"; done
	set -e; for file in order_valid order_total; do \
		tail -n 1 "orders/generated/$$file.sqlite.sql" > "$(OUT)/$$file.expression"; \
		grep -qFf "$(OUT)/$$file.expression" orders/schema.sqlite.sql || \
			{ echo "orders/schema.sqlite.sql does not contain $$file.sqlite.sql" >&2; exit 1; }; \
	done
	! grep -rnw sorry --include='*.lean' --exclude-dir=.lake orders
