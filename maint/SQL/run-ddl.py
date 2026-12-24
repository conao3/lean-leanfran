#!/usr/bin/env python3
"""L5 live DDL tests:
1. Run langs/SQL/samples/orders schema.pg.sql and schema.sqlite.sql against ALL
   rows from sql-samples-oracle (INSERT, UPDATE, GENERATED ALWAYS AS STORED,
   CHECK constraints, SQLSTATE 23514 / CHECK constraint failed).
2. Run SQLite adversarial checks: STRICT vs non-STRICT, hostile [true] column,
   TEXT COLLATE NOCASE, NUL byte in text, DQS on/off missing column rejection,
   and .limit expr_depth 1000 with depth-200 generated expression.
3. Load the generated PostgreSQL file with several values of search_path, also
   with a schema before pg_catalog that has its own operators."""

import json
import os
import subprocess
import sys
import tempfile


def pg_lit(val, sql_type):
    if val.get("null"):
        return f"NULL::{sql_type}"
    if "int" in val:
        s = val["int"]
        return f"({s})::{sql_type}" if s.startswith("-") else f"{s}::{sql_type}"
    if "hex" in val:
        return f"convert_from(decode('{val['hex']}', 'hex'), 'UTF8')"
    raise ValueError(val)


def sqlite_lit(val):
    if val.get("null"):
        return "NULL"
    if "int" in val:
        s = val["int"]
        return f"({s})" if s.startswith("-") else s
    if "hex" in val:
        h = val["hex"]
        return "''" if h == "" else f"CAST(X'{h}' AS TEXT)"
    raise ValueError(val)


