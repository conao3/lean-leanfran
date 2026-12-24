#!/usr/bin/env python3
import json
import os
import subprocess
import sys
import tempfile


def pg_lit(val, sql_type):
    if val.get("null"):
        return f"NULL::{sql_type}"
    if "bool" in val:
        return "TRUE" if val["bool"] else "FALSE"
    if "int" in val:
        s = val["int"]
        if s.startswith("-"):
            return f"({s})::{sql_type}"
        return f"{s}::{sql_type}"
    if "hex" in val:
        return f"convert_from(decode('{val['hex']}', 'hex'), 'UTF8')"
    raise ValueError(f"Unsupported PG value: {val}")


def pg_val_encode(expr, sql_type):
    if sql_type == "text":
        return f"CASE WHEN ({expr}) IS NULL THEN 'N' ELSE 'H:' || encode(convert_to({expr}, 'UTF8'), 'hex') END"
    if sql_type == "boolean":
        return f"CASE WHEN ({expr}) IS NULL THEN 'N' WHEN ({expr}) THEN 'B:t' ELSE 'B:f' END"
    return f"CASE WHEN ({expr}) IS NULL THEN 'N' ELSE 'I:' || ({expr})::text END"


def expected_encode(val):
    if val.get("null"):
        return "N"
    if "bool" in val:
        return "B:t" if val["bool"] else "B:f"
    if "int" in val:
        return "I:" + val["int"]
    if "hex" in val:
        return "H:" + val["hex"]
    raise ValueError(f"Unsupported expected value: {val}")


def run_psql(sql_text):
    res = subprocess.run(
        ["psql", "-X", "-q", "-A", "-t", "-F", "\t", "-v", "ON_ERROR_STOP=1"],
        input=sql_text,
        check=False,
        text=True,
        capture_output=True,
    )
    if res.returncode != 0:
        sys.stderr.write(f"psql failed (rc={res.returncode}):\n{res.stderr}\n")
        sys.exit(1)
    return res.stdout


