#!/usr/bin/env python3
"""
game_module.py: build the game region as one module, in two stages
(docs/DECISIONS.md D50, whose one pipeline D83 supersedes).

The game and engine (src/game/, 0x1a3e00 up) were compiled unit by unit and
then optimised together at the link: a function's code shows what other game
files define (an empty member destructor in another file inlined, a callee
that returns 1 in another file propagated) and reaches the game's own
objects PC-relative while the libraries' stay behind the GOT; and it shows
what each unit's own optimiser had already decided before the link saw the
rest (a deleting destructor that calls a complete destructor the one
pipeline would inline, an inline member's unused argument dropped). The gate
builds it the same way:

    1. Every game translation unit to unoptimised bitcode by the front end
       at -O2 (tools/compile_cpp.sh --ir: `-Xclang -disable-llvm-optzns`),
       under the unit's line of config/flags.<slug>.txt
       (`-fvisibility=protected -ffunction-sections` among its flags), with
       the same module as text beside it, which this tool reads for what each
       unit defines and declares and for the declared types; and STAGE 1,
       the unit's own -O2 pipeline over that bitcode by the same compiler
       and flags line, to build/<slug>/game/unit/<path>.bc (the same edge
       and script): what a compile of the unit alone gives before code
       generation, written without the use-list order as the original's
       `-flto -c` wrote it (the driver's lines in tools/compile_cpp.sh);
       llvm-link and both opt steps below keep the order, standing for
       the link's one in-memory run.
    2. The stand-ins: an object some file declares and no file defines gets a
       generated definition when config/modules.<slug>.txt
       (tools/module_boundary.py) puts its base address in the game's part of
       the data: protected, writable, zero-initialised, of the declared type
       and alignment, in a module of its own (build/<slug>/game/standins.ll)
       linked in last. A thread-local stand-in is protected like the rest:
       the game compiler keeps a protected thread-local general-dynamic, as
       the base's code is (D23, D51). A library object, an import, a
       library vtable and a name without a base address stay declarations
       (the GOT and PLT forms). An opaque class (a declaration whose type no
       file completes) is completed as one byte.
    3. llvm-link (built from the game compiler's own source, tools/cc/
       llvm-<version>-src-tools/bin) links every unit's stage 1 bitcode and
       the stand-ins into one module, in the sources' order.
    3a. What the link made local, in one step (`opt -internalize` with
       every other definition of the module on its preserved list; the
       list is the module's own symbol table, and the table is read again
       afterwards: exactly these names went local):
       - The local data (config/local_data.<slug>.txt, D74): a variable of a
         row was local to the optimiser when the base was built (its reads
         take one bit: GlobalOpt's shrink, which needs local linkage),
         though every file declares it. Each row the module defines is
         proven from the base's code (tools/module_boundary.py local_proof;
         a row that fails is a refusal, with what the base shows). While
         the variable's definition is a stand-in, the stand-in carries one
         writer, `__standin_writer_<symbol>`, storing 1: the base's code
         stores 1 somewhere (the proof says so), the files written so far
         may not, and a local variable nothing sets is folded to its initial
         value. The writer is the gate's, like the stand-in, and goes when a
         file defines the variable.
       - The once-stored pointers (rows `<symbol> once <function> <unit>`
         of the same file): a pointer the base stores once, with a
         constant, and only tests for null (GlobalOpt's once-stored
         rewrite, which needs local linkage; tools/module_boundary.py
         once_proof). Each row the module names is proven, and the module
         is refused unless its units' unoptimised IR stores the variable
         exactly once, of a constant, in <unit>; no writer is generated.
       - The untaken pointers (rows `<symbol> untaken` of the same file,
         D102): a pointer whose address the base never takes and whose
         loaded value the base keeps across a store through a pointer read
         from it (GlobalsModRef's answer for a local variable whose address
         is never taken, NoAlias with any other object; it tracks only a
         variable with local linkage; tools/module_boundary.py
         untaken_proof). Each row the module names is proven, and the
         module is refused unless every use of the variable in its units'
         unoptimised IR is a load from it or a store to it (a use that
         takes its address would end the property the row is for). While
         the definition is a stand-in it carries one writer,
         `__standin_writer_<symbol>`, storing its ARGUMENT: a local
         variable nothing stores is constant at its null initial value and
         GlobalOpt folds every load (ProcessInternalGlobal, InitializerStored);
         a constant stored once would have its loads rewritten to the
         constant (OptimizeOnceStoredGlobal), and the result of an
         allocation would make it an indirect global (GlobalOpt's
         TryToOptimizeStoreOfMallocToGlobal, GlobalsModRef's
         AnalyzeIndirectGlobalMemory); an argument is none of these, and is
         what the base's own store holds (the constructor's `this`). The
         writer goes when a file defines the variable; the module is then
         refused unless some unit stores into it a value that is not a
         constant.
       - The folded variables (rows `<symbol> folded <unit>` of the same
         file, D101): a variable the base holds no bytes of: never
         written, local when the base was built, every read folded away,
         its only trace an argument its reader's callers still pass. The
         module is refused unless <unit> alone defines it, zero, with
         external linkage, no unit's unoptimised IR stores it, and the base
         has no address for it; the gate's layout refuses a variable that
         survives into the module (it has no address).
       - The used inline definitions: a linkonce_odr or weak_odr definition
         (an inline function, a template's instantiation, a class's inline
         vtable) that another definition of the module names. Once every
         unit is linked nothing outside the module can name one, and the
         base shows them local (a container's clear(unsigned) with its
         argument folded in, an inline destructor dropped after its last
         call was inlined). One that nothing in the module names stays as it
         is: the module is unfinished, and a claimed function whose callers
         are not written yet would be deleted. For the same reason a used
         one the base holds out of line at an address (its row, or its name
         in config/functions.<slug>.txt) that the module names once and
         that is not variadic stays as it is while a function the base
         calls it from (a `call` or `jmp` rel32 to that address) is not
         defined by a unit of the module: made local, its one written
         caller's call would be its only use, which the link inlines always
         (D117), deleting it where the base calls it (docs/DECISIONS-2.md
         D118). Named more than once it is made local: the base's instance
         was local (a constant argument folded in, a return no caller reads
         dropped) and the link decides each call by its cost. One without
         an address, and an odr definition that is not a function, is made
         local as above. A function the source defines with external
         linkage is never made local (D50's addendum: the base keeps
         returns no caller reads).
       - The library's copies: a linkonce_odr or weak_odr definition whose
         symbol the base holds in the LIBRARIES' part (an inline function
         whose row, or name in config/functions.<slug>.txt, lies below the
         game region; a class's inline vtable that config/vtables*.<slug>.txt
         puts in a `lib` range of config/modules.<slug>.txt). The libraries'
         objects were linked first and hold it, so the link took their copy
         and the game's module has a DECLARATION: the base's game code
         reaches one through the GOT (`lea rax, [vtable]; add rax, 0x10`,
         a load the linker relaxed) and never folds it, as it would its
         own. LLVM's own link does the same with a definition the linker
         took from a regular object (tools/gold/gold-plugin.cpp of the
         release, drop(), for LDPR_PREEMPTED_REG): in the unit's module,
         after its own pipeline and before the link. So here: in the stage 1
         bitcode of each unit that holds one, by way of text with the
         use-list order kept, its linkage becomes available_externally at
         default visibility (a declaration's own; nothing else of the unit
         changes, and the text read back must be the text written); the
         `opt` of this step then drops bodies and initialisers
         (-elim-avail-extern). A name that only its FUN_ component places
         (an override carries its base virtual's) is not one.
    4. STAGE 2, the link's pipeline over the module: `opt -std-link-opts
       -vectorize-loops -vectorize-slp -inline-threshold=175`
       (PassManagerBuilder::populateLTOPassManager, with the two
       vectorisers on as libLTO's LTOCodeGenerator::optimize sets them
       and the inliner at the threshold the base shows, D85)
       by the opt built from the game compiler's own patched source
       (tools/build_llvm.sh, beside llvm-link; TLG_OPT names another copy).
    5. Code generation alone over the result, to one object
       (tools/compile_cpp.sh --codegen: the IR pipeline off),
       build/<slug>/game/module.o.

It refuses, naming the files: a name two files define with external
linkage (llvm-link would say only the name), and a thread-local a game file
defines (it would be accessed local-dynamic). It writes
build/<slug>/game/symbols.txt, `<tu> <symbol> <linkage>` for every
definition of every file, which the gate reads to check a row's unit
defines its symbol (tools/match_check.py tu_functions), and the list of
internal names two files define (`renamed`): the link gives the second a
`.N` suffix, so a row or data claim naming one is refused.

A name the compiler gives (COMPILER_LOCAL: clang's array-destroy helper
`__cxx_global_array_dtor`, `.1`, `.2` in the unit's own order) is the
exception: no source can rename it, and ten units define one. Its row names
the unit's own symbol (what the unit's IR and its single-file object call
it, which depends on that unit alone), and the gate finds the module's
symbol for it by proof, never by the link's numbering:
tools/match_check.py compiler_local_aliases, from the unit's IR
(function_refs) and the module object's relocations.

    game_module.py --out build/base/game/module.o <a.bc>... | @<list>   the module (ninja's edge)
    game_module.py --out <obj> --single <a.bc>                 a module of one file and its stand-ins,
                                                               through both stages (the inner loop's
                                                               pre-screen, tools/quick_diff.sh: it shows
                                                               the unit nothing another file defines)

The stand-ins, the linked module and the object are build products, never
committed.
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
from tlg_version import build_dir, detect_version  # noqa: E402

MODULE_PREFIX = "src/game/"

# Where the time goes: every child process by its program's name; the rest is this script's own.
_CHILD_SECONDS: dict[str, float] = {}
_subprocess_run = subprocess.run


def _timed_run(cmd, *args, **kwargs):
    import time

    t = time.monotonic()
    try:
        return _subprocess_run(cmd, *args, **kwargs)
    finally:
        name = Path(str(cmd[0])).name
        _CHILD_SECONDS[name] = _CHILD_SECONDS.get(name, 0.0) + time.monotonic() - t


subprocess.run = _timed_run



def _line_version() -> str:
    """The LLVM release of the game line's compiler: the `cxx=<version>-src`
    of the src/game/ line of config/flags.<slug>.txt (3.7.1, the game line's
    release since D81, when it names none). Bitcode is read only by its own release's tools."""
    flags = REPO_ROOT / "config" / f"flags.{detect_version(REPO_ROOT)}.txt"
    for line in flags.read_text().splitlines():
        parts = line.split()
        if len(parts) >= 2 and parts[0] == MODULE_PREFIX and parts[1].startswith("cxx="):
            return parts[1][len("cxx="):].removesuffix("-src")
    return "3.7.1"