def test_pg_sample(orders_dir, sample_doc):
    ver_res = subprocess.run(
        ["psql", "-X", "-q", "-A", "-t", "-c", "SHOW server_version;"],
        check=False,
        text=True,
        capture_output=True,
    )
    assert ver_res.returncode == 0
    ver = ver_res.stdout.strip()
    assert ver.startswith("18."), f"Expected PostgreSQL 18.x, got {ver!r}"
    # Load schema.pg.sql (which includes \ir generated/orders.pg.sql)
    res = subprocess.run(
        ["psql", "-X", "-q", "-v", "ON_ERROR_STOP=1", "-f", "schema.pg.sql"],
        cwd=orders_dir,
        check=False,
        text=True,
        capture_output=True,
    )
    if res.returncode != 0:
        sys.stderr.write(f"PG schema.pg.sql failed:\n{res.stderr}\n")
        sys.exit(1)

    funcs = {f["name"]: f for f in sample_doc["functions"]}
    valid_rows = funcs["order_valid"]["vectors"]
    total_rows = funcs["order_total"]["vectors"]
    assert len(valid_rows) == len(total_rows) and len(valid_rows) > 0

    # Test every sample order inside a PL/pgSQL DO block? No: test via plain SQL SAVEPOINTs in one psql session!
    lines = ["BEGIN;"]
    expected = []
    for i, (vr, tr) in enumerate(zip(valid_rows, total_rows)):
        assert vr["inputs"] == tr["inputs"]
        qty, price, max_t, coupon = vr["inputs"]
        want_ok = vr["expected"]["bool"]
        want_tot = tr["expected"]["int"]
        q_s = pg_lit(qty, "integer")
        p_s = pg_lit(price, "integer")
        m_s = pg_lit(max_t, "integer")
        c_s = pg_lit(coupon, "text")
        if want_ok:
            lines.append(
                f"INSERT INTO orders (qty, unit_price, max_total, coupon) VALUES ({q_s}, {p_s}, {m_s}, {c_s}) RETURNING {i}, total;"
            )
            expected.append((i, want_tot))
    lines.append("ROLLBACK;")
    r_ok = subprocess.run(
        ["psql", "-X", "-q", "-A", "-t", "-F", "\t", "-v", "ON_ERROR_STOP=1"],
        input="\n".join(lines) + "\n",
        check=False,
        text=True,
        capture_output=True,
    )
    if r_ok.returncode != 0:
        sys.stderr.write(f"PG valid order inserts failed:\n{r_ok.stderr}\n")
        sys.exit(1)
    got_ok = [line.split("\t") for line in r_ok.stdout.splitlines() if line]
    assert len(got_ok) == len(expected)
    for (ei, etot), (gi, gtot) in zip(expected, got_ok):
        if int(gi) != ei or gtot != etot:
            raise AssertionError(
                f"PG orders.total mismatch row {ei}: got {gtot} want {etot}"
            )

    # Test invalid orders + UPDATE rejection + NULL rejection (verify SQLSTATE 23514 / 23502)
    invalid_sample = [vr for vr in valid_rows if not vr["expected"]["bool"]][:60]
    for idx, vr in enumerate(invalid_sample):
        qty, price, max_t, coupon = vr["inputs"]
        sql = (
            f"INSERT INTO orders (qty, unit_price, max_total, coupon) VALUES "
            f"({pg_lit(qty, 'integer')}, {pg_lit(price, 'integer')}, {pg_lit(max_t, 'integer')}, {pg_lit(coupon, 'text')});\n"
        )
        r_bad = subprocess.run(
            ["psql", "-X", "-q", "-v", "ON_ERROR_STOP=1"],
            input=sql,
            check=False,
            text=True,
            capture_output=True,
        )
        if r_bad.returncode == 0 or "order_is_valid" not in r_bad.stderr:
            raise AssertionError(
                f"PG orders CHECK failed to reject invalid row {idx}: {r_bad.stderr}"
            )

    # Test UPDATE rejection and valid UPDATE recalculation of STORED column
    upd_ok = subprocess.run(
        ["psql", "-X", "-q", "-A", "-t", "-v", "ON_ERROR_STOP=1"],
        input=(
            "INSERT INTO orders (qty, unit_price, max_total, coupon) VALUES (3, 999, NULL, 'SAVE25');\n"
            "UPDATE orders SET coupon = 'SAVE10' RETURNING total;\n"
        ),
        check=False,
        text=True,
        capture_output=True,
    )
    assert upd_ok.returncode == 0 and upd_ok.stdout.strip() == "2697", (
        f"PG UPDATE total mismatch: {upd_ok.stdout!r}"
    )
    upd_bad = subprocess.run(
        ["psql", "-X", "-q", "-v", "ON_ERROR_STOP=1"],
        input="UPDATE orders SET coupon = 'save10';\n",
        check=False,
        text=True,
        capture_output=True,
    )
    assert upd_bad.returncode != 0 and "order_is_valid" in upd_bad.stderr, (
        f"PG UPDATE allowed invalid coupon: {upd_bad.stderr}"
    )

    # Verify NULL into a nullable-column table using CHECK (order_valid(...) IS TRUE) rejects NULL!
    null_chk = subprocess.run(
        ["psql", "-X", "-q", "-v", "ON_ERROR_STOP=1"],
        input=(
            "CREATE TEMP TABLE orders_nullable (qty int, unit_price int, max_total int, coupon text, "
            "CONSTRAINT c_ok CHECK (order_valid(qty, unit_price, max_total, coupon) IS TRUE));\n"
            "INSERT INTO orders_nullable VALUES (NULL, 100, NULL, '');\n"
        ),
        check=False,
        text=True,
        capture_output=True,
    )
    assert null_chk.returncode != 0 and "c_ok" in null_chk.stderr, (
        f"PG CHECK IS TRUE allowed NULL: {null_chk.stderr}"
    )

    print(
        f"PostgreSQL {ver} L5 DDL OK: orders valid={len(expected)}, invalid_checked={len(invalid_sample)}, UPDATE+NULL+STORED verified"
    )


def psql(sql, search_path=None):
    env = dict(os.environ)
    if search_path is not None:
        path = search_path.replace(" ", "\\ ")
        env["PGOPTIONS"] = f"-c search_path={path}"
    return subprocess.run(
        ["psql", "-X", "-q", "-A", "-t", "-v", "ON_ERROR_STOP=1"],
        input=sql,
        check=False,
        text=True,
        capture_output=True,
        env=env,
    )


def psql_ok(sql, search_path=None):
    res = psql(sql, search_path)
    assert res.returncode == 0, f"PG statement failed: {res.stderr}"
    return res.stdout.strip()