def pick_hot_indices(rows, max_rows=14):
    """Select boundary-rich rows covering 0, -1, 1, MIN, MAX, and NULL/outside rows."""
    hot_ints = {
        "0",
        "-1",
        "1",
        "-32768",
        "32767",
        "-2147483648",
        "2147483647",
        "-9223372036854775808",
        "9223372036854775807",
    }
    chosen = []
    seen = set()

    def add(i):
        if 0 <= i < len(rows) and i not in seen:
            seen.add(i)
            chosen.append(i)

    # First & last rows (include outside/NULL rows at end)
    for i in (0, 1, len(rows) - 3, len(rows) - 2, len(rows) - 1):
        add(i)
    # Prioritize rows containing hot boundary integers (0, -1, 1, MIN, MAX) or NULL
    for i, row in enumerate(rows):
        if len(chosen) >= max_rows:
            break
        if any(x.get("null") or x.get("int") in hot_ints for x in row["inputs"]):
            add(i)
    # Fill remaining slots evenly across the array
    if len(chosen) < max_rows and rows:
        step = max(1, len(rows) // max_rows)
        for i in range(0, len(rows), step):
            if len(chosen) >= max_rows:
                break
            add(i)
    return sorted(chosen)


def pg_version():
    ver = run_psql("SHOW server_version;\n").strip()
    assert ver.startswith("18."), f"Expected PostgreSQL 18.x, got {ver!r}"
    return ver


def test_postgres(gen_bin):
    ver = pg_version()
    raw = subprocess.check_output([gen_bin, "postgresql"], text=True)
    data = json.loads(raw)
    cases = data["cases"]
    assert len(cases) > 0, "no postgresql cases"

    # 1. Install all functions at once
    ddl = "\n".join(c["sql"] for c in cases) + "\n"
    run_psql(ddl)

    total_table = 0
    total_lit = 0
    total_mixed = 0
    total_prep = 0
    inlined = 0

    for idx, c in enumerate(cases):
        fn = c["function"]
        params = c["params"]
        res_ty = c["result"]["sql_type"]
        vecs = c["vectors"]
        tbl = f"t_l3_{idx}"

        # Path 1: Table scan for ALL vectors
        cols = ["rid integer"] + [f"p{i} {p['sql_type']}" for i, p in enumerate(params)]
        args = ", ".join(f"p{i}" for i in range(len(params)))
        call_expr = f'"{fn}"({args})'
        lines = [f"CREATE TEMP TABLE {tbl} ({', '.join(cols)});"]
        if vecs:
            vals_sql = []
            for r, v in enumerate(vecs):
                row_items = [str(r)] + [
                    pg_lit(v["inputs"][i], params[i]["sql_type"])
                    for i in range(len(params))
                ]
                vals_sql.append("(" + ", ".join(row_items) + ")")
            lines.append(f"INSERT INTO {tbl} VALUES " + ",\n".join(vals_sql) + ";")
        lines.append(
            f"SELECT rid, pg_typeof({call_expr}), {pg_val_encode(call_expr, res_ty)} "
            f"FROM {tbl} ORDER BY rid;"
        )
        out = run_psql("\n".join(lines) + "\n")
        rows = [line.split("\t") for line in out.splitlines() if line]
        if len(rows) != len(vecs):
            raise AssertionError(
                f"PG table row count mismatch in {c['name']}: got {len(rows)} want {len(vecs)}"
            )
        for r, (rid_s, got_ty, got_val) in enumerate(rows):
            v = vecs[r]
            want_ty = v["expected_type"]
            want_val = expected_encode(v["expected"])
            if int(rid_s) != r or got_ty != want_ty or got_val != want_val:
                raise AssertionError(
                    f"PG table mismatch in {c['name']} row {r} inputs={v['inputs']}: "
                    f"got ({got_ty}, {got_val}) want ({want_ty}, {want_val})"
                )
        total_table += len(vecs)

        # Select boundary-rich indices covering 0, -1, 1, MIN, MAX, and NULL rows
        sample_idxs = pick_hot_indices(vecs, max_rows=14)

        # Path 2: All-literal calls
        lit_lines = []
        for r in sample_idxs:
            v = vecs[r]
            largs = ", ".join(
                pg_lit(v["inputs"][i], params[i]["sql_type"])
                for i in range(len(params))
            )
            lcall = f'"{fn}"({largs})'
            lit_lines.append(
                f"SELECT {r}, pg_typeof({lcall}), {pg_val_encode(lcall, res_ty)};"
            )
        if lit_lines:
            lout = run_psql("\n".join(lit_lines) + "\n")
            lrows = [line.split("\t") for line in lout.splitlines() if line]
            assert len(lrows) == len(sample_idxs)
            for k, (rid_s, got_ty, got_val) in enumerate(lrows):
                r = sample_idxs[k]
                v = vecs[r]
                want_ty = v["expected_type"]
                want_val = expected_encode(v["expected"])
                if got_ty != want_ty or got_val != want_val:
                    raise AssertionError(
                        f"PG literal mismatch in {c['name']} row {r}: got ({got_ty}, {got_val}) want ({want_ty}, {want_val})"
                    )
            total_lit += len(sample_idxs)

        # Path 3: Mixed column + literal calls (crucial for PG constant folding during inlining!)
        nparams = len(params)
        if 2 <= nparams <= 3 and sample_idxs:
            mix_lines = [f"CREATE TEMP TABLE {tbl}_m ({', '.join(cols)});"]
            mix_vals = []
            for r in sample_idxs:
                v = vecs[r]
                row_items = [str(r)] + [
                    pg_lit(v["inputs"][i], params[i]["sql_type"])
                    for i in range(nparams)
                ]
                mix_vals.append("(" + ", ".join(row_items) + ")")
            mix_lines.append(
                f"INSERT INTO {tbl}_m VALUES " + ",\n".join(mix_vals) + ";"
            )
            # For each non-empty proper subset mask of literal args, test every sample row's literals against matching row
            expected_mix = []
            for mask in range(1, (1 << nparams) - 1):
                for r in sample_idxs:
                    v = vecs[r]
                    margs = []
                    for i in range(nparams):
                        if (mask >> i) & 1:
                            margs.append(pg_lit(v["inputs"][i], params[i]["sql_type"]))
                        else:
                            margs.append(f"p{i}")
                    mcall = f'"{fn}"({", ".join(margs)})'
                    mix_lines.append(
                        f"SELECT {r}, pg_typeof({mcall}), {pg_val_encode(mcall, res_ty)} "
                        f"FROM {tbl}_m WHERE rid = {r};"
                    )
                    expected_mix.append((r, v))
            mout = run_psql("\n".join(mix_lines) + "\n")
            mrows = [line.split("\t") for line in mout.splitlines() if line]
            assert len(mrows) == len(expected_mix)
            for (r, v), (rid_s, got_ty, got_val) in zip(expected_mix, mrows):
                want_ty = v["expected_type"]
                want_val = expected_encode(v["expected"])
                if got_ty != want_ty or got_val != want_val:
                    raise AssertionError(
                        f"PG mixed mismatch in {c['name']} row {r}: got ({got_ty}, {got_val}) want ({want_ty}, {want_val})"
                    )
            total_mixed += len(expected_mix)

        # Path 4: PREPARE / EXECUTE
        if sample_idxs:
            if nparams > 0:
                ptypes = ", ".join(p["sql_type"] for p in params)
                pargs = ", ".join(f"${i + 1}" for i in range(nparams))
                pcall = f'"{fn}"({pargs})'
                prep_lines = [
                    f"PREPARE p_{idx} ({ptypes}) AS SELECT pg_typeof({pcall}), {pg_val_encode(pcall, res_ty)};"
                ]
                for r in sample_idxs:
                    v = vecs[r]
                    eargs = ", ".join(
                        pg_lit(v["inputs"][i], params[i]["sql_type"])
                        for i in range(nparams)
                    )
                    prep_lines.append(f"EXECUTE p_{idx}({eargs});")
            else:
                pcall = f'"{fn}"()'
                prep_lines = [
                    f"PREPARE p_{idx} AS SELECT pg_typeof({pcall}), {pg_val_encode(pcall, res_ty)};",
                    f"EXECUTE p_{idx};",
                ]
            pout = run_psql("\n".join(prep_lines) + "\n")
            prows = [line.split("\t") for line in pout.splitlines() if line]
            check_idxs = sample_idxs if nparams > 0 else [0]
            assert len(prows) == len(check_idxs)
            for r, (got_ty, got_val) in zip(check_idxs, prows):
                v = vecs[r]
                want_ty = v["expected_type"]
                want_val = expected_encode(v["expected"])
                if got_ty != want_ty or got_val != want_val:
                    raise AssertionError(
                        f"PG PREPARE mismatch in {c['name']} row {r}: got ({got_ty}, {got_val}) want ({want_ty}, {want_val})"
                    )
            total_prep += len(check_idxs)

        # EXPLAIN (VERBOSE, COSTS OFF) inline check
        exp_lines = [
            f"CREATE TEMP TABLE {tbl}_e ({', '.join(cols)});",
            f"EXPLAIN (VERBOSE, COSTS OFF) SELECT {call_expr} FROM {tbl}_e;",
        ]
        exp_out = run_psql("\n".join(exp_lines) + "\n")
        if f"{fn}(" in exp_out:
            raise AssertionError(f"PG function {fn} was NOT inlined!\n{exp_out}")
        inlined += 1

    print(
        f"PostgreSQL {ver} L3 OK: {len(cases)} cases "
        f"(table={total_table}, literal={total_lit}, mixed={total_mixed}, prepare={total_prep}, inlined={inlined}/{len(cases)})"
    )


def sqlite_lit(val):
    if val.get("null"):
        return "NULL"
    if "bool" in val:
        return "1" if val["bool"] else "0"
    if "int" in val:
        s = val["int"]
        return f"({s})" if s.startswith("-") else s
    if "hex" in val:
        h = val["hex"]
        return "''" if h == "" else f"CAST(X'{h}' AS TEXT)"
    if "real" in val:
        return f"CAST({val['real']} AS REAL)"
    if "blob" in val:
        return f"X'{val['blob']}'"
    raise ValueError(f"Unsupported SQLite value: {val}")


def sqlite_val_encode(expr):
    return (
        f"CASE typeof({expr}) "
        f"WHEN 'null' THEN 'N' "
        f"WHEN 'integer' THEN 'I:' || CAST({expr} AS TEXT) "
        f"WHEN 'text' THEN 'H:' || lower(hex(CAST({expr} AS BLOB))) "
        f"ELSE 'OTHER:' || typeof({expr}) END"
    )


def sqlite_expected_encode(val):
    if val.get("null"):
        return "N"
    if "bool" in val:
        return "I:1" if val["bool"] else "I:0"
    if "int" in val:
        return "I:" + val["int"]
    if "hex" in val:
        return "H:" + val["hex"]
    raise ValueError(f"Unsupported SQLite expected: {val}")


def run_sqlite3(db_path, sql_text, check=True):
    res = subprocess.run(
        ["sqlite3", "-batch", "-noheader", "-separator", "\t", db_path],
        input=sql_text,
        check=False,
        text=True,
        capture_output=True,
    )
    if check and res.returncode != 0:
        sys.stderr.write(f"sqlite3 failed (rc={res.returncode}):\n{res.stderr}\n")
        sys.exit(1)
    return res


def test_sqlite(gen_bin):
    ver = run_sqlite3(":memory:", "SELECT sqlite_version();\n").stdout.strip()
    assert ver.startswith("3."), f"Expected SQLite 3.x, got {ver!r}"
    raw = subprocess.check_output([gen_bin, "sqlite"], text=True)
    data = json.loads(raw)
    cases = data["cases"]
    rejected = data["rejected"]
    assert len(cases) > 0, "no sqlite cases"
    assert len(rejected) >= 10, (
        f"expected >=10 sqlite >64-bit rejections, got {len(rejected)}"
    )

    total_expr = 0
    total_check = 0

    with tempfile.TemporaryDirectory(prefix="lfsql_lite_") as td:
        db = os.path.join(td, "l3.db")
        for idx, c in enumerate(cases):
            mode = c["mode"]
            params = c["params"]
            vecs = c["vectors"]
            expr_sql = c["sql"]
            tbl = f"t_l3_{idx}"

            if mode == "expr":
                # Use non-STRICT table with no affinity so out-of-domain real/blob/text/NULL stay raw!
                cols = ["rid INTEGER"] + [f"[{p['name']}]" for p in params]
                lines = [
                    ".bail on",
                    ".limit expr_depth 1000",
                    f"CREATE TABLE {tbl} ({', '.join(cols)});",
                ]
                if vecs:
                    vals_sql = []
                    for r, v in enumerate(vecs):
                        row_items = [str(r)] + [
                            sqlite_lit(v["inputs"][i]) for i in range(len(params))
                        ]
                        vals_sql.append("(" + ", ".join(row_items) + ")")
                    lines.append(
                        f"INSERT INTO {tbl} VALUES " + ",\n".join(vals_sql) + ";"
                    )
                lines.append(
                    f"SELECT rid, typeof({expr_sql}), {sqlite_val_encode(expr_sql)} "
                    f"FROM {tbl} ORDER BY rid;"
                )
                res = run_sqlite3(db, "\n".join(lines) + "\n")
                rows = [line.split("\t") for line in res.stdout.splitlines() if line]
                if len(rows) != len(vecs):
                    raise AssertionError(
                        f"SQLite expr row count mismatch in {c['name']}: got {len(rows)} want {len(vecs)}"
                    )
                for r, (rid_s, got_ty, got_val) in enumerate(rows):
                    v = vecs[r]
                    want_ty = v["expected_type"]
                    want_val = sqlite_expected_encode(v["expected"])
                    if int(rid_s) != r or got_ty != want_ty or got_val != want_val:
                        raise AssertionError(
                            f"SQLite expr mismatch in {c['name']} row {r} inputs={v['inputs']}: "
                            f"got ({got_ty}, {got_val}) want ({want_ty}, {want_val})"
                        )
                    if got_ty == "real":
                        raise AssertionError(
                            f"SQLite silent REAL promotion in {c['name']} row {r}!"
                        )
                total_expr += len(vecs)
            elif mode == "check":
                # Include a hostile [true] column = 0 AND test on non-STRICT table to catch any leakage!
                cols = ["[true] INTEGER DEFAULT 0"] + [
                    f"[{p['name']}]"
                    + (" TEXT COLLATE NOCASE" if p["sql_type"] == "TEXT" else "")
                    for p in params
                ]
                col_names = ", ".join(f"[{p['name']}]" for p in params)
                setup = (
                    ".bail on\n"
                    ".limit expr_depth 1000\n"
                    f"CREATE TABLE {tbl} ({', '.join(cols)}, {expr_sql});\n"
                )
                run_sqlite3(db, setup)
                for r, v in enumerate(vecs):
                    want_ok = v["expected"]["bool"]
                    row_vals = ", ".join(
                        sqlite_lit(v["inputs"][i]) for i in range(len(params))
                    )
                    stmt = f"INSERT INTO {tbl} ({col_names}) VALUES ({row_vals});\n"
                    res = run_sqlite3(db, stmt, check=False)
                    if want_ok:
                        if res.returncode != 0:
                            raise AssertionError(
                                f"SQLite check unexpectedly rejected {c['name']} row {r} inputs={v['inputs']}: {res.stderr}"
                            )
                    else:
                        if res.returncode == 0:
                            raise AssertionError(
                                f"SQLite check unexpectedly ACCEPTED {c['name']} row {r} inputs={v['inputs']}"
                            )
                        if "CHECK constraint failed" not in res.stderr:
                            raise AssertionError(
                                f"SQLite check failed for wrong reason in {c['name']} row {r}: {res.stderr}"
                            )
                total_check += len(vecs)
            else:
                raise AssertionError(f"Unexpected SQLite mode: {mode}")

    print(
        f"SQLite {ver} L3 OK: {len(cases)} cases "
        f"(expr={total_expr}, check={total_check}, >64bit_rejected={len(rejected)})"
    )


def main():
    if len(sys.argv) != 3 or sys.argv[1] not in ("postgresql", "sqlite"):
        sys.stderr.write("usage: run-l3.py <postgresql|sqlite> <sql-l3-gen-bin>\n")
        sys.exit(2)
    dialect, gen_bin = sys.argv[1], sys.argv[2]
    if dialect == "postgresql":
        test_postgres(gen_bin)
    else:
        test_sqlite(gen_bin)


if __name__ == "__main__":
    main()