# llvm-link and opt built from the line's own patched source
# (tools/build_llvm.sh), so the link stage's passes are the compiler's own;
# llvm-nm, llvm-dis and llvm-as of the same release as fetched (tools/fetch_llvm.sh)
LLVM_LINK = f"tools/cc/llvm-{_line_version()}-src-tools/bin/llvm-link"
LLVM_OPT = f"tools/cc/llvm-{_line_version()}-src-tools/bin/opt"
LLVM_NM = f"tools/cc/llvm-{_line_version()}/bin/llvm-nm"
LLVM_DIS = f"tools/cc/llvm-{_line_version()}/bin/llvm-dis"
LLVM_AS = f"tools/cc/llvm-{_line_version()}/bin/llvm-as"
STANDIN_WRITER = "__standin_writer_"
LINKAGES = {"private", "internal", "available_externally", "linkonce", "weak", "common", "appending",
            "extern_weak", "linkonce_odr", "weak_odr", "external"}
LOCAL = {"private", "internal"}
ODR = {"linkonce_odr", "weak_odr"}
SHARED = {"linkonce", "weak", "common", "linkonce_odr", "weak_odr", "appending"}
NAME = r'(?:"(?:[^"\\]|\\.)*"|[-a-zA-Z$._0-9]+)'
TYPE_LINE = re.compile(r'^(%' + NAME + r') = type (.*)$')
GLOBAL_LINE = re.compile(r'^@(' + NAME + r') = (.*)$')
DEFINE_LINE = re.compile(r'^define ([^@]*)@(' + NAME + r')\(')
TYPE_REF = re.compile(r'%' + NAME)
DECL = re.compile(r'^external ((?:hidden |protected |default )?)((?:dllimport )?)((?:thread_local(?:\([a-z]+\))? )?)'
                  r'((?:local_unnamed_addr |unnamed_addr )?)((?:addrspace\(\d+\) )?)((?:externally_initialized )?)'
                  r'(global|constant) (.*?)(, align \d+)?$')