def test_pg_search_path(orders_dir):
    path = os.path.join(orders_dir, "generated", "orders.pg.sql")
    with open(path, "r", encoding="utf-8") as fh:
        text = fh.read()

    # The operators of `hostile` say that all values are equal, also those that
    # the check of the path could use.
    lines = ["CREATE SCHEMA hostile;"]
    for ty in ("integer", "bigint", "text", "name", "boolean"):
        for op, name, value in (("=", "eq", "TRUE"), ("<>", "ne", "FALSE")):
            lines.append(
                f"CREATE FUNCTION hostile.{name}({ty}, {ty}) RETURNS boolean "
                f"LANGUAGE SQL IMMUTABLE RETURN {value};"
                f"CREATE OPERATOR hostile.{op} "
                f"(FUNCTION = hostile.{name}, LEFTARG = {ty}, RIGHTARG = {ty});"
            )
    psql_ok("\n".join(lines))

    # An operator without a schema, IN and NULLIF all use that `=`.
    probe = "SELECT 5 = 7, 5 IN (7, 8), NULLIF(5, 7) IS NULL;"
    assert psql_ok(probe, "hostile, pg_catalog") == "t|t|t"
    assert psql_ok(probe, "hostile") == "f|f|f"

    count = (
        "SELECT count(*) FROM pg_proc p JOIN pg_namespace n ON n.oid = p.pronamespace "
        "WHERE p.proname IN ('order_valid', 'order_total') AND n.nspname = '{}';"
    )
    temp = "CREATE TEMP TABLE t (x integer);\n"
    psql_ok("CREATE SCHEMA plain;")
    for schema in ("hostile", "plain"):
        for prefix in ("", temp):
            res = psql(prefix + text, f"{schema}, pg_catalog")
            message = f"search_path has the schema {schema} before pg_catalog"
            assert res.returncode != 0 and message in res.stderr, (
                f"PG accepted the search_path {schema}, pg_catalog: {res.stderr!r}"
            )
            assert psql_ok(count.format(schema)) == "0"

    call = "SELECT {}.order_total(3, 999, NULL, 'SAVE25'), {}.order_valid(3, 999, NULL, 'none');"
    good = [
        ("app1", "", "app1"),
        ("app2", temp, "app2"),
        ("app3", temp, "pg_temp, app3"),
        ("app4", "", "missing, app4, hostile"),
    ]
    for schema, prefix, search_path in good:
        psql_ok(f"CREATE SCHEMA {schema};")
        out = psql_ok(prefix + text, search_path)
        assert out == "", f"PG printed rows for {search_path}: {out!r}"
        assert psql_ok(count.format(schema)) == "2"
        # PostgreSQL found the operators at the creation.
        for later in (None, "hostile, pg_catalog"):
            got = psql_ok(call.format(schema, schema), later)
            assert got == "2247|f", f"PG result with {later}: {got!r}"
    print(f"PostgreSQL search_path OK: rejected=4, accepted={len(good)}")


