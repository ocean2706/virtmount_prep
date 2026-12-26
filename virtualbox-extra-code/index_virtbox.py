#!/usr/bin/env python3
"""Index a C codebase (e.g. QEMU) into a DuckDB KB compatible with linux-kb-mcp."""

import argparse
import os
from pathlib import Path

import duckdb
import tree_sitter_c as tsc
from tree_sitter import Language, Parser

C_LANGUAGE = Language(tsc.language())
PARSER = Parser(C_LANGUAGE)


def extract_c_file(src_root: Path, file_path: Path):
    rel = str(file_path.relative_to(src_root))
    data = file_path.read_bytes()
    tree = PARSER.parse(data)
    root = tree.root_node

    funcs = []
    types = []
    calls = []

    stack = [(root, None)]
    while stack:
        node, current_func = stack.pop()
        if node.type == "function_definition":
            decl = node.child_by_field_name("declarator")
            name = None
            cur = decl
            while cur:
                if cur.type == "identifier":
                    name = data[cur.start_byte:cur.end_byte].decode("utf-8", "replace")
                    break
                cur = cur.child_by_field_name("declarator") or (cur.children[0] if cur.children else None)
            if name:
                sig = data[node.start_byte:body.start_byte].decode("utf-8", "replace").strip() if (body := node.child_by_field_name("body")) else ""
                funcs.append((rel, name, sig[:200], node.start_point[0] + 1, node.end_point[0] + 1))
                current_func = name
        elif node.type in ("struct_specifier", "enum_specifier", "type_definition"):
            name_node = node.child_by_field_name("name") or node.child_by_field_name("declarator")
            if name_node and node.child_by_field_name("body") is not None:
                tname = data[name_node.start_byte:name_node.end_byte].decode("utf-8", "replace")
                types.append((rel, node.type.replace("_specifier", ""), tname, node.start_point[0] + 1, node.end_point[0] + 1))
        elif node.type == "call_expression" and current_func:
            fn = node.child_by_field_name("function")
            if fn and fn.type == "identifier":
                callee = data[fn.start_byte:fn.end_byte].decode("utf-8", "replace")
                calls.append((rel, current_func, node.start_point[0] + 1, callee, node.start_point[0] + 1))

        for ch in reversed(node.children):
            stack.append((ch, current_func))
    return rel, len(data), data.count(b"\n"), funcs, types, calls


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", required=True, help="Source root directory")
    ap.add_argument("--out", default="virtbox_kb.duckdb", help="Output DuckDB path")
    args = ap.parse_args()

    src_root = Path(args.src).resolve()
    out_db = Path(args.out).resolve()
    if out_db.exists():
        out_db.unlink()

    con = duckdb.connect(str(out_db))
    con.execute("CREATE TABLE files (path VARCHAR, top_dir VARCHAR, category VARCHAR, extension VARCHAR, size_bytes BIGINT, lines BIGINT)")
    con.execute("CREATE TABLE c_functions (path VARCHAR, name VARCHAR, signature VARCHAR, start_line INTEGER, end_line INTEGER)")
    con.execute("CREATE TABLE c_types (path VARCHAR, kind VARCHAR, name VARCHAR, start_line INTEGER, end_line INTEGER)")
    con.execute("CREATE TABLE c_calls (caller_path VARCHAR, caller_func VARCHAR, caller_line INTEGER, callee_name VARCHAR, call_line INTEGER)")
    con.execute("CREATE TABLE c_exports (path VARCHAR, export_type VARCHAR, symbol VARCHAR)")

    file_rows, func_rows, type_rows, call_rows = [], [], [], []
    for root, _, files in os.walk(src_root):
        for f in files:
            if not f.endswith((".c", ".h")):
                continue
            p = Path(root) / f
            rel, sz, lines, funcs, types, calls = extract_c_file(src_root, p)
            top = rel.split("/", 1)[0] if "/" in rel else "."
            file_rows.append((rel, top, "c", p.suffix, sz, lines))
            func_rows.extend(funcs)
            type_rows.extend(types)
            call_rows.extend(calls)

    con.executemany("INSERT INTO files VALUES (?, ?, ?, ?, ?, ?)", file_rows)
    con.executemany("INSERT INTO c_functions VALUES (?, ?, ?, ?, ?)", func_rows)
    con.executemany("INSERT INTO c_types VALUES (?, ?, ?, ?, ?)", type_rows)
    con.executemany("INSERT INTO c_calls VALUES (?, ?, ?, ?, ?)", call_rows)
    con.close()
    print(f"Indexed {len(file_rows)} files, {len(func_rows)} functions, {len(type_rows)} types, {len(call_rows)} calls -> {out_db}")


if __name__ == "__main__":
    main()