# The internal function names the compiler gives, not the developer: clang
# 3.7.1's destroy helper of a static array of a class with a destructor
# (CGDeclCXX.cpp:595, generateDestroyHelper), which the unit's module numbers
# `.1`, `.2` on a second and third (ValueSymbolTable::reinsertValue), and
# which llvm-link renames again, by one counter over the whole link, when an
# earlier unit holds the name; and the static initializer of a namespace-scope
# object, `__cxx_global_var_init` (`.1`, ... in the unit's order,
# CGDeclCXX.cpp EmitCXXGlobalVarDeclInitFunc), which the unit's
# `_GLOBAL__sub_I_<file>` calls (EmitCXXGlobalInitFunc, the name from the main
# file's name) and which the -O2 pipeline inlines there. The unit's `.N`
# comes from one counter over its names, so a file's initializers and helpers
# interleave (`__cxx_global_var_init`, `__cxx_global_array_dtor`,
# `__cxx_global_var_init.1`, `__cxx_global_array_dtor.2`). A developer's static
# is not one of these: a collision of one is refused as before
# (docs/DECISIONS.md D50, D56).
COMPILER_LOCAL = re.compile(r"^(?:(?:__cxx_global_array_dtor|__cxx_global_var_init)(?:\.\d+)*|_GLOBAL__sub_I_.+)$")
COMPILER_BASE = re.compile(r"(?:\.\d+)+$")
REF = re.compile(r"@(" + NAME + r")")
ALIAS = re.compile(r"^(?:[a-z_]+(?:\([a-z0-9]+\))? )*alias ")


def compiler_local(name: str) -> bool:
    return bool(COMPILER_LOCAL.match(name))


def compiler_kind(name: str) -> str:
    """A compiler-given name without the `.N` the unit or the link added:
    two names of one kind are the same function of different units, or of
    one unit in its order."""
    return COMPILER_BASE.sub("", name)


def function_refs(path: Path) -> dict[str, set[str]]:
    """function name -> every global its body in the IR text `path`
    references by name (the `define` line to the closing brace)."""
    out: dict[str, set[str]] = {}
    cur: set[str] | None = None
    for line in path.read_text().splitlines():
        if cur is None:
            if line.startswith("define "):
                m = DEFINE_LINE.match(line)
                if m:
                    cur = out.setdefault(unquote(m.group(2)), set())
                    body = line[m.end():]
                    cur.update(unquote(x) for x in REF.findall(body))
                    if body.rstrip().endswith("}"):
                        cur = None
        elif line.startswith("}"):
            cur = None
        else:
            cur.update(unquote(x) for x in REF.findall(line))
    return out


def module_dir(ver: str) -> Path:
    return build_dir(REPO_ROOT, ver) / "game"


def ir_path(tu: str, ver: str) -> Path:
    """The unoptimised bitcode of a game unit (tools/compile_cpp.sh --ir);
    the same module as text is beside it, with .ll for .bc."""
    return module_dir(ver) / "ir" / (tu + ".bc")


def unit_path(tu: str, ver: str) -> Path:
    """Stage 1 of a game unit: its bitcode after its own -O2 pipeline
    (tools/compile_cpp.sh --ir writes it with the unoptimised one)."""
    return module_dir(ver) / "unit" / (tu + ".bc")


def module_object(ver: str) -> Path:
    return module_dir(ver) / "module.o"


def single_object(tu: str, ver: str) -> Path:
    return module_dir(ver) / "single" / (tu + ".o")


def unquote(name: str) -> str:
    if name.startswith('"'):
        return re.sub(r"\\([0-9A-Fa-f]{2})", lambda m: chr(int(m.group(1), 16)), name[1:-1])
    return name


class Unit:
    """What one file's IR defines and declares, and its named types."""

    def __init__(self, path: Path, tu: str):
        self.path, self.tu = path, tu
        self.types: dict[str, str] = {}          # %name -> body text
        self.defs: dict[str, tuple[str, bool]] = {}   # name -> (linkage, thread_local)
        self.decls: dict[str, re.Match] = {}     # name -> DECL match
        self.avail: set[str] = set()             # available_externally globals
        for line in path.read_text().splitlines():
            if line.startswith("%"):
                m = TYPE_LINE.match(line)
                if m:
                    self.types[m.group(1)] = m.group(2)
            elif line.startswith("@"):
                m = GLOBAL_LINE.match(line)
                if not m:
                    continue
                name, rest = unquote(m.group(1)), m.group(2)
                d = DECL.match(rest)
                if d:
                    self.decls[name] = d
                    continue
                first = rest.split(" ", 1)[0]
                linkage = first if first in LINKAGES else "external"
                if linkage == "available_externally":
                    self.avail.add(name)
                    continue
                words = re.match(r"^((?:[a-z_]+(?:\([a-z0-9]+\))? )*)(?:global|constant|alias|ifunc) ", rest)
                self.defs[name] = (linkage, bool(words and "thread_local" in words.group(1)))
            elif line.startswith("define "):
                m = DEFINE_LINE.match(line)
                if m:
                    words = m.group(1).split()
                    linkage = words[0] if words and words[0] in LINKAGES else "external"
                    if linkage != "available_externally":
                        self.defs[unquote(m.group(2))] = (linkage, False)


def tu_of(path: Path, ver: str) -> str:
    rel = path.resolve().relative_to((module_dir(ver) / "ir").resolve())
    return str(rel)[:-len(".bc")]


class Refusal(Exception):
    pass


def check_units(units: list[Unit]) -> tuple[list[str], list[str]]:
    """(symbols.txt lines, renamed internal names); raises Refusal on a name
    two files define with external linkage or a thread-local definition."""
    strong: dict[str, str] = {}
    local: dict[str, list[str]] = {}
    lines, errors = [], []
    for u in units:
        for name, (linkage, tls) in sorted(u.defs.items()):
            lines.append(f"{u.tu} {name} {linkage}")
            if linkage in LOCAL:
                if linkage == "internal":
                    local.setdefault(name, []).append(u.tu)
            elif linkage not in SHARED:
                if name in strong:
                    errors.append(f"{name} is defined by both {strong[name]} and {u.tu}")
                else:
                    strong[name] = u.tu
    if errors:
        raise Refusal("\n".join(errors))
    renamed = sorted(n for n, tus in local.items() if len(tus) > 1 or n in strong)
    return lines, renamed


class TypeTable:
    """The named types of the stand-in module: every type a stand-in needs,
    copied from the file that declares it under a name of its own
    (`%"s<k>.<name>"`), so two files' different bodies for one name never
    meet; llvm-link maps each to the declaration's type by structure."""

    def __init__(self, units: list[Unit]):
        self.units = units
        self.index = {id(u): k for k, u in enumerate(units)}
        self.memo: dict[tuple[int, str], str] = {}
        self.lines: list[str] = []
        self.opaque: list[str] = []

    def body_unit(self, u: Unit, t: str) -> Unit | None:
        if t in u.types and u.types[t] != "opaque":
            return u
        return next((o for o in self.units if o.types.get(t, "opaque") != "opaque"), None)

    def name(self, u: Unit, t: str) -> str:
        src = self.body_unit(u, t) or u
        key = (self.index[id(src)], t)
        if key in self.memo:
            return self.memo[key]
        bare = t[1:].strip('"')
        new = f'%"s{key[0]}.{bare}"'
        self.memo[key] = new
        body = src.types.get(t)
        if body is None or body == "opaque":
            self.opaque.append(f"{bare} ({u.tu})")
            body = "{ i8 }"
        self.lines.append(f"{new} = type {self.subst(src, body)}")
        return new

    def subst(self, u: Unit, text: str) -> str:
        return TYPE_REF.sub(lambda m: self.name(u, m.group(0)), text)