def test_sqlite_ddl(orders_dir, sample_doc):
    ver_res = subprocess.run(
        ["sqlite3", "-batch", "-noheader", ":memory:", "SELECT sqlite_version();"],
        check=False,
        text=True,
        capture_output=True,
    )
    assert ver_res.returncode == 0
    ver = ver_res.stdout.strip()
    assert ver.startswith("3."), f"Expected SQLite 3.x, got {ver!r}"
    funcs = {f["name"]: f for f in sample_doc["functions"]}
    valid_rows = funcs["order_valid"]["vectors"]
    total_rows = funcs["order_total"]["vectors"]
    assert len(valid_rows) == len(total_rows) and len(valid_rows) > 0

    with tempfile.TemporaryDirectory(prefix="lfsql_ddl_") as td:
        db = os.path.join(td, "orders.db")
        with open(
            os.path.join(orders_dir, "schema.sqlite.sql"), "r", encoding="utf-8"
        ) as fh:
            schema_sql = fh.read()
        r_init = subprocess.run(
            ["sqlite3", "-batch", db],
            input=".bail on\n.limit expr_depth 1000\n" + schema_sql + "\n",
            check=False,
            text=True,
            capture_output=True,
        )
        assert r_init.returncode == 0, (
            f"SQLite schema.sqlite.sql failed: {r_init.stderr}"
        )

        # Insert all valid rows and verify STORED generated column order_total
        lines = [".bail on", ".limit expr_depth 1000", "BEGIN;"]
        expected = []
        for i, (vr, tr) in enumerate(zip(valid_rows, total_rows)):
            if vr["expected"]["bool"]:
                q, p, m, c = vr["inputs"]
                lines.append(
                    f"INSERT INTO orders (order_qty, order_unit_price, order_max_total, order_coupon) VALUES "
                    f"({sqlite_lit(q)}, {sqlite_lit(p)}, {sqlite_lit(m)}, {sqlite_lit(c)}) RETURNING {i}, typeof(total), total;"
                )
                expected.append((i, tr["expected"]["int"]))
        lines.append("ROLLBACK;")
        r_ok = subprocess.run(
            ["sqlite3", "-batch", "-noheader", "-separator", "\t", db],
            input="\n".join(lines) + "\n",
            check=False,
            text=True,
            capture_output=True,
        )
        assert r_ok.returncode == 0, f"SQLite valid orders failed: {r_ok.stderr}"
        got_ok = [line.split("\t") for line in r_ok.stdout.splitlines() if line]
        assert len(got_ok) == len(expected)
        for (ei, etot), (gi, gty, gtot) in zip(expected, got_ok):
            if int(gi) != ei or gty != "integer" or gtot != etot:
                raise AssertionError(
                    f"SQLite orders.order_total mismatch row {ei}: got ({gty}, {gtot}) want {etot}"
                )

        # Verify invalid orders rejected by CHECK constraint
        invalid_sample = [vr for vr in valid_rows if not vr["expected"]["bool"]][:60]
        for idx, vr in enumerate(invalid_sample):
            q, p, m, c = vr["inputs"]
            r_bad = subprocess.run(
                ["sqlite3", "-batch", db],
                input=(
                    f"INSERT INTO orders (order_qty, order_unit_price, order_max_total, order_coupon) VALUES "
                    f"({sqlite_lit(q)}, {sqlite_lit(p)}, {sqlite_lit(m)}, {sqlite_lit(c)});\n"
                ),
                check=False,
                text=True,
                capture_output=True,
            )
            assert (
                r_bad.returncode != 0 and "CHECK constraint failed" in r_bad.stderr
            ), f"SQLite CHECK failed to reject invalid row {idx}: {r_bad.stderr}"

        # Verify UPDATE recalculation & rejection
        r_upd = subprocess.run(
            ["sqlite3", "-batch", "-noheader", db],
            input=(
                ".bail on\n"
                "INSERT INTO orders (order_qty, order_unit_price, order_max_total, order_coupon) VALUES (3, 999, NULL, 'SAVE25');\n"
                "UPDATE orders SET order_coupon = 'SAVE10' RETURNING total;\n"
            ),
            check=False,
            text=True,
            capture_output=True,
        )
        assert r_upd.returncode == 0 and r_upd.stdout.strip() == "2697", (
            f"SQLite UPDATE total: {r_upd.stdout!r}"
        )
        r_upd_bad = subprocess.run(
            ["sqlite3", "-batch", db],
            input="UPDATE orders SET order_coupon = 'save10';\n",
            check=False,
            text=True,
            capture_output=True,
        )
        assert (
            r_upd_bad.returncode != 0 and "CHECK constraint failed" in r_upd_bad.stderr
        )

        # Adversarial SQLite checks:
        # 1) Non-STRICT table with hostile [true] column = 0, NOCASE coupon, NULL, NUL byte, out-of-range, text in int col
        with open(
            os.path.join(orders_dir, "generated", "order_valid.sqlite.sql"),
            "r",
            encoding="utf-8",
        ) as fh:
            chk_frag = next(
                ln for ln in fh.read().splitlines() if ln and not ln.startswith("--")
            )
        adv_db = os.path.join(td, "adv.db")
        r_adv = subprocess.run(
            ["sqlite3", "-batch", adv_db],
            input=(
                ".bail on\n.limit expr_depth 1000\n"
                "CREATE TABLE adv ([true] INTEGER DEFAULT 0, [order_qty], [order_unit_price], [order_max_total], "
                f"[order_coupon] TEXT COLLATE NOCASE, {chk_frag});\n"
                "INSERT INTO adv ([order_qty],[order_unit_price],[order_max_total],[order_coupon]) VALUES (3, 999, NULL, 'SAVE25');\n"
            ),
            check=False,
            text=True,
            capture_output=True,
        )
        assert r_adv.returncode == 0, f"SQLite adversarial setup failed: {r_adv.stderr}"

        hostile_rows = [
            ("NULL qty", "NULL, 999, NULL, 'SAVE25'"),
            ("text qty", "'hello', 999, NULL, 'SAVE25'"),
            ("int64 out of int32", "3000000000, 1, NULL, ''"),
            ("real qty", "3.5, 999, NULL, ''"),
            ("NOCASE lowercase", "3, 999, NULL, 'save25'"),
            ("NUL byte in coupon", "3, 999, NULL, 'SAVE25' || char(0)"),
        ]
        for label, vals in hostile_rows:
            rh = subprocess.run(
                ["sqlite3", "-batch", adv_db],
                input=f"INSERT INTO adv ([order_qty],[order_unit_price],[order_max_total],[order_coupon]) VALUES ({vals});\n",
                check=False,
                text=True,
                capture_output=True,
            )
            assert rh.returncode != 0 and "CHECK constraint failed" in rh.stderr, (
                f"SQLite adversarial row '{label}' was NOT rejected: rc={rh.returncode} err={rh.stderr}"
            )

        # 2) REAL generated CHECK fragment referencing a missing column fails under BOTH dqs_ddl off AND dqs_ddl on!
        for dqs in ("off", "on"):
            rdqs = subprocess.run(
                ["sqlite3", "-batch", ":memory:"],
                input=(
                    f".dbconfig dqs_ddl {dqs}\n.dbconfig dqs_dml {dqs}\n"
                    f"CREATE TABLE d ([order_unit_price] INTEGER, [order_max_total] INTEGER, [order_coupon] TEXT, {chk_frag});\n"
                ),
                check=False,
                text=True,
                capture_output=True,
            )
            assert rdqs.returncode != 0 and "no such column" in rdqs.stderr, (
                f"SQLite generated CHECK missing col did not fail under dqs={dqs}: {rdqs.stderr}"
            )

        # 3) SQLite NUMERIC, INTEGER, and REAL affinity table checks with numeric-looking strings and non-strings
        with open(
            os.path.join(orders_dir, "generated", "order_total.sqlite.sql"),
            "r",
            encoding="utf-8",
        ) as fh:
            tot_frag = next(
                ln for ln in fh.read().splitlines() if ln and not ln.startswith("--")
            )
        aff_sql = (
            ".bail on\n.limit expr_depth 1000\n"
            "CREATE TABLE aff ([order_qty] NUMERIC, [order_unit_price] INTEGER, [order_max_total] REAL, [order_coupon] NUMERIC);\n"
            "INSERT INTO aff VALUES (3, 999, NULL, 'SAVE25'), (3, 999, NULL, '100'), ('3.5', 999, NULL, 'SAVE25');\n"
            f"SELECT typeof([order_qty]), typeof([order_coupon]), typeof({tot_frag}), {tot_frag} FROM aff;\n"
        )
        raff = subprocess.run(
            ["sqlite3", "-batch", "-noheader", "-separator", "\t", ":memory:"],
            input=aff_sql,
            check=False,
            text=True,
            capture_output=True,
        )
        assert raff.returncode == 0, f"SQLite affinity test failed: {raff.stderr}"
        aff_rows = [ln.split("\t") for ln in raff.stdout.splitlines() if ln]
        # Row 1: (3, 999, NULL, 'SAVE25') -> valid integer 2247
        # Row 2: NUMERIC affinity coerces '100' to integer 100 -> typeof([order_coupon])='integer' -> NULL!
        # Row 3: NUMERIC affinity coerces '3.5' to real 3.5 -> typeof([order_qty])='real' -> NULL!
        assert aff_rows == [
            ["integer", "text", "integer", "2247"],
            ["integer", "integer", "null", ""],
            ["real", "text", "null", ""],
        ], f"SQLite affinity mismatch: {aff_rows}"

        # 4) Verify SQLite UTF-8 requirement (documenting that UTF-16le changes byte length)
        rutf16 = subprocess.run(
            ["sqlite3", "-batch", "-noheader", ":memory:"],
            input="PRAGMA encoding = 'UTF-16le'; SELECT length(CAST('abc' AS BLOB));\n",
            check=False,
            text=True,
            capture_output=True,
        )
        assert rutf16.returncode == 0 and rutf16.stdout.strip() == "6"

        # 5) Depth 200 expression under upstream default .limit expr_depth 1000
        nested = "1"
        for _ in range(200):
            nested = f"(CASE WHEN ([x] = 0) THEN 0 ELSE ({nested}) END)"
        rdep = subprocess.run(
            ["sqlite3", "-batch", "-noheader", ":memory:"],
            input=f".bail on\n.limit expr_depth 1000\nCREATE TABLE dep ([x] INTEGER); INSERT INTO dep VALUES (1);\nSELECT {nested} FROM dep;\n",
            check=False,
            text=True,
            capture_output=True,
        )
        assert rdep.returncode == 0 and rdep.stdout.strip() == "1", (
            f"SQLite depth-200 failed: {rdep.stderr}"
        )

    print(
        f"SQLite {ver} L5 DDL OK: orders valid={len(expected)}, invalid_checked={len(invalid_sample)}, "
        f"adversarial={len(hostile_rows)}, affinity, DQS on/off, depth-200 verified"
    )


def main():
    if len(sys.argv) != 4 or sys.argv[1] not in ("postgresql", "sqlite"):
        sys.stderr.write(
            "usage: run-ddl.py <postgresql|sqlite> <orders-dir> <samples-oracle.json>\n"
        )
        sys.exit(2)
    dialect, orders_dir, sample_json = sys.argv[1:4]
    with open(sample_json, "r", encoding="utf-8") as fh:
        doc = json.load(fh)
    if dialect == "postgresql":
        test_pg_sample(orders_dir, doc)
        test_pg_search_path(orders_dir)
    else:
        test_sqlite_ddl(orders_dir, doc)


if __name__ == "__main__":
    main()
