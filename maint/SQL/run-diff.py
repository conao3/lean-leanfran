#!/usr/bin/env python3
"""L4 live DB differential test: compare sql-oracle (Lean C backend) against
generated SQL from `leanfran --lang sql` on live PostgreSQL 18.7 (4 paths +
pg_typeof + EXPLAIN inline + ci collation) and live SQLite 3.54.1 (3 paths +
typeof != real + outside-domain NULL + --batch)."""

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
        return f"({s})::{sql_type}" if s.startswith("-") else f"{s}::{sql_type}"
    if "hex" in val:
        return f"convert_from(decode('{val['hex']}', 'hex'), 'UTF8')"
    raise ValueError(f"Unsupported PG value: {val}")


def pg_val_encode(expr, sql_type):
    if sql_type == "text":
        return f"CASE WHEN ({expr}) IS NULL THEN 'N' ELSE 'H:' || encode(convert_to({expr}, 'UTF8'), 'hex') END"
    if sql_type == "boolean":
        return f"CASE WHEN ({expr}) IS NULL THEN 'N' WHEN ({expr}) THEN 'B:t' ELSE 'B:f' END"
    return f"CASE WHEN ({expr}) IS NULL THEN 'N' ELSE 'I:' || ({expr})::text END"


def expected_encode_pg(val):
    if val.get("null"):
        return "N"
    if "bool" in val:
        return "B:t" if val["bool"] else "B:f"
    if "int" in val:
        return "I:" + val["int"]
    if "hex" in val:
        return "H:" + val["hex"]
    raise ValueError(f"Unsupported PG expected: {val}")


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


def run_leanfran(cli, sql_dir, args):
    cmd = ["lake", "-d", sql_dir, "env", cli, "--lang", "sql"] + args
    res = subprocess.run(cmd, check=False, text=True, capture_output=True)
    if res.returncode != 0:
        sys.stderr.write(
            f"leanfran failed (rc={res.returncode}): {' '.join(cmd)}\n{res.stderr}\n"
        )
        sys.exit(1)
    return res.stdout


def pick_hot_indices(rows, max_rows=12):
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

    for i in (0, 1, len(rows) - 3, len(rows) - 2, len(rows) - 1):
        add(i)
    for i, row in enumerate(rows):
        if len(chosen) >= max_rows:
            break
        if any(x.get("null") or x.get("int") in hot_ints for x in row["inputs"]):
            add(i)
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