def once_stores(units: list[Unit], name: str) -> list[tuple[str, str]]:
    """[(unit, stored value)] for every `store` to the global `name` in the
    units' unoptimised IR (a once-stored row: tools/module_boundary.py)."""
    q = re.escape("@" + (name if re.fullmatch(r"[-a-zA-Z$._][-a-zA-Z$._0-9]*", name) else f'"{name}"'))
    pat = re.compile(r"^\s*store (?:volatile )?(?P<t>.+?) (?P<v>.+), (?P=t)\* " + q + r"(?:, align \d+)?(?:, !.*)?$")
    found = re.compile(q + r"\b").search
    out = []
    for u in units:
        for line in u.path.read_text().splitlines():
            if name in line and line.lstrip().startswith("store ") and found(line):
                m = pat.match(line)
                out.append((u.tu, m.group("v") if m else line.strip()))
    return out


def untaken_uses(units: list[Unit], name: str) -> list[tuple[str, str]]:
    """[(unit, line)] for every line of the units' unoptimised IR that names
    the global `name` other than its own declaration, a load from it or a
    store of another value to it (an untaken row: tools/module_boundary.py)."""
    q = re.escape("@" + (name if re.fullmatch(r"[-a-zA-Z$._][-a-zA-Z$._0-9]*", name) else f'"{name}"'))
    tail = r"(?:, align \d+)?(?:, !.*)?"
    ok = re.compile(r"^(?:" + q + r" = .*"
                    + r"|\s*%\S+ = load (?:volatile )?(?P<t>.+?), (?P=t)\* " + q + tail
                    + r"|\s*store (?:volatile )?(?P<s>.+?) (?P<v>(?!" + q + r"\b)[^,]+), (?P=s)\* " + q + tail + r")$")
    found = re.compile(q + r"\b").search
    out = []
    for u in units:
        for line in u.path.read_text().splitlines():
            if name in line and found(line) and not line.startswith("!") and not ok.match(line):
                out.append((u.tu, line.strip()))
    return out


def standins(units: list[Unit], ver: str, base=None, table=None, local=(), once=(),
             untaken=()) -> tuple[str, list[str]]:
    """(the stand-in module's text, a log line per declaration considered).
    `local`: the rows of config/local_data.<slug>.txt; a stand-in for one
    carries its writer. `once`: its once-stored rows; a stand-in for one is
    a pointer, null, and carries no writer (the store is the module's).
    `untaken`: its untaken rows; a stand-in for one is a pointer, null, and
    carries a writer storing its argument."""
    from base_elf import BaseElf
    from module_boundary import load, owner_of
    base = base or BaseElf(REPO_ROOT, ver)
    table = table or load(ver)
    defined = set()
    for u in units:
        defined |= set(u.defs)
    decls: dict[str, list[tuple[Unit, re.Match]]] = {}
    for u in units:
        for name, d in u.decls.items():
            if name not in defined:
                decls.setdefault(name, []).append((u, d))
    types = TypeTable(units)
    out, log = [], []
    for name in sorted(decls):
        addr = base.merged_row_address(name)
        if addr is None:
            addr = base.address_of(name)
        owner = owner_of(table, addr)
        where = f"0x{addr:x}" if addr is not None else "-"
        if owner != "game":
            log.append(f"KEEP {name} {where} {owner or 'no-address'}")
            continue
        u, d = decls[name][0]
        tls = d.group(3)
        unnamed = "unnamed_addr "     # llvm-link keeps the weakest of every declaration's
        vis = "protected "
        ty = types.subst(u, d.group(8))
        q = name if re.fullmatch(r"[-a-zA-Z$._][-a-zA-Z$._0-9]*", name) else '"' + name + '"'
        out.append(f"@{q} = {vis}{tls}{unnamed}{d.group(5)}global {ty} zeroinitializer{d.group(9) or ''}")
        log.append(f"DEF {name} {where}" + (" thread_local" if tls else ""))
        if name in local:
            if ty != "i8":
                raise Refusal(f"local data row {name}: declared as {ty}, not a bool")
            out.append(f"define protected void @{STANDIN_WRITER}{name}() {{\n  store i8 1, i8* @{q}, align 1\n"
                       f"  ret void\n}}")
            log.append(f"WRITER {name}")
        if name in once and not ty.endswith("*"):
            raise Refusal(f"local data row {name}: declared as {ty}, not a pointer")
        if name in untaken:
            if not ty.endswith("*"):
                raise Refusal(f"local data row {name}: declared as {ty}, not a pointer")
            out.append(f"define protected void @{STANDIN_WRITER}{name}({ty} %value) {{\n"
                       f"  store {ty} %value, {ty}* @{q}, align 8\n  ret void\n}}")
            log.append(f"WRITER {name} (its argument)")
    for name in sorted({n for u in units for n in u.avail} - defined):
        log.append(f"AVAILABLE_EXTERNALLY {name} (kept: no file defines it)")
    for o in types.opaque:
        log.append(f"OPAQUE {o} completed as {{ i8 }}")
    head = [f"; the stand-in definitions of the game module: written by tools/game_module.py; do not edit",
            'target datalayout = "e-m:e-i64:64-f80:128-n8:16:32:64-S128"',
            'target triple = "x86_64-scei-ps4"', ""]
    return "\n".join(head + types.lines + [""] + out) + "\n", log


