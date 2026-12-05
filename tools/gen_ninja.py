#!/usr/bin/env python3
"""
gen_ninja.py: write build.ninja for the current target.

One compile rule (tools/compile_cpp.sh, flags from config/flags.<slug>.txt)
per source under src/ (*.cpp, *.cc, *.c), each to build/<slug>/obj/<path>.o,
and the `gate` target, tools/check_elf.py --gate over every object: each
function config/matched.<slug>.txt claims must compare equal to the base.
Every row of config/data_schema.<slug>.txt gets a `gen_data` edge
(tools/gen_data_inc.py) writing build/<slug>/gen/D_<hex>.inc from the user's
executable, an implicit input of the compile of the TU config/data.<slug>.txt
names for it (docs/DECISIONS.md D18).
The game region (src/game/, tools/game_module.py's MODULE_PREFIX) is one
module built in two stages (tools/game_module.py): each of its sources has
an `ir` edge (tools/compile_cpp.sh --ir) to build/<slug>/game/ir/<path>.bc
(and .ll) and to the unit's stage 1 bitcode build/<slug>/game/unit/<path>.bc,
and one `game_module` edge links the stage 1 units with their stand-ins,
runs the link stage and compiles the module to build/<slug>/game/module.o,
with the compiler, llvm-link, opt, the boundary (config/modules.<slug>.txt)
and the configuration the stand-ins read as implicit inputs. The library sources keep one object each.
`gate` is the default target. There is no link step: the original was linked
by Sony's linker against its SDK, and the match is per function.

build.ninja's first line names the slug it was written for; it rewrites
itself when this script, the flags or the sources list change.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
from tlg_version import baseelf_path, build_dir, config_path, detect_version  # noqa: E402
from gen_data_inc import schema_rows  # noqa: E402
from game_module import LLVM_LINK, LLVM_OPT, MODULE_PREFIX  # noqa: E402

SRC_EXTS = (".cpp", ".cc", ".c")


def sources() -> list[str]:
    src = REPO_ROOT / "src"
    if not src.is_dir():
        return []
    return sorted(str(p.relative_to(REPO_ROOT)) for p in src.rglob("*")
                  if p.is_file() and p.suffix in SRC_EXTS)


def compilers(flags: Path) -> list[tuple[str, str]]:
    """(prefix, compiler path relative to the repo) per line of the flags
    file that names one with cxx=<version> (tools/compile_cpp.sh); a prefix
    without one compiles with the project default."""
    out = []
    for line in flags.read_text().splitlines():
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        parts = line.split()
        if len(parts) >= 2 and parts[1].startswith("cxx="):
            sel = parts[1][len("cxx="):]
            cc = f"tools/cc/llvm-{sel}/bin/clang"
            out.append((parts[0], cc if (REPO_ROOT / cc).exists() else sel))
    return out


def not_installed(cc: str) -> bool:
    """Whether compilers() fell back to the bare name of a cxx=<version>[-src]
    whose tools/cc/llvm-<version>/bin/clang does not exist (a path or a
    command name is the user's to supply)."""
    return re.fullmatch(r"[0-9][0-9.]*(-src)?", cc) is not None


# a line that names no compiler: tools/compile_cpp.sh's default, the host's
# clang-19 (not a file of the tree, so not an input of the edge)
DEFAULT_CXX = "clang-19"


def compiler_of(src: str, table: list[tuple[str, str]]) -> str:
    best, bestlen = DEFAULT_CXX, -1
    for prefix, cc in table:
        if src.startswith(prefix) and len(prefix) > bestlen:
            best, bestlen = cc, len(prefix)
    return best


def esc(s: str) -> str:
    return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def main() -> int:
    ver = detect_version(REPO_ROOT)
    bd = build_dir(REPO_ROOT, ver).relative_to(REPO_ROOT)
    flags = config_path(REPO_ROOT, ver, "flags", "txt").relative_to(REPO_ROOT)
    matched = config_path(REPO_ROOT, ver, "matched", "txt").relative_to(REPO_ROOT)
    funcs = config_path(REPO_ROOT, ver, "functions", "txt").relative_to(REPO_ROOT)
    srcs = sources()
    schema = schema_rows(ver)
    gen_of: dict[str, list[str]] = {}
    for ident, row in sorted(schema.items()):
        gen_of.setdefault(row["tu"], []).append(f"{bd}/gen/{ident}.inc")
    elf = baseelf_path(REPO_ROOT, ver).relative_to(REPO_ROOT)
    schema_cfg = config_path(REPO_ROOT, ver, "data_schema", "txt").relative_to(REPO_ROOT)
    data_cfg = config_path(REPO_ROOT, ver, "data", "txt").relative_to(REPO_ROOT)
    lines = [f"# tlg build.ninja for VERSION={ver}: written by tools/gen_ninja.py; do not edit.",
             "ninja_required_version = 1.5",
             f"builddir = {bd}",
             "",
             "rule cxx",
             f"  command = VERSION={ver} tools/compile_cpp.sh $in $out",
             "  description = CXX $in",
             # the depfile stays on disk (no `deps = gcc`, which would have
             # ninja read it into its log and delete it): tools/match_check.py's
             # compile_tu reads it to tell a fresh object from a stale one, and
             # an object it does not recompile keeps the mtime ninja recorded
             "  depfile = $out.d",
             "",
             "rule cxx_ir",
             f"  command = VERSION={ver} tools/compile_cpp.sh --ir $in $out",
             "  description = IR $in",
             "  depfile = $out.d",
             "",
             "rule game_module",
             f"  command = VERSION={ver} .venv/bin/python -I tools/game_module.py --out $out @$out.rsp",
             "  description = MODULE $out",
             "  rspfile = $out.rsp",
             "  rspfile_content = $in_newline",
             "",
             "rule gen_data",
             f"  command = VERSION={ver} .venv/bin/python -I tools/gen_data_inc.py $ident --out $out --depfile $out.d",
             "  description = GEN $out",
             "  depfile = $out.d",
             "  restat = 1",
             "",
             "rule gate",
             f"  command = VERSION={ver} .venv/bin/python -I tools/check_elf.py --gate",
             "  description = GATE (tools/check_elf.py --gate)",
             "  pool = console",
             "",
             "rule regen",
             f"  command = VERSION={ver} .venv/bin/python -I tools/gen_ninja.py",
             "  description = REGEN build.ninja",
             "  generator = 1",
             ""]
    for ident, row in sorted(schema.items()):
        lines.append(f"build {esc(f'{bd}/gen/{ident}.inc')}: gen_data | tools/gen_data_inc.py tools/base_elf.py "
                     f"tools/layout_link.py {esc(str(schema_cfg))} {esc(str(data_cfg))} {esc(row['header'])} "
                     f"{esc(str(elf))}")
        lines.append(f"  ident = {ident}")
    objs = []
    lls = []
    module_cc = ""
    table = compilers(REPO_ROOT / flags)
    missing = sorted({cc for cc in (compiler_of(src, table) for src in srcs) if not_installed(cc)})
    for sel in missing:
        how = f"tools/build_llvm.sh {sel[:-4]}" if sel.endswith("-src") else f"tools/fetch_llvm.sh {sel}"
        print(f"gen_ninja: a line of {flags} selects cxx={sel} for sources under src/, but "
              f"tools/cc/llvm-{sel}/bin/clang is not installed ({how})", file=sys.stderr)
    if missing:
        return 1
    for s in srcs:
        gen = "".join(f" {esc(g)}" for g in gen_of.pop(s, []))
        cc = compiler_of(s, table)
        ccdep = f" {esc(cc)}" if (REPO_ROOT / cc).exists() else ""
        if s.startswith(MODULE_PREFIX):
            bc = f"{bd}/game/ir/{s}.bc"
            lls.append(bc)
            module_cc = ccdep
            lines.append(f"build {esc(bc)} | {esc(bc[:-3] + '.ll')} {esc(f'{bd}/game/unit/{s}.bc')}: "
                         f"cxx_ir {esc(s)} | tools/compile_cpp.sh "
                         f"{esc(str(flags))}{ccdep} {esc(LLVM_LINK)}{gen}")
            continue
        o = f"{bd}/obj/{s}.o"
        objs.append(o)
        lines.append(f"build {esc(o)}: cxx {esc(s)} | tools/compile_cpp.sh {esc(str(flags))}{ccdep}{gen}")
    if lls:
        cfg = " ".join(esc(str(config_path(REPO_ROOT, ver, stem, "txt").relative_to(REPO_ROOT)))
                       for stem in ("modules", "functions", "vtables", "vtables.derived", "imports", "local_data")
                       if config_path(REPO_ROOT, ver, stem, "txt").exists())
        mod = f"{bd}/game/module.o"
        objs.append(mod)
        lines.append(f"build {esc(mod)}: game_module {' '.join(esc(x) for x in lls)} | tools/game_module.py "
                     f"tools/module_boundary.py tools/base_elf.py tools/compile_cpp.sh {esc(str(flags))} {cfg} "
                     f"{esc(str(elf))} {esc(LLVM_LINK)}{module_cc}"
                     + (f" {esc(LLVM_OPT)}" if (REPO_ROOT / LLVM_OPT).exists() else ""))
    for tu in gen_of:
        print(f"gen_ninja: {tu} (config/data.{ver}.txt) is not a source under src/", file=sys.stderr)
        return 1
    lines.append("")
    deps = " ".join(esc(o) for o in objs)
    lines.append(f"build gate: gate | {deps} tools/check_elf.py tools/match_check.py "
                 f"{esc(str(matched))} {esc(str(funcs))}".rstrip())
    lines.append(f"build build.ninja: regen | tools/gen_ninja.py tools/tlg_version.py tools/gen_data_inc.py tools/game_module.py "
                 f"{esc(str(schema_cfg))} {esc(str(data_cfg))}")
    lines.append("default gate")
    (REPO_ROOT / "build.ninja").write_text("\n".join(lines) + "\n")
    print(f"gen_ninja: {len(srcs)} source(s), {len(lls)} in the game module, VERSION={ver}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