def test_postgres(cli, sql_dir, oracle):
    ver = pg_version()
    funcs = [f for f in oracle["functions"] if "postgresql" in f["dialects"]]
    roots = [f["lean"] for f in funcs]
    with tempfile.TemporaryDirectory(prefix="lfsql_pgdiff_") as td:
        out_sql = os.path.join(td, "operations.pg.sql")
        summary_raw = run_leanfran(
            cli,
            sql_dir,
            [
                "module",
                "generate",
                "--module-name",
                oracle["module"],
                "--namespace",
                oracle["namespace"],
                "--dialect",
                "postgresql",
                "--output-file",
                out_sql,
                "--roots",
            ]
            + roots,
        )
        summary = json.loads(summary_raw)
        assert len(summary) == 1 and len(summary[0]["functions"]) == len(funcs)
        with open(out_sql, "r", encoding="utf-8") as fh:
            ddl = fh.read()
        run_psql(ddl)
        expr_paths, check_paths, param_names = fragments(
            cli, sql_dir, oracle, funcs, td, "postgresql"
        )

        total_table = 0
        total_lit = 0
        total_mixed = 0
        total_prep = 0
        inlined = 0

        for idx, f in enumerate(funcs):
            fn = f["name"]
            params = f["params"]
            res_ty = f["result"]["postgresql"]
            all_rows = f["vectors"] + f["outside"].get("postgresql", [])
            tbl = f"t_diff_{idx}"
            cols = ["rid integer"] + [
                f"p{i} {p['postgresql']}" for i, p in enumerate(params)
            ]
            args = ", ".join(f"p{i}" for i in range(len(params)))
            call_expr = f'"{fn}"({args})'

            # Path 1: Table scan (all vectors + outside NULL rows)
            lines = [f"CREATE TEMP TABLE {tbl} ({', '.join(cols)});"]
            if all_rows:
                vals = []
                for r, row in enumerate(all_rows):
                    items = [str(r)] + [
                        pg_lit(row["inputs"][i], params[i]["postgresql"])
                        for i in range(len(params))
                    ]
                    vals.append("(" + ", ".join(items) + ")")
                lines.append(f"INSERT INTO {tbl} VALUES " + ",\n".join(vals) + ";")
            setup = lines.copy()
            lines.append(
                f"SELECT rid, pg_typeof({call_expr}), {pg_val_encode(call_expr, res_ty)} FROM {tbl} ORDER BY rid;"
            )
            out = run_psql("\n".join(lines) + "\n")
            got = [line.split("\t") for line in out.splitlines() if line]
            assert len(got) == len(all_rows), (
                f"PG row count mismatch in {fn}: {len(got)} vs {len(all_rows)}"
            )
            for r, (rid_s, got_ty, got_val) in enumerate(got):
                row = all_rows[r]
                want_val = expected_encode_pg(row["expected"])
                if int(rid_s) != r or got_ty != res_ty or got_val != want_val:
                    raise AssertionError(
                        f"PG table mismatch in {fn} row {r} inputs={row['inputs']}: "
                        f"got ({got_ty}, {got_val}) want ({res_ty}, {want_val})"
                    )
            total_table += len(all_rows)

            expr = extract_sql_body(expr_paths[fn])
            names = ", ".join(["rid"] + [f'"{p}"' for p in param_names[fn]])
            setup.append(f"CREATE TEMP VIEW inputs ({names}) AS SELECT * FROM {tbl};")
            setup.append(
                f"SELECT rid, pg_typeof({expr}), {pg_val_encode(expr, res_ty)} FROM inputs ORDER BY rid;"
            )
            if fn in check_paths:
                check = extract_sql_body(check_paths[fn])
                assert check.endswith(" IS TRUE)")
                setup.append(f"""
                    CREATE TEMP TABLE accepted AS SELECT * FROM inputs WITH NO DATA;
                    ALTER TABLE accepted ADD {check};
                    DO $test$
                    DECLARE item accepted%ROWTYPE;
                    BEGIN
                        FOR item IN SELECT * FROM inputs LOOP
                            BEGIN
                                INSERT INTO accepted SELECT item.*;
                            EXCEPTION WHEN check_violation THEN NULL;
                            END;
                        END LOOP;
                    END $test$;
                    SELECT rid FROM accepted ORDER BY rid;
                """)
            output = run_psql("\n".join(setup)).splitlines()
            assert [line.split("\t") for line in output[: len(got)]] == got, fn
            if fn in check_paths:
                assert output[len(got) :] == [
                    str(i) for i, row in enumerate(all_rows) if row["expected"].get("bool")
                ], fn

            sample_idxs = pick_hot_indices(all_rows, max_rows=10)

            # Path 2: All literals
            lit_lines = []
            for r in sample_idxs:
                row = all_rows[r]
                largs = ", ".join(
                    pg_lit(row["inputs"][i], params[i]["postgresql"])
                    for i in range(len(params))
                )
                lcall = f'"{fn}"({largs})'
                lit_lines.append(
                    f"SELECT {r}, pg_typeof({lcall}), {pg_val_encode(lcall, res_ty)};"
                )
            if lit_lines:
                lout = run_psql("\n".join(lit_lines) + "\n")
                lgot = [line.split("\t") for line in lout.splitlines() if line]
                assert len(lgot) == len(sample_idxs)
                for r, (_, got_ty, got_val) in zip(sample_idxs, lgot):
                    want_val = expected_encode_pg(all_rows[r]["expected"])
                    if got_ty != res_ty or got_val != want_val:
                        raise AssertionError(
                            f"PG literal mismatch in {fn} row {r}: got ({got_ty}, {got_val}) want ({res_ty}, {want_val})"
                        )
                total_lit += len(sample_idxs)

            # Path 3: Mixed column + literal (all non-trivial subsets for 2..4 params, single-lit/single-col for >4)
            nparams = len(params)
            if nparams >= 2 and sample_idxs:
                if nparams <= 4:
                    masks = list(range(1, (1 << nparams) - 1))
                else:
                    full = (1 << nparams) - 1
                    masks = [1 << i for i in range(nparams)] + [
                        full ^ (1 << i) for i in range(nparams)
                    ]
                mix_lines = [f"CREATE TEMP TABLE {tbl}_m ({', '.join(cols)});"]
                mvals = []
                for r in sample_idxs:
                    row = all_rows[r]
                    items = [str(r)] + [
                        pg_lit(row["inputs"][i], params[i]["postgresql"])
                        for i in range(nparams)
                    ]
                    mvals.append("(" + ", ".join(items) + ")")
                mix_lines.append(
                    f"INSERT INTO {tbl}_m VALUES " + ",\n".join(mvals) + ";"
                )
                exp_mix = []
                for mask in masks:
                    for r in sample_idxs:
                        row = all_rows[r]
                        margs = [
                            pg_lit(row["inputs"][i], params[i]["postgresql"])
                            if ((mask >> i) & 1)
                            else f"p{i}"
                            for i in range(nparams)
                        ]
                        mcall = f'"{fn}"({", ".join(margs)})'
                        mix_lines.append(
                            f"SELECT pg_typeof({mcall}), {pg_val_encode(mcall, res_ty)} FROM {tbl}_m WHERE rid = {r};"
                        )
                        exp_mix.append((r, row))
                mout = run_psql("\n".join(mix_lines) + "\n")
                mgot = [line.split("\t") for line in mout.splitlines() if line]
                assert len(mgot) == len(exp_mix)
                for (r, row), (got_ty, got_val) in zip(exp_mix, mgot):
                    want_val = expected_encode_pg(row["expected"])
                    if got_ty != res_ty or got_val != want_val:
                        raise AssertionError(
                            f"PG mixed mismatch in {fn} row {r}: got ({got_ty}, {got_val}) want ({res_ty}, {want_val})"
                        )
                total_mixed += len(exp_mix)

            # Path 4: PREPARE / EXECUTE (testing generic plan mode explicitly)
            if sample_idxs:
                if nparams > 0:
                    ptypes = ", ".join(p["postgresql"] for p in params)
                    pargs = ", ".join(f"${i + 1}" for i in range(nparams))
                    pcall = f'"{fn}"({pargs})'
                    prep_lines = [
                        "SET plan_cache_mode = force_generic_plan;",
                        f"PREPARE pd_{idx} ({ptypes}) AS SELECT pg_typeof({pcall}), {pg_val_encode(pcall, res_ty)};",
                    ]
                    for r in sample_idxs:
                        row = all_rows[r]
                        eargs = ", ".join(
                            pg_lit(row["inputs"][i], params[i]["postgresql"])
                            for i in range(nparams)
                        )
                        prep_lines.append(f"EXECUTE pd_{idx}({eargs});")
                    check_idxs = sample_idxs
                else:
                    pcall = f'"{fn}"()'
                    prep_lines = [
                        f"PREPARE pd_{idx} AS SELECT pg_typeof({pcall}), {pg_val_encode(pcall, res_ty)};",
                        f"EXECUTE pd_{idx};",
                    ]
                    check_idxs = [0]
                pout = run_psql("\n".join(prep_lines) + "\n")
                pgot = [line.split("\t") for line in pout.splitlines() if line]
                assert len(pgot) == len(check_idxs)
                for r, (got_ty, got_val) in zip(check_idxs, pgot):
                    want_val = expected_encode_pg(all_rows[r]["expected"])
                    if got_ty != res_ty or got_val != want_val:
                        raise AssertionError(
                            f"PG PREPARE mismatch in {fn} row {r}: got ({got_ty}, {got_val}) want ({res_ty}, {want_val})"
                        )
                total_prep += len(check_idxs)

            # EXPLAIN (VERBOSE, COSTS OFF) inline check
            exp_sql = (
                f"CREATE TEMP TABLE {tbl}_e ({', '.join(cols)});\n"
                f"EXPLAIN (VERBOSE, COSTS OFF) SELECT {call_expr} FROM {tbl}_e;\n"
            )
            exp_out = run_psql(exp_sql)
            if f"{fn}(" in exp_out:
                raise AssertionError(f"PG function {fn} was NOT inlined:\n{exp_out}")
            inlined += 1

        # Verify calling string_eq and string_lt on a nondeterministic ci collation column
        ci_out = run_psql(
            """
            CREATE COLLATION IF NOT EXISTS leanfran_ci (provider = icu, locale = 'und-u-ks-level2', deterministic = false);
            CREATE TEMP TABLE t_ci (rid int, a text COLLATE leanfran_ci, b text COLLATE leanfran_ci);
            INSERT INTO t_ci VALUES (1, 'abc', 'ABC'), (2, 'a', 'B');
            SELECT rid, "string_eq"(a, b), "string_lt"(a, b), "string_starts"(a, b) FROM t_ci ORDER BY rid;
            SELECT "color_red"('RED' COLLATE leanfran_ci) IS NULL;
            """
        )
        ci_rows = [ln.split("\t") for ln in ci_out.splitlines() if ln]
        assert ci_rows == [["1", "f", "f", "f"], ["2", "f", "f", "f"], ["t"]], (
            f"PG ci collation mismatch: {ci_rows}"
        )

        print(
            f"PostgreSQL {ver} L4 diff OK: {len(funcs)} functions "
            f"(expr={len(expr_paths)}, check={len(check_paths)}, table={total_table}, literal={total_lit}, mixed={total_mixed}, prepare={total_prep}, inlined={inlined}/{len(funcs)})"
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


def expected_encode_sqlite(val, res_sql_type):
    if val.get("null"):
        return ("null", "N")
    if "bool" in val:
        return ("integer", "I:1" if val["bool"] else "I:0")
    if "int" in val:
        return ("integer", "I:" + val["int"])
    if "hex" in val:
        return ("text", "H:" + val["hex"])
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


def extract_sql_body(path):
    with open(path, "r", encoding="utf-8") as fh:
        lines = [
            line
            for line in fh.read().splitlines()
            if line and not line.startswith("--")
        ]
    assert len(lines) == 1, f"expected single SQL fragment in {path}, got {len(lines)}"
    return lines[0]


def fragments(cli, sql_dir, oracle, funcs, td, dialect):
    jobs = []
    expr_paths = {}
    check_paths = {}
    for f in funcs:
        modes = ["expr"]
        if f["result"]["postgresql"] == "boolean" and not f["result"]["nullable"]:
            modes.append("check")
        for mode in modes:
            path = os.path.join(td, f"{f['name']}.{mode}.sql")
            paths = expr_paths if mode == "expr" else check_paths
            paths[f["name"]] = path
            jobs.append(
                {
                    "module": oracle["module"],
                    "namespace": oracle["namespace"],
                    "roots": [f["lean"]],
                    "dialect": dialect,
                    "mode": mode,
                    "output_file": path,
                }
            )
    batch_path = os.path.join(td, "batch.json")
    with open(batch_path, "w", encoding="utf-8") as fh:
        json.dump(jobs, fh)
    summary = json.loads(
        run_leanfran(cli, sql_dir, ["module", "generate", "--batch", batch_path])
    )
    assert len(summary) == len(jobs)
    param_names = {}
    for job, item in zip(jobs, summary):
        info = item["data"]["functions"][0]
        body = extract_sql_body(job["output_file"])
        assert info["bytes"] == len(body.encode("utf-8"))
        param_names[info["name"]] = [p["name"] for p in info["params"]]
    return expr_paths, check_paths, param_names


def test_sqlite(cli, sql_dir, oracle):
    ver = run_sqlite3(":memory:", "SELECT sqlite_version();\n").stdout.strip()
    assert ver.startswith("3."), f"Expected SQLite 3.x, got {ver!r}"
    funcs = [f for f in oracle["functions"] if "sqlite" in f["dialects"]]
    with tempfile.TemporaryDirectory(prefix="lfsql_litediff_") as td:
        expr_paths, check_paths, param_names = fragments(
            cli, sql_dir, oracle, funcs, td, "sqlite"
        )
        db = os.path.join(td, "diff.db")
        total_table = 0
        total_lit = 0
        total_bind = 0
        total_check = 0

        for idx, f in enumerate(funcs):
            fn = f["name"]
            pnames = param_names[fn]
            expr_sql = extract_sql_body(expr_paths[fn])
            all_rows = f["vectors"] + f["outside"].get("sqlite", [])
            tbl = f"t_diff_{idx}"
            cols = ["rid INTEGER"] + [f"[{pn}]" for pn in pnames]

            # Path 1: Table scan (all vectors + outside domain rows)
            lines = [
                ".bail on",
                ".limit expr_depth 1000",
                f"CREATE TABLE {tbl} ({', '.join(cols)});",
            ]
            if all_rows:
                vals = []
                for r, row in enumerate(all_rows):
                    items = [str(r)] + [
                        sqlite_lit(row["inputs"][i]) for i in range(len(pnames))
                    ]
                    vals.append("(" + ", ".join(items) + ")")
                lines.append(f"INSERT INTO {tbl} VALUES " + ",\n".join(vals) + ";")
            lines.append(
                f"SELECT rid, typeof({expr_sql}), {sqlite_val_encode(expr_sql)} FROM {tbl} ORDER BY rid;"
            )
            res = run_sqlite3(db, "\n".join(lines) + "\n")
            got = [line.split("\t") for line in res.stdout.splitlines() if line]
            assert len(got) == len(all_rows), f"SQLite row count mismatch in {fn}"
            for r, (rid_s, got_ty, got_val) in enumerate(got):
                want_ty, want_val = expected_encode_sqlite(
                    all_rows[r]["expected"], f["result"]["sqlite"]
                )
                if int(rid_s) != r or got_ty != want_ty or got_val != want_val:
                    raise AssertionError(
                        f"SQLite table mismatch in {fn} row {r} inputs={all_rows[r]['inputs']}: "
                        f"got ({got_ty}, {got_val}) want ({want_ty}, {want_val})"
                    )
                if got_ty == "real":
                    raise AssertionError(f"SQLite REAL promotion in {fn} row {r}")
            total_table += len(all_rows)

            # Path 2: All-literal evaluation via CTE VALUES on boundary-rich slice
            sample_idxs = pick_hot_indices(all_rows, max_rows=10)
            lit_lines = [".bail on", ".limit expr_depth 1000"]
            for r in sample_idxs:
                row = all_rows[r]
                if pnames:
                    sel_cols = ", ".join(
                        f"{sqlite_lit(row['inputs'][i])} AS [{pnames[i]}]"
                        for i in range(len(pnames))
                    )
                    lit_lines.append(
                        f"SELECT typeof({expr_sql}), {sqlite_val_encode(expr_sql)} FROM (SELECT {sel_cols});"
                    )
                else:
                    lit_lines.append(
                        f"SELECT typeof({expr_sql}), {sqlite_val_encode(expr_sql)};"
                    )
            if sample_idxs:
                lres = run_sqlite3(db, "\n".join(lit_lines) + "\n")
                lgot = [line.split("\t") for line in lres.stdout.splitlines() if line]
                assert len(lgot) == len(sample_idxs)
                for r, (got_ty, got_val) in zip(sample_idxs, lgot):
                    want_ty, want_val = expected_encode_sqlite(
                        all_rows[r]["expected"], f["result"]["sqlite"]
                    )
                    if got_ty != want_ty or got_val != want_val:
                        raise AssertionError(
                            f"SQLite literal mismatch in {fn} row {r}: got ({got_ty}, {got_val}) want ({want_ty}, {want_val})"
                        )
                total_lit += len(sample_idxs)

            # Path 3: Parameter binding via sqlite3 CLI `.parameter set`
            if pnames and sample_idxs:
                bind_lines = [".bail on", ".limit expr_depth 1000", ".parameter init"]
                sel_cols = ", ".join(
                    f":p{i} AS [{pnames[i]}]" for i in range(len(pnames))
                )
                for r in sample_idxs:
                    row = all_rows[r]
                    for i in range(len(pnames)):
                        bind_lines.append(
                            f"INSERT OR REPLACE INTO temp.sqlite_parameters VALUES (':p{i}', {sqlite_lit(row['inputs'][i])});"
                        )
                    bind_lines.append(
                        f"SELECT typeof({expr_sql}), {sqlite_val_encode(expr_sql)} FROM (SELECT {sel_cols});"
                    )
                bres = run_sqlite3(db, "\n".join(bind_lines) + "\n")
                bgot = [line.split("\t") for line in bres.stdout.splitlines() if line]
                assert len(bgot) == len(sample_idxs)
                for r, (got_ty, got_val) in zip(sample_idxs, bgot):
                    want_ty, want_val = expected_encode_sqlite(
                        all_rows[r]["expected"], f["result"]["sqlite"]
                    )
                    if got_ty != want_ty or got_val != want_val:
                        raise AssertionError(
                            f"SQLite bind mismatch in {fn} row {r}: got ({got_ty}, {got_val}) want ({want_ty}, {want_val})"
                        )
                total_bind += len(sample_idxs)

            # Check mode verification for Bool functions (sample boundary + outside rows)
            if fn in check_paths and pnames:
                chk_sql = extract_sql_body(check_paths[fn])
                ctbl = f"t_chk_{idx}"
                ccols = ["[true] INTEGER DEFAULT 0"] + [f"[{pn}]" for pn in pnames]
                cnames = ", ".join(f"[{pn}]" for pn in pnames)
                run_sqlite3(
                    db,
                    f".bail on\n.limit expr_depth 1000\nCREATE TABLE {ctbl} ({', '.join(ccols)}, {chk_sql});\n",
                )
                chk_rows = f["vectors"][:3] + f["outside"].get("sqlite", [])[:3]
                for row in chk_rows:
                    want_ok = (
                        bool(row["expected"].get("bool"))
                        if not row["expected"].get("null")
                        else False
                    )
                    rvals = ", ".join(
                        sqlite_lit(row["inputs"][i]) for i in range(len(pnames))
                    )
                    cres = run_sqlite3(
                        db,
                        f"INSERT INTO {ctbl} ({cnames}) VALUES ({rvals});\n",
                        check=False,
                    )
                    if want_ok:
                        if cres.returncode != 0:
                            raise AssertionError(
                                f"SQLite CHECK rejected valid row in {fn}: {cres.stderr}"
                            )
                    else:
                        if (
                            cres.returncode == 0
                            or "CHECK constraint failed" not in cres.stderr
                        ):
                            raise AssertionError(
                                f"SQLite CHECK mismatch in {fn}: rc={cres.returncode} err={cres.stderr}"
                            )
                    total_check += 1

        print(
            f"SQLite {ver} L4 diff OK: {len(funcs)} functions "
            f"(table={total_table}, literal={total_lit}, bind={total_bind}, check={total_check}, batch_jobs={len(expr_paths) + len(check_paths)})"
        )


def main():
    if len(sys.argv) != 5 or sys.argv[1] not in ("postgresql", "sqlite"):
        sys.stderr.write(
            "usage: run-diff.py <postgresql|sqlite> <leanfran> <langs/SQL> <oracle.json>\n"
        )
        sys.exit(2)
    dialect, cli, sql_dir, oracle_path = sys.argv[1:5]
    with open(oracle_path, "r", encoding="utf-8") as fh:
        oracle = json.load(fh)
    assert len(oracle["known"]) >= 40, (
        "expected >=40 hand-checked known cases in oracle"
    )
    if dialect == "postgresql":
        test_postgres(cli, sql_dir, oracle)
    else:
        test_sqlite(cli, sql_dir, oracle)


if __name__ == "__main__":
    main()