def run(cmd: list[str], what: str) -> None:
    r = subprocess.run(cmd, cwd=REPO_ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        raise Refusal(f"{what} failed ({' '.join(cmd[:2])} ...)")


def opt_path() -> Path:
    """The opt of the game line: built from the compiler's own patched
    source beside llvm-link; TLG_OPT names another copy of it (a build
    tree's own, before an install)."""
    p = os.environ.get("TLG_OPT")
    return Path(p) if p else REPO_ROOT / LLVM_OPT


def used_odr(bc: Path, functions: set[str] | None = None, uses: dict[str, int] | None = None,
             variadic: set[str] | None = None, avail: set[str] | None = None) -> list[str]:
    """The linkonce_odr and weak_odr definitions of the linked module `bc`
    that another definition's body or initialiser names (step 3a). An alias
    of a definition does not use it. `functions`, when given, receives the
    names of the odr definitions that are functions, `variadic` those that
    take `...`, `avail` those of available_externally linkage, and `uses`
    how many times other definitions name each global."""
    ll = Path(str(bc) + ".ll")
    run([str(REPO_ROOT / LLVM_LINK), "-S", "-o", str(ll), str(bc)], "llvm-link -S")
    odr: set[str] = set()
    used: set[str] = set()
    cur = None
    with open(ll, errors="replace") as f:
        for line in f:
            if line.startswith("define "):
                m = DEFINE_LINE.match(line)
                if not m:
                    continue
                cur = unquote(m.group(2))
                words = m.group(1).split()
                if avail is not None and words and words[0] == "available_externally":
                    avail.add(cur)
                if words and words[0] in ODR:
                    odr.add(cur)
                    if functions is not None:
                        functions.add(cur)
                    if variadic is not None and "...)" in line[m.end():]:
                        variadic.add(cur)
                refs = [x for x in map(unquote, REF.findall(line[m.end():])) if x != cur]
                used.update(refs)
                if uses is not None:
                    for x in refs:
                        uses[x] = uses.get(x, 0) + 1
            elif line.startswith("@"):
                m = GLOBAL_LINE.match(line)
                if not m:
                    continue
                name, rest = unquote(m.group(1)), m.group(2)
                if avail is not None and rest.startswith("available_externally "):
                    avail.add(name)
                if rest.split(" ", 1)[0] in ODR:
                    odr.add(name)
                # an alias is another name of its definition, not a user of it
                if not ALIAS.match(rest):
                    refs = [x for x in map(unquote, REF.findall(rest)) if x != name]
                    used.update(refs)
                    if uses is not None:
                        for x in refs:
                            uses[x] = uses.get(x, 0) + 1
            elif line.startswith("}"):
                cur = None
            elif cur is not None and "@" in line:
                refs = [x for x in map(unquote, REF.findall(line)) if x != cur]
                used.update(refs)
                if uses is not None:
                    for x in refs:
                        uses[x] = uses.get(x, 0) + 1
    ll.unlink()
    return sorted(odr & used)


def base_call_sites(base, targets: set[int]) -> dict[int, list[int]]:
    """address -> the addresses of the base's direct calls and tail jumps
    (`call rel32`, `jmp rel32`) to it, for each of `targets`, over the whole
    text by the rel32 operand (as BaseElf.dso_handle reads them). A site
    counts only inside a function of the table."""
    import bisect
    text, va0 = base.text_bytes(), base.text["vaddr"]
    starts = sorted((a, a + sz) for a, sz, _n in base.functions)
    firsts = [a for a, _e in starts]
    out: dict[int, list[int]] = {t: [] for t in targets}
    for m in re.finditer(rb"[\xe8\xe9]", text):
        i = m.start()
        if i + 5 > len(text):
            break
        t = va0 + i + 5 + int.from_bytes(text[i + 1:i + 5], "little", signed=True)
        if t in out:
            k = bisect.bisect_right(firsts, va0 + i) - 1
            if k >= 0 and va0 + i + 5 <= starts[k][1]:
                out[t].append(va0 + i)
    return out


def held_odr(base, units: list[Unit], odr: list[str], functions: set[str], uses: dict[str, int],
             variadic: set[str]) -> tuple[list[str], list[str]]:
    """(held, log) for the used inline functions `odr` (step 3a): one the
    base holds out of line at an address (its row of
    config/matched.<slug>.txt, or its name in config/functions.<slug>.txt)
    that the linked module names once (`uses`) and that is not variadic is
    held external while a function the base calls it from (base_call_sites)
    is not defined by a unit of this module (a row or a draft). Made local,
    its one written caller's call would be its only use, which the link
    inlines always (D117) and then deletes it, where the base calls it.
    Named more than once, it is made local as before: the base's instance
    was local (a constant argument folded in, a return or an argument no
    caller reads dropped), and the inliner decides each call by its cost
    (docs/DECISIONS-2.md D118). A variadic function is never inlined
    (isInlineViable), and local its unread arguments are dropped at its
    calls. One without an address, and an odr definition that is not a
    function (an inline vtable), is made local as before."""
    table = dict(base._matched_symbols())
    table.update((n, a) for n, (a, _s) in base.func_by_name.items())

    def addr_of(n: str) -> int | None:
        # a row's own symbol or the table's name; a function named by its
        # FUN_ placeholder (`_Z12FUN_00f27820v`) as the gate resolves it
        if n in table:
            return table[n]
        ident = base.base_identifier(n)
        return table.get(ident) if ident.startswith("FUN_") else None

    at = {n: addr_of(n) for n in odr if n in functions and addr_of(n) is not None}
    sites = base_call_sites(base, set(at.values()))
    written = {addr_of(n) for u in units for n in u.defs} - {None}
    starts = sorted((a, a + sz, n) for a, sz, n in base.functions)
    firsts = [a for a, _e, _n in starts]
    import bisect

    def caller(va: int) -> tuple[int, str]:
        a, _e, n = starts[bisect.bisect_right(firsts, va) - 1]
        return a, n

    held, log = [], []
    for n in sorted(at):
        callers = {caller(s) for s in sites[at[n]]}
        missing = sorted(c for c in callers if c[0] not in written)
        if missing and uses.get(n, 0) == 1 and n not in variadic:
            held.append(n)
            log.append(f"HELD {n} 0x{at[n]:x}: {len(sites[at[n]])} base call site(s) in {len(callers)} function(s), "
                       f"{len(callers) - len(missing)} written, {uses.get(n, 0)} use(s) in the module; "
                       f"not written: {' '.join(c[1] for c in missing)}")
    nf = sum(1 for n in odr if n in functions)
    log.append(f"ODR {len(odr)} used: {len(odr) - nf} not functions, {nf - len(at)} functions without an address, "
               f"{len(at)} with one ({len(held)} held external, "
               f"{sum(1 for n in at if not sites[at[n]])} of the local with no base call site)")
    return held, log


def inlined_rows(ver: str) -> list[str]:
    """The rows of config/inlined.<slug>.txt (one symbol a line): a function
    of a unit of ours that the base holds at no address, because its link
    inlined it into every caller and dropped it (inlined_local)."""
    path = REPO_ROOT / "config" / f"inlined.{ver}.txt"
    if not path.exists():
        return []
    return [s[0] for s in (line.split() for line in path.read_text().splitlines()) if s and s[0][0] != "#"]


def inlined_local(base, units: list[Unit], names: list[str]) -> tuple[list[str], list[str]]:
    """(symbols, refusals) for the rows `names` this module defines (step
    3a): an external function the finished link could make local, as it
    exports none. A row is refused when the base has an address for it (a
    row, a name of the table, its FUN_ placeholder), when its definition is
    not an external function of exactly one unit, when it takes `...`, when
    no definition of the module calls it, and when a definition uses it
    other than by a direct call (its address taken: the base would then hold
    it at an address). A constructor's complete form that is an alias of its
    base form goes with it when both are rows."""
    table = dict(base._matched_symbols())
    table.update((n, a) for n, (a, _s) in base.func_by_name.items())
    out, errors = [], []
    texts = []
    for u in units if names else []:
        x = u.path.read_text(errors="replace")
        if any(n in x for n in names):
            texts.append(x)
    # alias -> the definition it names, both rows
    alias = {unquote(m.group(1)): unquote(m.group(2)) for x in texts
             for m in re.finditer(r'^@("?[^\s"]+"?) = [^\n]*\balias\b[^@\n]*@("?[^\s",)]+"?)', x, re.M)}
    alias = {a: d for a, d in alias.items() if a in names and d in names}
    for n in names:
        where = [u for u in units if u.defs.get(n, ("", ""))[0] not in LOCAL and n in u.defs]
        if not where:
            continue
        ident = base.base_identifier(n)
        at = table.get(n, table.get(ident) if ident.startswith("FUN_") else None)
        name = re.escape(n)
        sym = rf'@"?{name}"?(?![\w.$"])'
        head = re.compile(rf"^define [^\n]*{sym}\(([^\n]*)\)", re.M)
        call = re.compile(rf"\b(?:call|invoke) [^@\n]*{sym}\(")
        heads = [m for x in texts if n in x for m in head.finditer(x)]
        uses = re.compile(sym).search
        lines = [x for y in texts if n in y for x in y.splitlines()
                 if n in x and uses(x) and not x.startswith(("define ", "declare ", "!"))
                 and not any(re.match(rf'@"?{re.escape(a)}"? = ', x) for a in alias)]
        if at is not None:
            errors.append(f"inlined row {n}: the base holds it at 0x{at:x}")
        elif len(where) != 1 or len(heads) != (0 if n in alias else 1):
            errors.append(f"inlined row {n}: {len(heads)} function definitions in {len(where)} units, not one")
        elif heads and "..." in heads[0].group(1):
            errors.append(f"inlined row {n}: variadic, which the inliner never takes")
        elif not lines and n not in alias.values():
            errors.append(f"inlined row {n}: nothing in the module calls it")
        elif any(not call.search(x) or len(re.findall(sym, x)) != 1 for x in lines):
            errors.append(f"inlined row {n}: used other than by a direct call")
        else:
            out.append(n)
    return out, errors


def library_copies(base, units: list[Unit]) -> dict[str, int]:
    """symbol -> its base address, for the odr definitions of the units that
    the base holds in the libraries' part (step 3a): a function by the exact
    symbol of a row or of the function table (a destructor's base form by its
    complete form's, BaseElf.ctor_alias), below the game region; a vtable by
    its row of config/vtables*.<slug>.txt, proven as the gate proves it, in a
    `lib` range of config/modules.<slug>.txt."""
    from module_boundary import GAME_START, load, owner_of
    table = load(base.version)
    rows = base._row_symbols()
    out: dict[str, int] = {}
    for n in sorted({n for u in units for n, (linkage, _t) in u.defs.items() if linkage in ODR}):
        if n.startswith("_ZTV"):
            at = base.vtables.get(n)
            if at is None and n in base._derived:
                at = base._derived[n][0]
            if owner_of(table, at) == "lib" and base.address_of(n) == at:
                out[n] = at
            continue
        at = rows.get(n)
        if at is None and n in base.func_by_name:
            at = base.func_by_name[n][0]
        if at is None and base.ctor_alias(n) in base.func_by_name:
            at = base.func_by_name[base.ctor_alias(n)][0]
        if at is not None and at < GAME_START:
            out[n] = at
    return out


def drop_copies(bc: Path, names: set[str], out: Path) -> list[str]:
    """Write the unit's stage 1 bitcode `bc` to `out` with its odr
    definitions of `names` available_externally at default visibility and
    nothing else changed; returns those it holds (none: `out` is not
    written). The use-list order the reader gives `bc` is kept through the
    text, and the text of `out` must be the text assembled."""
    env = {**os.environ, "LD_LIBRARY_PATH": str(REPO_ROOT / "tools" / "cc" / "shim")}

    def tool(cmd: list[str]) -> None:
        r = subprocess.run(cmd, cwd=REPO_ROOT, capture_output=True, text=True, env=env)
        if r.returncode != 0:
            sys.stderr.write(r.stderr)
            raise Refusal(f"{Path(cmd[0]).name} failed on {bc} (the library's copies)")

    def text(src: Path, to: Path) -> list[str]:
        tool([str(REPO_ROOT / LLVM_DIS), "-preserve-ll-uselistorder", "-o", str(to), str(src)])
        return to.read_text().split("\n")

    out.parent.mkdir(parents=True, exist_ok=True)
    ll = out.with_suffix(".ll")
    lines, held, comdats = text(bc, ll), [], set()
    for i, line in enumerate(lines):
        m = DEFINE_LINE.match(line) if line.startswith("define ") else GLOBAL_LINE.match(line) if line.startswith("@") else None
        if not m:
            continue
        name = unquote(m.group(2) if line.startswith("define ") else m.group(1))
        if name not in names:
            continue
        new, n = re.subn(r"^(define |@\S+ = )(?:linkonce_odr|weak_odr) (?:protected |hidden )?", r"\1available_externally ", line)
        if n != 1 or ALIAS.match(line.split(" = ", 1)[-1]):
            raise Refusal(f"{bc}: {name} is the library's copy and not a plain odr definition: `{line[:120]}`")
        c = re.search(r",? comdat(?:\((\$" + NAME + r")\))?(?=[ ,]|$)", new)
        if c:
            comdats.add(c.group(1) or "$" + (m.group(2) if line.startswith("define ") else m.group(1)))
            new = new[:c.start()] + new[c.end():]
        lines[i] = new
        held.append(name)
    if not held:
        ll.unlink()
        return []
    for c in comdats:
        if any(f"comdat({c})" in x for x in lines):
            raise Refusal(f"{bc}: the comdat {c} of a library's copy holds another definition")
        lines.remove(f"{c} = comdat any")
    ll.write_text("\n".join(lines))
    tool([str(REPO_ROOT / LLVM_AS), "-preserve-bc-uselistorder", "-o", str(out), str(ll)])
    back = text(out, out.with_suffix(".back.ll"))
    if [x for x in back if x and not x.startswith("; ModuleID")] != [x for x in lines if x and not x.startswith("; ModuleID")]:
        raise Refusal(f"{bc}: the text of {out} is not the text assembled (the library's copies)")
    out.with_suffix(".back.ll").unlink()
    return held


def externals(bc: Path) -> set[str]:
    """The names a bitcode module defines with non-local linkage."""
    env = {**os.environ, "LD_LIBRARY_PATH": str(REPO_ROOT / "tools" / "cc" / "shim")}
    r = subprocess.run([str(REPO_ROOT / LLVM_NM), "--defined-only", str(bc)], cwd=REPO_ROOT, capture_output=True,
                       text=True, env=env)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        raise Refusal("llvm-nm failed on the linked module")
    names = set()
    for line in r.stdout.splitlines():
        s = line.split()
        if len(s) >= 2 and s[-2].isupper():
            names.add(s[-1])
    return names


def make_local(bc: Path, names: list[str], drop: bool = False) -> None:
    """Give `names` internal linkage in the linked module `bc`, in place,
    and nothing else: every other non-local definition is on the preserved
    list, and the symbol table before and after must differ by `names`
    alone. `drop`: the module's available_externally definitions, which the
    symbol table counts as undefined, become declarations with it."""
    before = externals(bc)
    missing = [n for n in names if n not in before]
    if missing:
        raise Refusal(f"local data: the linked module does not define {' '.join(missing[:8])} with external linkage")
    api = Path(str(bc) + ".preserved")
    api.write_text("".join(f"{n}\n" for n in sorted(before - set(names))))
    tmp = Path(str(bc) + ".local")
    env = {**os.environ, "LD_LIBRARY_PATH": str(REPO_ROOT / "tools" / "cc" / "shim")}
    r = subprocess.run([str(opt_path()), "-internalize", f"-internalize-public-api-file={api}",
                        *(["-elim-avail-extern"] if drop else []),
                        "-preserve-bc-uselistorder", "-o", str(tmp), str(bc)], cwd=REPO_ROOT, capture_output=True,
                       text=True, env=env)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        raise Refusal("opt -internalize failed on the linked module")
    after = externals(tmp)
    if before - after != set(names) or after - before:
        raise Refusal("the internalising step did not change exactly the names asked: "
                      + " ".join(sorted((before - after) ^ set(names) | (after - before))[:8]))
    tmp.replace(bc)


def build(bcs: list[Path], out: Path, ver: str, single: bool = False, base=None) -> list[str]:
    """Link the files and their stand-ins and compile the module to `out`.
    Returns the stand-in log."""
    units = [Unit(p.with_suffix(".ll"), tu_of(p, ver)) for p in bcs]
    lines, renamed = check_units(units)
    from base_elf import BaseElf
    from module_boundary import folded_rows, local_proof, local_rows, once_proof, once_rows, untaken_proof, untaken_rows
    base = base or BaseElf(REPO_ROOT, ver)
    rows = local_rows(ver)
    named = {n for u in units for n in list(u.defs) + list(u.decls)}
    local = [n for n in rows if n in named]
    proofs = {}
    if local:
        proofs, errors = local_proof(base, local)
        if errors:
            raise Refusal("\n".join(errors))
    once = {n: r for n, r in once_rows(ver).items() if n in named}
    # a module of one file (the pre-screen, `single`) that is not the storing
    # unit cannot hold the store: the row is left out there, the variable
    # stays external, and only the gate's whole module measures its readers
    skipped = [n for n, (_fn, tu) in once.items() if single and tu not in {u.tu for u in units}]
    once = {n: r for n, r in once.items() if n not in skipped}
    if once:
        oproofs, errors = once_proof(base, once)
        if errors:
            raise Refusal("\n".join(errors))
        for n, (fn, tu) in once.items():
            stores = once_stores(units, n)
            bad = [f"{t}: {v}" for t, v in stores if "@" not in v or "%" in v]
            if bad or [t for t, _v in stores] != [tu]:
                raise Refusal(f"local data row {n} (stored once by {fn} in {tu}): the module's units store it "
                              + (", ".join(f"in {t} ({v})" for t, v in stores) or "nowhere")
                              + f"; the base has one store of a constant, and the module must hold it in {tu} "
                              "alone (tools/module_boundary.py, once-stored pointers)")
        proofs.update(oproofs)
    # a folded row (docs/DECISIONS-2.md D101): a variable the base holds no
    # bytes of; what the sources can show is checked here, the rest by the
    # gate's layout (a variable that survives has no address and is refused)
    folded = {n: tu for n, tu in folded_rows(ver).items() if n in named}
    for n, tu in folded.items():
        if re.fullmatch(r"D_[0-9a-f]+", n) or base.address_of(n) is not None:
            raise Refusal(f"local data row {n} (folded): it has an address in the base; a folded row is a "
                          "variable the base holds no bytes of")
        defs = [u for u in units if n in u.defs]
        if [u.tu for u in defs] not in ([], [tu]):
            raise Refusal(f"local data row {n} (folded, {tu}): defined by {', '.join(u.tu for u in defs)}")
        for u in defs:
            q = re.escape("@" + n)
            line = next((x for x in u.path.read_text().splitlines() if re.match(q + r" = ", x)), "")
            if u.defs[n][0] != "external" or not re.search(r" global .* zeroinitializer(, align \d+)?$", line):
                raise Refusal(f"local data row {n} (folded, {tu}): its definition is not a zero-initialised "
                              f"aggregate with external linkage (a scalar is folded before the link's "
                              f"DeadArgumentElimination: D101): `{line.strip()}`")
        stores = once_stores(units, n)
        if stores:
            raise Refusal(f"local data row {n} (folded, {tu}): stored in " + ", ".join(t for t, _v in stores)
                          + "; a folded row is never written")
        proofs[n] = f"{n} folded: one zero definition in {tu}, no store in any unit, no address in the base"
    # an untaken row (docs/DECISIONS-2.md D102): proven from the base; in the
    # module only loads and stores of it, and a writer while it is a stand-in
    untaken = [n for n in untaken_rows(ver) if n in named]
    if untaken:
        uproofs, errors = untaken_proof(base, untaken)
        if errors:
            raise Refusal("\n".join(errors))
        for n in untaken:
            bad = untaken_uses(units, n)
            if bad:
                raise Refusal(f"local data row {n} (untaken): " + "; ".join(f"{t}: `{l}`" for t, l in bad[:4])
                              + "; the base never takes its address, and the module may only load and store it")
            if any(n in u.defs for u in units) and not [v for _t, v in once_stores(units, n) if "%" in v]:
                raise Refusal(f"local data row {n} (untaken): a unit defines it and no unit stores into it a value "
                              "that is not a constant; GlobalOpt would fold its loads (no writer is generated "
                              "for a variable a file defines)")
        proofs.update(uproofs)
    text, log = standins(units, ver, base, local=set(local), once=set(once), untaken=set(untaken))
    log += [f"ONCE-NOT-IN-THIS-MODULE {n} (its store is in {once_rows(ver)[n][1]})" for n in skipped]
    work = out.parent / (out.name[:-2] if out.name.endswith(".o") else out.name)
    out.parent.mkdir(parents=True, exist_ok=True)
    sl = Path(str(work) + ".standins.ll")
    sl.write_text(text)
    bc = Path(str(work) + ".bc")
    rsp = Path(str(work) + ".inputs")
    if not opt_path().exists():
        raise Refusal(f"no opt at {opt_path()}: tools/build_llvm.sh {_line_version()} builds it beside llvm-link "
                      "(TLG_OPT names another copy)")
    stage1 = [unit_path(u.tu, ver) for u in units]
    for p, s1 in zip(bcs, stage1):
        if not s1.exists() or s1.stat().st_mtime < p.stat().st_mtime:
            raise Refusal(f"{s1.relative_to(REPO_ROOT)} (stage 1) is missing or older than the unit's bitcode: "
                          "tools/compile_cpp.sh --ir writes both")
    copies = library_copies(base, units)
    dropped: set[str] = set()
    for i, u in enumerate(units):
        if copies.keys() & u.defs.keys():
            to = Path(str(work) + ".libcopies") / f"{u.tu}.bc"
            names = drop_copies(stage1[i], set(copies), to)
            if names:
                stage1[i] = to
                dropped |= set(names)
                log += [f"LIBRARY {n} 0x{copies[n]:x} in {u.tu}" for n in sorted(names)]
    rsp.write_text("".join(f"{p}\n" for p in bcs) + f"{sl}\n")
    s1rsp = Path(str(work) + ".units")
    s1rsp.write_text("".join(f"{p}\n" for p in stage1) + f"{sl}\n")
    run([str(REPO_ROOT / LLVM_LINK), "-o", str(bc), f"@{s1rsp}"], "llvm-link")
    defined = {n for u in units for n, (linkage, _t) in u.defs.items() if linkage not in LOCAL}
    defined |= {x.split()[1] for x in log if x.startswith("DEF ")}
    local = ([n for n in local if n in defined] + [n for n in once if n in defined]
             + [n for n in folded if n in defined] + [n for n in untaken if n in defined])
    functions: set[str] = set()
    uses: dict[str, int] = {}
    variadic: set[str] = set()
    avail: set[str] = set()
    odr = used_odr(bc, functions, uses, variadic, avail)
    if avail - dropped:
        raise Refusal(f"available_externally definitions in the linked module: {' '.join(sorted(avail - dropped)[:8])}")
    if dropped & set(odr):
        raise Refusal(f"the library's copies are still defined: {' '.join(sorted(dropped & set(odr))[:8])}")
    held, held_log = held_odr(base, units, odr, functions, uses, variadic)
    odr = [n for n in odr if n not in set(held)]
    log += held_log
    inlined, errors = inlined_local(base, units, inlined_rows(ver))
    if errors:
        raise Refusal("\n".join(errors))
    log += [f"INLINED {n}" for n in inlined]
    odr += inlined
    if local or odr or dropped:
        make_local(bc, local + odr, drop=bool(dropped))
        log += [f"LOCAL {proofs[n]}" for n in local]
        Path(str(work) + ".odr").write_text("".join(f"{n}\n" for n in odr))
    lto = Path(str(work) + ".lto.bc")
    env = {**os.environ, "LD_LIBRARY_PATH": str(REPO_ROOT / "tools" / "cc" / "shim")}
    # the two vectorisers on, as the link's own driver sets them (libLTO,
    # LTOCodeGenerator::optimize: PMB.LoopVectorize and PMB.SLPVectorize);
    # opt's -std-link-opts leaves them at their options' defaults, off.
    # The link's inliner at 175, read from the base (docs/DECISIONS.md D85):
    # the census of the link's call sites gives cross-unit callees inlined
    # at a cost of 130 or less and kept from 175; every stock 3.7.1 link
    # driver builds its inliner at 225, so the value is the link driver's
    # own, not a default
    r = subprocess.run([str(opt_path()), "-std-link-opts", "-vectorize-loops", "-vectorize-slp",
                        "-inline-threshold=175",
                        "-preserve-bc-uselistorder", "-o", str(lto), str(bc)],
                       cwd=REPO_ROOT, capture_output=True, text=True, env=env)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        raise Refusal("opt -std-link-opts failed on the linked module")
    run([str(REPO_ROOT / "tools" / "compile_cpp.sh"), "--codegen", MODULE_PREFIX, str(lto), str(out)],
        "code generation")
    Path(str(work) + ".standins.log").write_text("\n".join(log) + "\n")
    if not single:
        (out.parent / "symbols.txt").write_text(
            "# <tu> <symbol> <linkage>: every definition of every game file (tools/game_module.py)\n"
            + "".join(f"{x}\n" for x in lines)
            + "".join(f"renamed {n}\n" for n in renamed))
    return log


_SYMBOLS: dict[tuple, tuple[dict[str, set[str]], set[str]]] = {}


def load_symbols(ver: str) -> tuple[dict[str, set[str]], set[str]]:
    """({tu: {symbol}}, {renamed internal name}) from build/<slug>/game/symbols.txt.
    The gate asks once per unit, so the parse is kept for the file as it
    stands (path, mtime, size); callers read the result and never change it."""
    p = module_dir(ver) / "symbols.txt"
    st = p.stat() if p.exists() else None
    key = (str(p), st.st_mtime_ns if st else None, st.st_size if st else None)
    if key in _SYMBOLS:
        return _SYMBOLS[key]
    by_tu: dict[str, set[str]] = {}
    renamed: set[str] = set()
    if st:
        for line in p.read_text().splitlines():
            if line.startswith("#"):
                continue
            s = line.split()
            if len(s) == 2 and s[0] == "renamed":
                renamed.add(s[1])
            elif len(s) >= 2:
                by_tu.setdefault(s[0], set()).add(s[1])
    _SYMBOLS.clear()
    _SYMBOLS[key] = (by_tu, renamed)
    return by_tu, renamed


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", required=True)
    ap.add_argument("--single", action="store_true", help="a module of one file (no symbols.txt)")
    ap.add_argument("inputs", nargs="+", help="the units' bitcode files, or @<list>")
    a = ap.parse_args(argv)
    ver = os.environ.get("VERSION") or detect_version(REPO_ROOT)
    lls: list[Path] = []
    for i in a.inputs:
        if i.startswith("@"):
            lls += [Path(x) for x in Path(i[1:]).read_text().split()]
        else:
            lls.append(Path(i))
    lls = [p if p.is_absolute() else REPO_ROOT / p for p in lls]
    import time

    started = time.monotonic()
    try:
        log = build(lls, REPO_ROOT / a.out, ver, single=a.single)
    except Refusal as e:
        print(f"game_module: {e}", file=sys.stderr)
        return 1
    n = sum(1 for x in log if x.startswith("DEF "))
    print(f"game_module: {len(lls)} unit(s), {n} stand-in(s) -> {a.out}")
    total = time.monotonic() - started
    parts = ", ".join(f"{k} {v:.0f} s" for k, v in sorted(_CHILD_SECONDS.items(), key=lambda kv: -kv[1]))
    print(f"game_module: {total:.0f} s: own {total - sum(_CHILD_SECONDS.values()):.0f} s, {parts}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
