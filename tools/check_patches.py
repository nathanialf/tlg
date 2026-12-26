#!/usr/bin/env python3
"""Check tools/patches against its manifest (docs/DECISIONS-3.md D181).

Every compiler patch has one line in config/patches.base.txt:
  <patch file> <kind> <decisions> <reference> <rows carried> <sha256>
separated by tabs. The commit fails when a patch has no line, a line has no
patch, the patch's bytes are not the line's, a decision named is not in
docs/DECISIONS.md, the kind is not one of host, port, model, local, a port
has no public reference, or a local rule has no list of the rows it carries.
`UNMEASURED` stands in the rows field until the leave-one-out sweep has run;
the count of such lines is printed, and --strict (the release's check,
docs/FINISHING.md F16) refuses them.
"""
import hashlib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
KINDS = ("host", "port", "model", "local")


def main(argv):
    strict = "--strict" in argv
    root = ROOT
    for a in argv:
        if a.startswith("--root="):
            root = Path(a[7:])
    manifest = root / "config" / "patches.base.txt"
    for a in argv:
        if a.startswith("--manifest="):
            manifest = Path(a[11:])
    decisions = set()
    for doc in sorted((root / "docs").glob("DECISIONS*.md")):
        decisions.update(re.findall(r"^## (D\d+)\.", doc.read_text(), re.M))
    files = {p.name: p for p in sorted((root / "tools" / "patches").glob("*.patch"))}
    errors = []
    seen = set()
    unmeasured = 0
    for n, line in enumerate(manifest.read_text().splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        f = line.split("\t")
        if len(f) != 6:
            errors.append(f"line {n}: {len(f)} fields, 6 expected")
            continue
        name, kind, decs, ref, rows, sha = f
        if name in seen:
            errors.append(f"{name}: two lines")
        seen.add(name)
        if name not in files:
            errors.append(f"{name}: a line without its patch")
            continue
        if hashlib.sha256(files[name].read_bytes()).hexdigest() != sha:
            errors.append(f"{name}: the patch's bytes are not the line's")
        if kind not in KINDS:
            errors.append(f"{name}: kind {kind!r}")
        ds = decs.split(",") if decs != "-" else []
        if not ds:
            errors.append(f"{name}: no decision")
        for d in ds:
            if d not in decisions:
                errors.append(f"{name}: {d} is not in the decisions")
        if kind == "port" and ref == "-":
            errors.append(f"{name}: a port without its public reference")
        if rows == "UNMEASURED":
            unmeasured += 1
            if strict:
                errors.append(f"{name}: rows carried not measured")
        elif kind != "host" and not re.fullmatch(r"\d+(:[\w./-]+)?", rows):
            errors.append(f"{name}: rows carried {rows!r}: a count, or a count and its list's file")
        elif kind == "local" and rows.split(":")[0] != "0" and ":" not in rows:
            errors.append(f"{name}: a local rule without its list of carried rows")
        elif kind == "local" and ":" in rows and not (root / rows.split(":", 1)[1]).is_file():
            errors.append(f"{name}: the list {rows.split(':', 1)[1]} is not in the tree")
    for name in files:
        if name not in seen:
            errors.append(f"{name}: a patch without its line in {manifest.name}")
    for e in errors:
        print(f"check_patches: {e}")
    if errors:
        print(f"check_patches: FAILED ({len(errors)})")
        return 1
    print(f"check_patches: OK ({len(seen)} patches, {unmeasured} with rows not yet measured)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
