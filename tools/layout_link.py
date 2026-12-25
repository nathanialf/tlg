#!/usr/bin/env python3
"""
layout_link.py: rebuild the executable's loaded segments and compare them whole.

The ico project's gate links every object at the original addresses, fills
the functions still unwritten with stubs taken from the user's own ELF, and
compares the result with the base byte for byte. This is that gate for a
target whose linker is not public: instead of a linker, the image is laid
out here.

    1. Start from the base's loaded segments (the user's own eboot.elf): the
       text segment (code, read-only data, the PLT, the unwind tables), the
       RELRO (vtables, the GOT) and the data segment, every byte not yet
       claimed exactly as shipped.
    2. For every row of config/matched.<slug>.txt, take the function's bytes
       from the compiled object and RESOLVE its relocations the way the
       original link did: a call to FUN_x becomes the displacement to FUN_x's
       address in the table; a reference to D_<hex> to that address; a call
       to an import to its PLT stub; a GOT load to the import's GOT slot; a
       string literal the object defines to the one place the base holds
       those bytes. Write the result at the function's address.
    2b. For every row of config/data.<slug>.txt (`D_<hex> <tu> [<symbol>]`),
       take the object the TU defines under that name, resolve its pointer
       fields (an R_X86_64_64 to a function or a D_<hex> becomes the address,
       which is what the base's file holds at a slot its loader relocates;
       the base must carry a RELATIVE relocation at that slot) and write it
       at the address. An object in the NOBITS tail of the data segment
       (.bss) has no bytes to compare; it counts as owned.
    2c. A claimed game function's own jump table (a switch the game line,
       PIC, lowers to 32-bit entries in .rodata, each the target block's
       address minus the table's) has no row: it is derived from the
       function's row every run (jump_table). Its address is where the base's
       `lea` points, inside the game's rodata (config/modules.<slug>.txt);
       every entry, an R_X86_64_PC32 to a block of that function, must equal
       the base's word at that entry or the row fails naming the entry; the
       table is then laid at its address like a data object, and may overlap
       no other claimed object or table. A table ends where the function's
       next one begins (its tables lie end to end in its own
       .rodata.<function> section, each reached by its own `lea`). A
       relocation other than a pointer in any other data object is still
       refused (a layout extension).
    2d. A constant a claimed game function reads from the module's plain
       .rodata (a 32-byte vector constant: LLVM 3.7.1 has no .rodata.cst32)
       has no row either (rodata_constant): the bytes the instruction reads,
       as many as its operand is wide, at the offset its relocation gives,
       must equal the base's bytes where the base's own instruction points,
       inside the game's rodata, or the row fails with both. A constant-pool
       entry (.rodata.cst4/8/16) any claimed function reads, library or
       game, is compared the same way at its operand's full width, inside a
       read-only segment of the base.
    2e. The guard of a game function's local static has no row and no name
       the source can write: its address is the base's own reference at the
       site, proven by the function's test of it, the guard calls after its
       `lea`, the game's .bss, one address per guard over every reference
       and no overlap with its static or any claimed object (static_guard).
    3. Compare every segment with the base, whole. Any differing byte names
       the function or data object it falls in (or the gap, which would mean
       a claimed object overran its size).

A relocation the resolver cannot place (a data symbol without a D_<hex>
name, a literal the base holds in two places) fails the function with a
message, never a guess. The PLT, the GOT and the dynamic tables are Sony's
linker's output: they are compared like everything else and come from the
base until a source for them exists.

    layout_link.py              build/<slug>/<segment>.bin and build/<slug>/layout.json;
                                prints the differing functions and objects; exit 1 if any
    layout_link.py --quiet
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import subprocess
import sys
import time
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
from tlg_version import build_dir, config_path, detect_version  # noqa: E402
from base_elf import (BaseElf, R_X86_64_64, R_X86_64_32, R_X86_64_32S, R_X86_64_PC32,  # noqa: E402
                      R_X86_64_PLT32, R_X86_64_GOTPCREL, R_X86_64_GOTPCRELX, R_X86_64_REX_GOTPCRELX)
import match_check as mc  # noqa: E402
import gate_pool  # noqa: E402


def load_matched(ver: str) -> list[tuple[str, str, str]]:
    rows = []
    p = config_path(REPO_ROOT, ver, "matched", "txt")
    if p.exists():
        for line in p.read_text().splitlines():
            s = line.split("#", 1)[0].split()
            if len(s) >= 2:
                rows.append((s[0], s[1], s[2] if len(s) > 2 else s[0]))
    return rows


def load_data_rows(ver: str) -> list[tuple[str, str, str]]:
    rows = []
    p = config_path(REPO_ROOT, ver, "data", "txt")
    if p.exists():
        for line in p.read_text().splitlines():
            s = line.split("#", 1)[0].split()
            if len(s) >= 2:
                rows.append((s[0], s[1], s[2] if len(s) > 2 else s[0]))
    return rows


def object_data_symbols(obj: Path, stream=None) -> dict[str, tuple[bytes, list[mc.Reloc], bool]]:
    """symbol -> (bytes, [Reloc], is_nobits) for every STT_OBJECT the object
    defines (its initialised bytes from .data/.rodata, or zeros for .bss)."""
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    out = {}
    with (stream or obj.open("rb")) as f:
        elf = ELFFile(f)
        symtab = elf.get_section_by_name(".symtab")
        syms = list(symtab.iter_symbols())
        locs = mc.named_locals(syms)
        relocs_by_sec: dict[int, list] = {}
        for sec in elf.iter_sections():
            if isinstance(sec, RelocationSection):
                for r in sec.iter_relocations():
                    sym = syms[r["r_info_sym"]]
                    name, addend, value, size = mc.reloc_symbol(
                        elf, locs, sym, r["r_addend"] if "r_addend" in r.entry else 0)
                    relocs_by_sec.setdefault(sec["sh_info"], []).append(
                        mc.Reloc(r["r_offset"], mc.RELOC_WIDTH.get(r["r_info_type"], 4), r["r_info_type"],
                                 name, addend, sym["st_shndx"], value, size))
        for sym in syms:
            if sym["st_info"]["type"] != "STT_OBJECT" or sym["st_shndx"] in ("SHN_UNDEF", "SHN_ABS", "SHN_COMMON"):
                continue
            shndx = sym["st_shndx"]
            sec = elf.get_section(shndx)
            lo, size = sym["st_value"], sym["st_size"]
            nobits = sec["sh_type"] == "SHT_NOBITS"
            data = bytes(size) if nobits else sec.data()[lo:lo + size]
            rl = [mc.Reloc(r.offset - lo, r.width, r.type, r.symbol, r.addend, r.sym_section, r.sym_value, r.sym_size)
                  for r in relocs_by_sec.get(shndx, []) if lo <= r.offset < lo + size]
            out[sym.name] = (data, sorted(rl, key=lambda r: r.offset), nobits)
    return out


_OBJ_DATA: dict[tuple[str, int], dict] = {}


def tu_data_symbols(tu: str, obj: Path, ver: str) -> dict:
    """object_data_symbols(obj), read once per object, narrowed for the game
    module to the objects the unit itself defines (match_check.tu_functions:
    an internal name two game files define is left out, the link renamed it).
    The module's stand-ins are not any unit's and are never laid out: a
    reference to one resolves by its name's address like any declaration."""
    key = (str(obj), obj.stat().st_mtime_ns)
    if key not in _OBJ_DATA:
        _OBJ_DATA[key] = mc.cached_object_parse("objdata", obj, object_data_symbols)
    objs = _OBJ_DATA[key]
    if not mc.is_module_tu(tu) or obj != mc.object_path(tu, ver):
        return objs
    import game_module as gm
    by_tu, renamed = gm.load_symbols(ver)
    mine = by_tu.get(tu, set()) - renamed
    return {k: v for k, v in objs.items() if k in mine}


def bytes_at(base: BaseElf, va: int, blob: bytes) -> bool:
    """Whether `blob` is the base's bytes at `va`, inside one loaded segment
    (what BaseElf.find_bytes would report at that address)."""
    for p in base.loaded_segments():
        if p["vaddr"] <= va and va + len(blob) <= p["vaddr"] + p["filesz"]:
            o = p["offset"] + va - p["vaddr"]
            return base.data[o:o + len(blob)] == blob
    return False




def _object_functions(obj: Path) -> dict:
    """match_check.object_functions, once per object (it caches by state)."""
    return mc.object_functions(obj)


_ROW_BY_SYMBOL: dict[tuple[Path, str], int] = {}  # (object, symbol) -> a claimed row's address
_CLAIMED_OBJECTS: list[Path] = []     # every claimed unit's object (build_image fills it)
_DEFINERS: dict[str, list[Path]] = {}  # function name -> the claimed objects defining it


def _objects_defining(name: str) -> list[Path]:
    """The claimed units' objects that define the function `name`, each
    object parsed once."""
    if name not in _DEFINERS:
        _DEFINERS[name] = [o for o in _CLAIMED_OBJECTS if name in _object_functions(o)]
    return _DEFINERS[name]


def _function_at_hint(base: BaseElf, obj: Path, name: str, hint: int) -> bool:
    """Whether the object's function `name` sits at `hint` in the base:
    instruction by instruction with its relocations masked and their targets
    checked, as the gate compares a claimed row (match_check.compare); a raw
    byte search cannot find it when the code holds an unrelocated field (a
    vtable load, 0x87950's and 0x85d80's initializers)."""
    funcs = _object_functions(obj)
    if name not in funcs:
        return False
    code, relocs = funcs[name]
    try:
        base_bytes = base.read(hint, len(code))
    except Exception:  # noqa: BLE001
        return False
    if len(base_bytes) != len(code):
        return False
    res = mc.compare(code, relocs, base_bytes, hint, base)
    return res["obj_insns"] == res["base_insns"] and res["equal"] == res["obj_insns"] and res["targets_ok"]


def _relocated_data(base: BaseElf, obj: Path, r: mc.Reloc, hint: int | None):
    """A data object of the unit that holds pointers (SimplifyCFG's lookup
    table of the kinds' names in 0xb7e0's file, four relocated pointers in
    .data.rel.ro.local): its bytes are zero before the link, so it is found
    by the bytes the linker gives it, each entry filled with its target as the
    base's own table (the field's hint) points at it. None when the symbol's
    data holds no relocation (a string literal); else (bytes, "") or
    (None, why); `off` is the table's offset in the section, the symbol's
    address plus `off` being the table's."""
    # a PC-relative field's addend carries the field's own width (the field
    # is the last of its instruction, a lea or a load with no immediate)
    off = r.addend + (r.width if r.type in mc.PCREL_TYPES else 0)
    if off < 0:
        return None
    start = r.sym_value + off
    drl, size, strings = mc.object_data_relocs(obj, r.sym_section, start, 0)
    if strings or not drl:
        return None
    raw = mc.object_bytes_of(obj, r.sym_section, start, size)
    filled = bytearray(raw)
    for d in drl:
        if d.type != R_X86_64_64 or d.width != 8:
            return (None, f"{r.symbol}: a relocation of type {d.type} at +{d.offset:#x} of a data object (a layout extension)"), off
        entry_hint = None
        if hint is not None:
            try:
                word = struct.unpack("<Q", base.read(hint + off + d.offset, 8))[0]
                entry_hint = word - d.addend
            except Exception:  # noqa: BLE001
                entry_hint = None
        s, why = resolve_symbol_address(base, obj, d, entry_hint)
        if s is None:
            return (None, f"{r.symbol}: entry at +{d.offset:#x}: {why}"), off
        struct.pack_into("<Q", filled, d.offset, (s + d.addend) & 0xFFFFFFFFFFFFFFFF)
    return (bytes(filled), ""), off


_GAME_RODATA: list[tuple[int, int]] = []


def game_rodata(ver: str) -> list[tuple[int, int]]:
    """The game's read-only data ranges of config/modules.<slug>.txt (the rows
    `<lo> <hi> game rodata ...`), where the game line's jump tables lie."""
    if not _GAME_RODATA:
        for line in config_path(REPO_ROOT, ver, "modules", "txt").read_text().splitlines():
            s = line.split("#", 1)[0].split()
            if len(s) >= 4 and s[2] == "game" and s[3] == "rodata":
                _GAME_RODATA.append((int(s[0], 16), int(s[1], 16)))
    return _GAME_RODATA


_GAME_BSS: list[tuple[int, int]] = []


def game_bss(ver: str) -> list[tuple[int, int]]:
    """The game's zero-initialised data ranges of config/modules.<slug>.txt
    (the rows `<lo> <hi> game bss ...`), where the guards of the game's
    function-local statics lie."""
    if not _GAME_BSS:
        for line in config_path(REPO_ROOT, ver, "modules", "txt").read_text().splitlines():
            f = line.split("#", 1)[0].split()
            if len(f) >= 4 and f[2] == "game" and f[3] == "bss":
                _GAME_BSS.append((int(f[0], 16), int(f[1], 16)))
    return _GAME_BSS


def jump_table(base: BaseElf, obj: Path, r: mc.Reloc, own: str, addr: int, size: int,
               hint: int | None, ver: str, starts: set[int] | None = None):
    """A claimed function's own jump table (the game line, x86_64-scei-ps4 PIC:
    a switch lowered to 32-bit entries in .rodata, each the target block's
    address minus the table's, loaded by one `lea` of the table's section).
    None when `r` (a relocation of the function `own`, laid at `addr`, `size`
    bytes) does not refer to such a table, which leaves every other data
    object to _relocated_data and its refusal of any relocation but a pointer.
    Else (table address, bytes) or a string naming why the row fails. Nothing
    is trusted: the table's address T is where the base's own `lea` points,
    inside the game's rodata (config/modules.<slug>.txt); the object's table
    must be exactly its entries, each an R_X86_64_PC32 to a block b_i of this
    function; and every entry i must be the base's: the 32-bit word at
    T + 4*i equals (addr + b_i) - T. The table is derived from the row every
    gate and re-proven every run; build_image lays its bytes at T and the
    segment comparison covers them."""
    if r.type != R_X86_64_PC32 or r.sym_size != 0 or not r.symbol.startswith(".") \
            or not isinstance(r.sym_section, int) or r.sym_section <= 0:
        return None
    off = r.addend + r.width
    if off < 0:
        return None
    start = r.sym_value + off
    # the table ends where the function's next table begins: a function with
    # several switches has its tables one after another in its own
    # .rodata.<function> section, each reached by its own `lea`, so the read
    # to the section's end stops at the next offset of that section any
    # PC-relative relocation of the function reaches (round 791B: 75 game
    # functions of the base have two or more tables, laid end to end and
    # never sharing a byte; the read to the end took FUN_00da2eb0's first
    # table as all three and the next `lea`'s table as overlapping it)
    later = [s for s in (starts or ()) if s > start]
    drl, tsize, strings = mc.object_data_relocs(obj, r.sym_section, start, min(later) - start if later else 0)
    mine = (".text." + own, own)
    if strings or not any(d.symbol in mine for d in drl):
        return None
    where = f"jump table of {r.symbol}+{off:#x}"
    if hint is None:
        return f"{where}: the base's lea field cannot be read"
    T = hint + off
    if not any(lo <= T and T + tsize <= hi for lo, hi in game_rodata(ver)):
        return f"{where}: the base's lea points at 0x{T:x}, not inside the game's rodata"
    if [d.offset for d in drl] != list(range(0, tsize, 4)):
        return f"{where}: the table's {tsize} bytes are not exactly its 4-byte entries"
    out = bytearray(tsize)
    for i, d in enumerate(drl):
        if d.type != R_X86_64_PC32 or d.width != 4 or d.symbol not in mine:
            return f"{where}: entry {i} (+{d.offset:#x}) is a relocation of type {d.type} to {d.symbol}, not a block of {own}"
        b = d.addend - d.offset   # S + A - P with P = T + offset: A - offset is the block
        if not 0 <= b < size:
            return f"{where}: entry {i} (+{d.offset:#x}) targets +{b:#x}, outside the function"
        want = addr + b - T
        try:
            have = struct.unpack("<i", base.read(T + d.offset, 4))[0]
        except Exception:  # noqa: BLE001
            return f"{where}: entry {i} at 0x{T + d.offset:x} cannot be read in the base"
        if have != want:
            return (f"{where} at 0x{T:x}: entry {i} (+{d.offset:#x}) targets +{b:#x} (0x{addr + b:x}), "
                    f"the base's entry targets 0x{T + have:x}")
        struct.pack_into("<i", out, d.offset, want)
    return T, bytes(out)


_RIP_CODE: bytes | None = None
_RIP_TABLE: tuple[list, list] = ([], [])


def _instruction_at(code: bytes, offset: int) -> tuple[int, int, str, int, list] | None:
    """The instruction of `code` that holds the byte at `offset`: (address,
    size, mnemonic, the displacement's offset in it, the width of each of its
    RIP-relative memory operands). The function is disassembled once, in a
    straight line from its first byte, and the list kept while the same code
    is asked about: a function has a relocation in most of its instructions,
    and a walk from the start for each made the layout quadratic in a
    function's size (621 s for the one function of 273 KB)."""
    global _RIP_CODE, _RIP_TABLE
    import bisect
    if _RIP_CODE is None or not (_RIP_CODE is code or _RIP_CODE == code):
        from capstone import CS_ARCH_X86, CS_MODE_64, Cs
        from capstone.x86 import X86_OP_MEM, X86_REG_RIP
        md = Cs(CS_ARCH_X86, CS_MODE_64)
        md.detail = True
        starts, rows = [], []
        for ins in md.disasm(code, 0):
            starts.append(ins.address)
            rows.append((ins.address, ins.size, ins.mnemonic, ins.disp_offset,
                         [op.size for op in ins.operands if op.type == X86_OP_MEM and op.mem.base == X86_REG_RIP]))
        _RIP_CODE, _RIP_TABLE = code, (starts, rows)
    starts, rows = _RIP_TABLE
    i = bisect.bisect_right(starts, offset) - 1
    if i < 0 or offset >= rows[i][0] + rows[i][1]:
        return None
    return rows[i]


def rip_access(code: bytes, offset: int) -> tuple[int, int, str] | None:
    """What the instruction holding the relocated field at `offset` reads or
    writes through its RIP-relative operand: (bytes from the field to the
    instruction's end, the operand's width in bytes, the mnemonic); None when
    the field is not the displacement of such an operand or the instruction
    only takes the address (`lea`: no width to read)."""
    ins = _instruction_at(code, offset)
    if ins is None:
        return None
    address, size, mnemonic, disp_offset, widths = ins
    if mnemonic == "lea" or disp_offset != offset - address:
        return None
    for width in widths:
        if width:
            return address + size - offset, width, mnemonic
    return None


def rodata_table_access(view, code: bytes, r: mc.Reloc) -> tuple[int, int, str] | None:
    """A table the compiler left in the game module's plain read-only data
    and a claimed function takes the address of (`lea r, [rip + .rodata +
    addend]`: SimplifyCFG's lookup tables, `switch.table`, which have no
    symbol of their own): (bytes from the field to the instruction's end, the
    table's extent, "lea"). The extent runs from the table's first byte to the
    next offset of the section any PC-relative relocation of the object
    reaches (the next table or constant), or to the section's end; the whole
    of it must then equal the base's bytes where the base's `lea` points, as
    rodata_constant compares a read. None when the field is not a `lea`'s."""
    tail = None
    ins = _instruction_at(code, r.offset)
    if ins is None:
        return None
    address, size, mnemonic, disp_offset, widths = ins
    if mnemonic != "lea" or disp_offset != r.offset - address:
        return None
    if widths:
        tail = address + size - r.offset
    if tail is None:
        return None
    data = view.sections[r.sym_section][0]
    start = r.sym_value + r.addend + tail
    starts = set()
    for _sec, rels in view.relocs.items():
        for _off, ty, si, addend in rels:
            s = view.syms[si]
            if ty in (R_X86_64_PC32, R_X86_64_PLT32) and s["st_shndx"] == r.sym_section:
                starts.add(s["st_value"] + addend + 4)
    later = [s for s in starts if s > start]
    end = min(later) if later else len(data)
    if end <= start:
        return None
    size = switch_table_size(code, r.offset)
    if size is not None and 0 < end - start - size < 16 and end % 16 == 0 and not any(data[start + size:end]):
        end = start + size      # the rest is the section's padding before the next aligned object
    return tail, end - start, "lea"


def switch_table_size(code: bytes, offset: int) -> int | None:
    """The size of the lookup table whose address the `lea` at `offset` takes,
    from the function's own instructions: SimplifyCFG checks the index
    (`cmp index, last; ja`) and reads the table at `[table + index*scale]`, so
    the table holds (last + 1) * scale bytes. None when either is not found
    in the straight code around the `lea`."""
    ins = list(mc.disasm(code, 0))
    at = next((i for i, x in enumerate(ins) if x.address <= offset < x.address + x.size), None)
    if at is None:
        return None
    table = ins[at].op_str.split(",")[0]
    scale = next((int(m.group(1)) for x in ins[at + 1:at + 16]
                  if (m := re.search(r"\[" + table + r" \+ \w+\*(\d)\]", x.op_str))), None)
    if scale is None:
        return None
    for i in range(at - 1, max(0, at - 16), -1):
        if ins[i].mnemonic == "ja" and ins[i - 1].mnemonic == "cmp":
            last = ins[i - 1].op_str.split(", ")[-1]
            return (int(last, 0) + 1) * scale if re.fullmatch(r"0x[0-9a-f]+|\d+", last) else None
    return None


def rodata_constant(base: BaseElf, obj: Path, code: bytes, r: mc.Reloc, P: int, ver: str):
    """A constant the compiler left in the object's plain read-only data (a
    section that is allocated and nothing else: not writable, not merged, not
    strings; LLVM 3.7.1 has no .rodata.cst32, so a 32-byte vector constant
    lies there, among whatever the units put before and after it), read by an
    instruction of a claimed function through a PC-relative `<section> +
    addend` relocation at the base's address `P`. None when `r` is not such a
    read (a `lea`, a named object, a merged or writable section, bytes that
    hold a relocation), which leaves it to resolve_symbol_address. Else the
    address S to resolve the section's symbol to, or a string naming why the
    row fails. Nothing is trusted and nothing is read as a string: the
    constant is the bytes the instruction itself reads, as many as its
    operand is wide (32 for a ymm load, 16 for an xmm one, 4 or 8 for a
    scalar), at the offset the field's addend and the instruction's end give;
    the base's constant is where the base's own instruction at this site
    points, inside the game's rodata (config/modules.<slug>.txt); and the two
    must be equal byte for byte, as a merged constant-pool entry is proven
    (round 157A).
    A constant-pool entry of a merged section (.rodata.cst4/8/16, either
    line, the library's every constant) is read the same way, at the full
    width of the operand: placed by its run to the first NUL (as
    resolve_symbol_address does for a string) a sign mask whose last lane is
    0 against the base's -0.0 compared one lane and read as equal (round
    356D: 0x523b0's family). The base's constant must then lie in a loaded
    segment that is not writable (the library's pools share the text
    segment)."""
    if r.type != R_X86_64_PC32 or r.sym_size != 0 or not r.symbol.startswith(".") \
            or not isinstance(r.sym_section, int) or r.sym_section <= 0:
        return None
    import game_module as gm
    view = mc.object_view(obj)
    if r.sym_section not in view.sections:
        return None
    data, flags, _size = view.sections[r.sym_section]
    merged = flags & 0x37 == 0x12   # SHF_ALLOC and SHF_MERGE, not STRINGS: a constant pool
    if not merged and (flags & 0x37 != 0x2 or obj != gm.module_object(ver)):
        return None     # plain .rodata: the game module's only (LLVM 3.3 merges every library constant)
    acc = rip_access(code, r.offset)
    if acc is None and not merged:
        acc = rodata_table_access(view, code, r)
    if acc is None:
        return None
    tail, width, mnemonic = acc
    start = r.sym_value + r.addend + tail
    where = f"constant of {r.symbol}+{start:#x} ({width} bytes, read by {mnemonic})"
    if start < 0 or start + width > len(data):
        return f"{where}: outside the section's {len(data)} bytes"
    if any(start < off + mc.RELOC_WIDTH.get(ty, 4) and off < start + width
           for off, ty, _si, _a in view.relocs.get(r.sym_section, [])):
        return None
    try:
        T = struct.unpack("<i", base.read(P, 4))[0] + P + tail
    except Exception:  # noqa: BLE001
        return f"{where}: the base's field at 0x{P:x} cannot be read"
    if merged:
        seg = base.segment_of(T)
        if seg is None or seg["flags"] & 2 or T + width > seg["vaddr"] + seg["filesz"]:
            return f"{where}: the base's instruction reads 0x{T & 0xFFFFFFFFFFFFFFFF:x}, not inside read-only data"
    elif not any(lo <= T and T + width <= hi for lo, hi in game_rodata(ver)):
        return f"{where}: the base's instruction reads 0x{T & 0xFFFFFFFFFFFFFFFF:x}, not inside the game's rodata"
    want = bytes(data[start:start + width])
    try:
        have = base.read(T, width)
    except Exception:  # noqa: BLE001
        return f"{where}: the base's 0x{T:x} cannot be read"
    if have != want:
        return f"{where}: the object holds {want.hex()}, the base's instruction reads {have.hex()} at 0x{T:x}"
    return T - start + r.sym_value


GUARD_CALLS = ("__cxa_guard_acquire", "__cxa_guard_release", "__cxa_guard_abort")
GUARD_LEA_WINDOW = 32    # instructions from the `lea rdi` of a guard to its call: the scheduler raises the
                         # release's over the initialiser's stores (11 at 0xf68efa, 16 at 0x13e8f10)
_GUARDS: dict[str, tuple[int, str]] = {}    # guard symbol -> (address, the first site that placed it)
_GUARD_AT: dict[int, str] = {}              # address -> guard symbol


def guard_reads(code: bytes, relocs: list[mc.Reloc]) -> set[str]:
    """The guards of function-local statics (`_ZGVZ...`) a function tests: the
    symbols it reads one byte of through a RIP-relative operand (`cmp byte
    ptr [rip + guard], 0`, or the byte loaded and tested), the check of the
    guard's first byte the Itanium ABI (3.3.2) gives every such static."""
    out = set()
    for r in relocs:
        if r.symbol.startswith("_ZGVZ") and r.type == R_X86_64_PC32:
            acc = rip_access(code, r.offset)
            if acc is not None and acc[1] == 1 and acc[2] in ("cmp", "mov", "movzx"):
                out.add(r.symbol)
    return out


def split_static(obj: Path, static: str) -> tuple[None, None, int] | None:
    """A function-local static the link stage split (GlobalOpt's SRA:
    `<static>.<i>...`, match_check.SPLIT_PIECE), as object_symbol gives a
    whole one: no section or value of its own, and the bytes its pieces hold
    together (the padding and the fields nothing reads are not among them).
    None where the object defines no piece. Each reference to a piece is
    proven at its own address by match_check.split_statics."""
    sizes = [s["st_size"] for s in mc.object_view(obj).syms
             if s["st_shndx"] not in ("SHN_UNDEF", "SHN_ABS") and (m := mc.SPLIT_PIECE.match(s.name))
             and m.group(1) == static]
    return (None, None, sum(sizes)) if sizes else None


GUARD_KEPT = {"rbx": ("rbx", "ebx", "bx", "bl", "bh"), "r12": ("r12", "r12d", "r12w", "r12b"),
              "r13": ("r13", "r13d", "r13w", "r13b"), "r14": ("r14", "r14d", "r14w", "r14b"),
              "r15": ("r15", "r15d", "r15w", "r15b")}
_READS_FIRST = ("cmp", "test", "push", "call", "jmp", "bt")   # the first operand is read, not written


def hoisted_guard(base: BaseElf, code: bytes, offset: int, P: int, S: int, stubs: set) -> str | None:
    """A guard's address kept in a register across a loop (docs/DECISIONS-2.md
    D145): `lea <reg>, [rip + guard]` with a register calls preserve, and
    `mov rdi, <reg>` before each guard call. None when the base's function
    proves it, else why not. Proven on the base's own bytes: the instruction
    at the site is that lea, ours and the base's alike; the stretch the
    register holds the address in runs from the lea to the next instruction,
    in address order, that writes the register (in any width) otherwise;
    no jump of the function enters that stretch from outside it, and the
    function's only indirect jumps are tail calls (the epilogue's pop of the
    register stands in the straight run before each); and inside it at least one
    `mov rdi, <reg>` stands in a straight run (static_guard's own: no jump,
    rdi unwritten) before a call of a guard routine."""
    import bisect
    import struct as _st
    if offset < 3 or S is None:
        return "no instruction before the field"
    theirs = base.read(P - 3, 7)
    if code[offset - 3:offset] != theirs[:3]:
        return "the instruction differs from the base's"
    head = mc.disasm(theirs, P - 3)
    if not head or head[0].mnemonic != "lea" or head[0].size != 7:
        return "not a lea"
    reg = head[0].op_str.split(",")[0].strip()
    if reg not in GUARD_KEPT or "rip" not in head[0].op_str:
        return f"`lea {reg}`: not a register a call preserves"
    names = GUARD_KEPT[reg]
    starts = [a for a, _s, _n in base.functions]
    i = bisect.bisect_right(starts, P) - 1
    if i < 0:
        return "no function holds the site"
    fa, fs, _fn = base.functions[i]
    if not fa <= P < fa + fs:
        return "no function holds the site"
    body = mc.disasm(base.read(fa, fs), fa)
    if not body or body[-1].address + body[-1].size != fa + fs:
        return "the base's function does not disassemble to its end"
    # the stretch the register holds the address in: from the lea to the next
    # instruction, in address order, that writes the register otherwise
    lo, hi = P - 3, fa + fs

    def writes(ins) -> bool:
        ops = [o.strip() for o in ins.op_str.split(",")]
        if ins.mnemonic.startswith(("xchg", "xadd", "cmpxchg")) and any(o in names for o in ops):
            return True
        if ops[0] not in names or ins.mnemonic in _READS_FIRST:
            return False
        return not (ins.mnemonic == "lea" and ops[0] == reg and ins.size == 7 and "rip" in ins.op_str
                    and _st.unpack_from("<i", bytes(ins.bytes), 3)[0] + ins.address + 7 == S)

    for ins in body:
        if ins.address > lo and writes(ins):
            hi = ins.address
            break
    handed = False
    for k, ins in enumerate(body):
        inside = lo < ins.address < hi
        if ins.mnemonic == "jmp" or (ins.mnemonic.startswith("j") and ins.mnemonic != "jmp"):
            if not ins.op_str.startswith("0x"):
                # a tail call: the epilogue has popped the register in the straight run before it
                run = []
                for prev in reversed(body[:k]):
                    if prev.mnemonic in ("ret", "call") or prev.mnemonic.startswith("j"):
                        break
                    run.append(prev)
                if not any(q.mnemonic == "pop" and q.op_str.strip() == reg for q in run):
                    return f"an indirect jump at 0x{ins.address:x} that is not a tail call"
                continue
            t = int(ins.op_str, 16)
            if lo < t < hi and not lo <= ins.address < hi:
                return f"the stretch 0x{lo:x} to 0x{hi:x} is entered from 0x{ins.address:x}"
        if inside and ins.mnemonic == "mov" and [o.strip() for o in ins.op_str.split(",")] == ["rdi", reg]:
            for nxt in body[k + 1:k + 1 + GUARD_LEA_WINDOW]:
                if nxt.mnemonic in ("call", "jmp"):
                    t = int(nxt.op_str, 16) if nxt.op_str.startswith("0x") else None
                    handed = handed or t in stubs
                    break
                if nxt.mnemonic == "ret" or nxt.mnemonic.startswith("j") \
                        or nxt.op_str.split(",")[0] in ("rdi", "edi", "di", "dil"):
                    break
    if not handed:
        return f"no `mov rdi, {reg}` before a call of a guard routine"
    return None


def static_guard(base: BaseElf, obj: Path, code: bytes, r: mc.Reloc, P: int, hint: int | None,
                 tested: set[str], ver: str):
    """The guard variable of a function-local static of the game module
    (`_ZGVZ<function>E<object>`, docs/DECISIONS.md D17's addendum): the
    address to resolve it to, or a string naming why the row fails; None for
    any other symbol or object. The guard has no name the source can write
    and no row: its address is derived every run from the base's own
    reference at the site (as a jump table's, D73), since the module's .bss
    order is the module's, not the unit's the base was linked from (the old
    rule, the object's address plus the distance in the object file, holds
    for the library line's per-unit objects and stays for them). Nothing is
    trusted: the function must test the guard (guard_reads: a one-byte read
    of it); a reference that only takes its address must be `lea rdi` with
    a call of __cxa_guard_acquire, _release or _abort the base's next call
    after it, rdi unwritten between, or the address kept in a preserved
    register for such calls (hoisted_guard, D145); the
    address must lie in the game's .bss (config/modules.<slug>.txt), in the
    zero-initialised tail of a loaded segment; every reference to one guard, in every
    claimed function, must give one address, and no two guards the same;
    build_image then refuses a guard whose eight bytes overlap its own
    static, a claimed data object, a header static's row or another guard."""
    if not r.symbol.startswith("_ZGVZ") or r.type != R_X86_64_PC32:
        return None
    import game_module as gm
    if obj != gm.module_object(ver):
        return None
    where = f"guard {r.symbol}"
    if hint is None:
        return f"{where}: the base's field at 0x{P:x} cannot be read"
    if r.symbol not in tested:
        return f"{where}: the function never tests it (no one-byte read of the guard)"
    if rip_access(code, r.offset) is None:
        # the address taken: lea rdi, [rip + guard], then the base's next call
        # or jump (rdi not written between: the scheduler may put a few
        # instructions of the initialiser there) is to a guard routine
        stubs = {base.plt_stubs().get(n) for n in GUARD_CALLS} - {None}
        target = None
        try:
            for ins in mc.disasm(base.read(P + 4, 256), P + 4)[:GUARD_LEA_WINDOW]:
                if ins.mnemonic in ("call", "jmp"):
                    target = int(ins.op_str, 16) if ins.op_str.startswith("0x") else None
                    break
                if ins.mnemonic == "ret" or ins.mnemonic.startswith("j") \
                        or ins.op_str.split(",")[0] in ("rdi", "edi", "di", "dil"):
                    break
        except Exception:  # noqa: BLE001
            target = None
        if code[r.offset - 3:r.offset] != b"\x48\x8d\x3d" or target not in stubs:
            why = hoisted_guard(base, code, r.offset, P, hint, stubs)
            if why:
                return (f"{where}: its address is taken at 0x{P:x} by something other than `lea rdi` before a call "
                        f"of " + ", ".join(GUARD_CALLS) + f" ({why})")
    S = hint
    lo_bss = [(sg["vaddr"] + sg["filesz"], sg["vaddr"] + sg["memsz"]) for sg in base.loaded_segments()]
    if not any(lo <= S and S + 8 <= hi for lo, hi in lo_bss) \
            or not any(lo <= S and S + 8 <= hi for lo, hi in game_bss(ver)):
        return f"{where}: the base's reference at 0x{P:x} points at 0x{S:x}, not in the game's .bss"
    have = _GUARDS.get(r.symbol)
    if have is not None and have[0] != S:
        return (f"{where}: the base's reference at 0x{P:x} points at 0x{S:x}, the one at {have[1]} at 0x{have[0]:x}: "
                "one guard has one address")
    other = _GUARD_AT.get(S)
    if other is not None and other != r.symbol:
        return f"{where}: the base's reference at 0x{P:x} points at 0x{S:x}, which is the guard {other}"
    _GUARDS.setdefault(r.symbol, (S, f"0x{P:x}"))
    _GUARD_AT[S] = r.symbol
    return S


def resolve_symbol_address(base: BaseElf, obj: Path, r: mc.Reloc,
                           hint: int | None = None) -> tuple[int | None, str]:
    """The address S the base gives the relocation's symbol, or (None, why).
    `hint` is the S the base's own field at this site encodes: a literal or
    constant-pool entry whose bytes occur more than once (a float constant
    such as pi sits in hundreds of pools) is placed where the base points,
    provided the bytes there are the entry's."""
    try:
        s = base.address_of(r.symbol, hint)
    except ValueError as e:   # a vtable whose evidence fails (a D14 row, an instantiation's slot-0 row)
        return None, str(e)
    if s is not None:
        return s, ""
    # a function in its own section (-ffunction-sections, docs/DECISIONS.md
    # D39): the assembler rewrites a reference to the unit's own local function
    # as its section plus an offset, and the section carries the function's
    # name; the function is where its claimed row puts it, or, unclaimed (a
    # callback the linker folded, D15), where the base's own field points when
    # its code sits there
    if r.symbol.startswith(".text.") and r.sym_size == 0:
        name = r.symbol[len(".text."):]
        s = base.address_of(name)
        if s is None:
            s = _ROW_BY_SYMBOL.get((obj, name))
        if s is not None:
            return s, ""
        if hint is not None and _function_at_hint(base, obj, name, hint):
            return hint, ""
        return None, f"{r.symbol}: the unit's own function {name} is not claimed and its code is not at the base's field"
    if r.symbol.startswith("_ZGVZ"):
        # the guard of a function-local static (docs/DECISIONS.md D17): the
        # compiler lays the guard out beside the object in the unit's .bss and
        # the linker keeps the unit's layout, so the guard sits at the object's
        # address plus their distance in the object file; the gate checks every
        # reference against the base's field as for any symbol
        static = "_ZZ" + r.symbol[len("_ZGVZ"):]
        s = base.address_of(static)
        here = mc.object_symbol(obj, static)
        if s is not None and here is not None and here[0] == r.sym_section:
            return s + (r.sym_value - here[1]), ""
        return None, f"{r.symbol}: the guard of a function-local static the base does not place ({static})"
    # a function the object defines under a name no row carries (a finish or
    # cleanup callback the linker folded onto a constructor's body, whose row
    # names the constructor: docs/DECISIONS.md D15's round 57 addendum): placed
    # where the base's own field points when the function's code sits there,
    # instruction by instruction with its relocations masked and their targets
    # checked, as the gate compares a claimed row (match_check.compare); a raw
    # byte search cannot find it when the code holds an unrelocated field (a
    # vtable load, 0x87950's and 0x85d80's initializers)
    # a function whose name the compiler gave (an array-destroy helper, the
    # module's spelling of it renamed by the link): where the row its proven
    # alias belongs to puts it (match_check.compiler_local_aliases); unclaimed,
    # by its code at the base's field as below
    if (obj, r.symbol) in _ROW_BY_SYMBOL and mc.is_compiler_local(r.symbol):
        return _ROW_BY_SYMBOL[(obj, r.symbol)], ""
    if hint is not None and not r.symbol.startswith(".") and _function_at_hint(base, obj, r.symbol, hint):
        return hint, ""
    # the same for a function ANOTHER claimed unit defines out of line under a
    # name no row carries (hknpWorldCinfo's finish constructor, defined in the
    # destructor's unit with an empty body and called from four other units:
    # the linker folded it onto the shared empty body 0x3b640, whose row keeps
    # its own name): placed where the base's field points when that unit's
    # code for it sits there, compared the same way (round 78A's harvest)
    if hint is not None and not r.symbol.startswith("."):
        for other in _objects_defining(r.symbol):
            if other != obj and _function_at_hint(base, other, r.symbol, hint):
                return hint, ""
    # a symbol the object itself defines in a data section: a string literal
    # or a local constant; find its bytes in the base
    if isinstance(r.sym_section, int) and r.sym_section > 0:
        try:
            if r.sym_size == 0 and r.symbol.startswith("."):
                filled = _relocated_data(base, obj, r, hint)
                if filled is not None:
                    (blob, why), off = filled
                    if blob is None:
                        return None, why
                    if hint is not None and bytes_at(base, hint + off, blob):
                        return hint, ""
                    hits = base.find_bytes(blob)
                    if len(hits) == 1:
                        return hits[0] - off, ""
                    return None, f"{r.symbol}: the relocated table ({len(blob)} bytes) occurs {len(hits)} times in the base"
            if r.sym_size == 0 and r.addend >= 0 and r.symbol.startswith("."):
                blob = mc.object_bytes_of(obj, r.sym_section, r.sym_value + r.addend, 0)
                # the base's own field is tried first: when the entry's bytes
                # sit where it points, that is the placement (the scan of every
                # loaded segment below is the same answer and cost the gate
                # minutes per short constant)
                if hint is not None and bytes_at(base, hint + r.addend, blob):
                    return hint, ""
                hits = base.find_bytes(blob)
                if len(hits) == 1:
                    return hits[0] - r.addend, ""
                if len(hits) > 1 and hint is not None and (hint + r.addend) in hits:
                    return hint, ""
                return None, (f"literal {blob[:24]!r} of {r.symbol} occurs {len(hits)} times in the base"
                              if hits else f"literal {blob[:24]!r} of {r.symbol} not found in the base")
            blob = mc.object_bytes_of(obj, r.sym_section, r.sym_value, r.sym_size)
            if blob:
                if hint is not None and bytes_at(base, hint, blob):
                    return hint, ""
                # a constant-pool entry (.LCPI*) of a merged constant section
                # (.rodata.cst4/8/16): the run to the next NUL above reads on
                # into the next constants of the whole module's pool; the one
                # entry where the base's field points is the placement (round
                # 157A: 0.02f of FUN_008b0a30)
                v = mc.object_view(obj)
                ent = v.entsizes.get(r.sym_section, 0)
                if (hint is not None and r.sym_size == 0 and ent and len(blob) > ent
                        and v.sections[r.sym_section][1] & 0x30 == 0x10
                        and bytes_at(base, hint, blob[:ent])):
                    return hint, ""
                hits = base.find_bytes(blob)
                if len(hits) == 1:
                    return hits[0], ""
                if len(hits) > 1 and hint is not None and hint in hits:
                    return hint, ""
                return None, f"bytes of {r.symbol} occur {len(hits)} times in the base"
        except Exception as e:  # noqa: BLE001
            return None, f"{r.symbol}: {e}"
    if r.symbol.startswith("_ZTV"):
        return None, (f"{r.symbol}: the executable does not name this vtable (config/vtables.<slug>.txt, "
                      "tools/vtable_names.py); a class named from other evidence needs a ruling (docs/DECISIONS.md D12)")
    return None, (f"{r.symbol}: no address in the base (name it D_<hex> or FUN_<hex>, or add it to the function "
                  "table; a file-local object is named D_<hex> too, docs/DECISIONS.md D17)")


def base_dynamic_relocs(base: BaseElf) -> dict[int, tuple[int, str, int]]:
    """slot address -> (type, symbol name, addend) for every dynamic relocation
    of the base (RELATIVE slots hold the target address in the file; a
    R_X86_64_64 against an import holds 0)."""
    if gate_pool.parallel() and getattr(base, "_dyn_by_slot", None) is not None:
        return base._dyn_by_slot        # read, never changed, by its callers
    syms, rels = base._dynamic()
    base._dyn_by_slot = {r_off: (r_type, syms[r_sym][0] if r_sym < len(syms) else "", r_add)
                         for r_off, r_type, r_sym, r_add in rels}
    return base._dyn_by_slot


def apply_relocs(base: BaseElf, obj: Path, code: bytes, relocs: list[mc.Reloc], addr: int,
                 in_data: bool = False, own: str | None = None, ver: str | None = None,
                 tables: list | None = None) -> tuple[bytearray, list[str]]:
    """The code or data object's bytes with every relocation resolved at
    `addr`. For a function, `own` is its symbol in the object: a `lea` of its
    own jump table (jump_table) resolves to the base's table, proven entry by
    entry, and (address, bytes) is appended to `tables` for build_image."""
    if not in_data:
        # the linker's GD-to-IE relaxation of every thread-local access (D23)
        code, relocs = mc.relax_tls_gd(code, relocs)
    out = bytearray(code)
    errors = []
    dyn = base_dynamic_relocs(base) if in_data else {}
    tested = set() if in_data else guard_reads(code, relocs)
    # where each of the function's tables begins: every offset of a section
    # the function reaches PC-relatively (a table's `lea` field is the last
    # of its instruction, so the offset is the addend plus the field's width)
    starts: dict[int, set[int]] = {}
    for r in relocs:
        if r.type == R_X86_64_PC32 and isinstance(r.sym_section, int) and r.sym_section > 0:
            starts.setdefault(r.sym_section, set()).add(r.sym_value + r.addend + r.width)
    for r in relocs:
        P = addr + r.offset
        if r.type == mc.R_X86_64_GOTTPOFF:
            slot = base.tls_got_slot(r.symbol)
            if slot is None:
                errors.append(f"+0x{r.offset:x} {r.symbol}: no single GOT slot of the base holds its thread-pointer offset")
                continue
            struct.pack_into("<i", out, r.offset, slot + r.addend - P)
            continue
        if in_data and r.type == R_X86_64_64:
            # a pointer field: the file holds the target address and the loader
            # adds the load base (RELATIVE), or holds 0 for an import's address
            # (R_X86_64_64 against the import); the base must have that
            # relocation at this slot, or the layout is wrong
            d = dyn.get(P)
            if d is None:
                errors.append(f"+0x{r.offset:x} {r.symbol}: pointer slot 0x{P:x} has no dynamic relocation in the base")
                continue
            S, why = resolve_symbol_address(base, obj, r, d[2] - r.addend if d[0] == 8 else None)
            if S is None and d[0] == R_X86_64_64:
                struct.pack_into("<Q", out, r.offset, 0)   # an import's address: filled by the loader
                continue
            if S is None:
                errors.append(f"+0x{r.offset:x} {why}")
                continue
            if d[0] == 8 and d[2] != S + r.addend:  # RELATIVE: addend is the target
                errors.append(f"+0x{r.offset:x} {r.symbol}: base relocates slot 0x{P:x} to 0x{d[2]:x}, source to 0x{S + r.addend:x}")
                continue
            struct.pack_into("<Q", out, r.offset, (S + r.addend) & 0xFFFFFFFFFFFFFFFF)
            continue
        if r.type in (R_X86_64_GOTPCREL, R_X86_64_GOTPCRELX, R_X86_64_REX_GOTPCRELX):
            slot = base.got_slots().get(BaseElf.base_identifier(r.symbol))
            if slot is not None:
                struct.pack_into("<i", out, r.offset, slot + r.addend - P)
                continue
            # The base has GOT slots for imports only: a GOT load of a symbol
            # the executable defines was relaxed by the linker to lea
            # (docs/DECISIONS.md D10), so do the same; a load the code folds
            # into an add cannot be relaxed, and the linker kept its slot (a
            # RELATIVE relocation among the import slots, D10's addendum).
            if not mc.relaxable_got_load(code, r):
                slot = base.relative_got_slots().get(BaseElf.base_identifier(r.symbol))
                if slot is not None:
                    struct.pack_into("<i", out, r.offset, slot + r.addend - P)
                    continue
                errors.append(f"+0x{r.offset:x} {r.symbol}: no GOT slot in the base and not a relaxable load")
                continue
            try:
                hint = struct.unpack("<i", base.read(P, 4))[0] + P - r.addend
            except ValueError:
                hint = None
            S, why = resolve_symbol_address(base, obj, r, hint)
            if S is None:
                errors.append(f"+0x{r.offset:x} {why}")
                continue
            out[r.offset - 2] = 0x8D
            struct.pack_into("<i", out, r.offset, S + r.addend - P)
            continue
        hint = None
        if r.type in (R_X86_64_PC32, R_X86_64_PLT32) and r.offset + 4 <= len(code):
            try:  # where the base's own displacement at this site points
                hint = struct.unpack("<i", base.read(P, 4))[0] + P - r.addend
            except ValueError:
                hint = None
        if own is not None and tables is not None:
            jt = jump_table(base, obj, r, own, addr, len(code), hint, ver, starts.get(r.sym_section))
            if isinstance(jt, str):
                errors.append(f"+0x{r.offset:x} {jt}")
                continue
            if jt is not None:
                tables.append(jt)
                struct.pack_into("<i", out, r.offset, hint + r.addend - P)
                continue
        const = rodata_constant(base, obj, code, r, P, ver) if ver is not None and not in_data else None
        if const is None and ver is not None and not in_data:
            const = static_guard(base, obj, code, r, P, hint, tested, ver)
        if isinstance(const, str):
            errors.append(f"+0x{r.offset:x} {const}")
            continue
        if const is not None:
            S, why = const, ""
        else:
            S, why = resolve_symbol_address(base, obj, r, hint)
        if S is None:
            errors.append(f"+0x{r.offset:x} {why}")
            continue
        try:
            if r.type in (R_X86_64_PC32, R_X86_64_PLT32):
                struct.pack_into("<i", out, r.offset, S + r.addend - P)
            elif r.type == R_X86_64_32S:
                struct.pack_into("<i", out, r.offset, S + r.addend)
            elif r.type == R_X86_64_32:
                struct.pack_into("<I", out, r.offset, (S + r.addend) & 0xFFFFFFFF)
            elif r.type == R_X86_64_64:
                struct.pack_into("<Q", out, r.offset, (S + r.addend) & 0xFFFFFFFFFFFFFFFF)
            else:
                errors.append(f"+0x{r.offset:x} {r.symbol}: relocation type {r.type} not handled")
        except struct.error:
            errors.append(f"+0x{r.offset:x} {r.symbol}: target 0x{S:x} out of range")
    return out, errors


SEGMENT_NAMES = {5: ".text", 4: ".relro", 6: ".data"}   # by p_flags of the loaded segments


def _differing_offsets(img: bytearray, orig: bytes, chunk: int = 1 << 16):
    """Every offset at which `img` and `orig` (of one length) differ, in
    order: every byte is compared, a chunk at a time, and only a chunk that
    differs is walked byte by byte."""
    n = len(img)
    view = memoryview(img)
    for lo in range(0, n, chunk):
        hi = min(lo + chunk, n)
        if view[lo:hi] == orig[lo:hi]:
            continue
        for i in range(lo, hi):
            if img[i] != orig[i]:
                yield i


def _local_proof(base: BaseElf, rows: list[str]) -> tuple[dict[str, str], list[str]]:
    """module_boundary.local_proof, through the gate's cache when it is on:
    a function of the base's bytes, its function table and the rows."""
    from module_boundary import local_proof
    from base_elf import _MISS, base_digest, gate_cache_get, gate_cache_key, gate_cache_on, gate_cache_put
    if not gate_cache_on():
        return local_proof(base, rows)
    ck = gate_cache_key("local", (base_digest(base), tuple(base.functions), tuple(rows)))
    v = gate_cache_get("local", ck)
    if v is not _MISS:
        return v
    v = local_proof(base, rows)
    gate_cache_put("local", ck, v)
    return v


def _once_proof(base: BaseElf, rows: dict[str, tuple[str, str]]) -> tuple[dict[str, str], list[str]]:
    """module_boundary.once_proof, through the gate's cache as _local_proof."""
    from module_boundary import once_proof
    from base_elf import _MISS, base_digest, gate_cache_get, gate_cache_key, gate_cache_on, gate_cache_put
    if not gate_cache_on():
        return once_proof(base, rows)
    ck = gate_cache_key("once", (base_digest(base), tuple(base.functions), tuple(sorted(rows.items()))))
    v = gate_cache_get("once", ck)
    if v is not _MISS:
        return v
    v = once_proof(base, rows)
    gate_cache_put("once", ck, v)
    return v


def _lay_units(units: list, base: BaseElf, ver: str, compiled, seg_for, report: dict, jump_tables: list) -> None:
    """build_image's functions phase for `units` ([(tu, [(function, symbol)])]):
    every claimed function's relocations resolved, its bytes laid in its
    segment (`seg_for`), its claim, its report and its jump tables entered."""
    for tu, pairs in units:
        obj = compiled(tu)
        if obj is None:
            for fn, _ in pairs:
                report["errors"][fn] = f"{tu} failed to compile"
            continue
        objfuncs = mc.tu_functions(tu, obj, ver)
        for fn, sym in pairs:
            if fn not in base.func_by_name:
                report["errors"][fn] = "not in the function table"
                continue
            sym = mc.resolve_symbol(objfuncs, fn, sym) or sym
            if sym not in objfuncs:
                report["errors"][fn] = f"{tu} does not define {sym}{mc.renamed_note(tu, sym, ver)}"
                continue
            addr, size = base.func_by_name[fn]
            _ROW_BY_SYMBOL[(obj, mc.module_symbol(tu, sym, obj, ver))] = addr
            code, relocs = objfuncs[sym]
            tabs: list[tuple[int, bytes]] = []
            resolved, errs = apply_relocs(base, obj, code, relocs, addr,
                                          own=mc.module_symbol(tu, sym, obj, ver), ver=ver, tables=tabs)
            for T, blob in dict(tabs).items():
                jump_tables.append((T, blob, fn))
            if errs:
                report["errors"][fn] = "; ".join(errs)
            if len(resolved) != size:
                report["errors"][fn] = (report["errors"].get(fn, "") +
                                        f"; size {len(resolved)} differs from the base's {size}").lstrip("; ")
            sg = seg_for(addr)
            off = addr - sg["vaddr"]
            n = min(len(resolved), size)
            sg["image"][off:off + n] = resolved[:n]
            sg["from_source"] += n
            sg["claims"].append((addr, addr + size, fn))
            report["functions"][fn] = {"tu": tu, "symbol": sym, "addr": addr, "size": size,
                                       "relocs": len(relocs), "resolved": not errs, "segment": sg["name"]}


class _Rows:
    """_ROW_BY_SYMBOL in a worker: the rows as they were at the fork, those the
    unit lays itself over them, and what the unit read of the former."""

    def __init__(self, given: dict):
        self.given, self.own, self.read = given, {}, {}

    def get(self, k):
        if k in self.own:
            return self.own[k]
        v = self.read[k] = self.given.get(k)
        return v

    def __contains__(self, k):
        return self.get(k) is not None

    __getitem__ = get

    def __setitem__(self, k, v):
        self.own[k] = v


class _Laid(list):
    """A segment's image in a worker: the (offset, bytes) written, in order."""

    def __setitem__(self, at: slice, data):
        self.append((at.start, bytes(data)))


def _lay_parallel(units: list, base: BaseElf, ver: str, compiled, segs: list, report: dict,
                  jump_tables: list) -> None:
    """_lay_units over every core (tools/gate_pool.py): each unit runs in a
    worker against the state of the fork, and its writes are entered here in
    the serial order. What a unit reads that an earlier unit writes is a row's
    address by its module symbol (_ROW_BY_SYMBOL), a guard's address (_GUARDS,
    _GUARD_AT) and an instantiation's vtable (BaseElf.unit_stale); nothing
    reads the images or the claims. A unit whose reads the units before it
    have changed, and any unit with an error, is laid here by the serial code."""
    global _ROW_BY_SYMBOL
    rows = _ROW_BY_SYMBOL

    def seg_among(sgs: list):
        return lambda va: next((sg for sg in sgs if sg["vaddr"] <= va < sg["vaddr"] + sg["memsz"]), None)

    def one(unit):
        global _ROW_BY_SYMBOL
        _ROW_BY_SYMBOL = _Rows(rows)
        _GUARDS.clear()
        _GUARD_AT.clear()
        base.begin_unit()
        began = time.monotonic()
        sgs = [{**sg, "image": _Laid(), "from_source": 0, "claims": []} for sg in segs]
        rep, tabs = {"functions": {}, "errors": {}}, []
        _lay_units([unit], base, ver, compiled, seg_among(sgs), rep, tabs)
        return {"segs": [(sg["image"], sg["from_source"], sg["claims"]) for sg in sgs], "report": rep, "tables": tabs,
                "rows": (_ROW_BY_SYMBOL.read, _ROW_BY_SYMBOL.own), "guards": dict(_GUARDS), "vtables": base.unit_state(),
                "seconds": time.monotonic() - began}

    def stale(v: dict) -> bool:
        return (bool(v["report"]["errors"]) or base.unit_stale(v["vtables"])
                or any(rows.get(k) != a for k, a in v["rows"][0].items())
                or any(_GUARDS.get(g, (S,))[0] != S or _GUARD_AT.get(S, g) != g for g, (S, _site) in v["guards"].items()))

    spent: list[tuple[float, str]] = []
    again: list[tuple[float, str]] = []
    for answer, unit in zip(gate_pool.ordered_map(one, units), units):
        v = answer.value
        spent.append((v["seconds"], unit[0]))
        if stale(v):
            began = time.monotonic()
            _lay_units([unit], base, ver, compiled, seg_among(segs), report, jump_tables)
            again.append((time.monotonic() - began, unit[0]))
            continue
        answer.accept()
        for sg, (laid, n, claims) in zip(segs, v["segs"]):
            for off, blob in laid:
                sg["image"][off:off + len(blob)] = blob
            sg["from_source"] += n
            sg["claims"].extend(claims)
        report["functions"].update(v["report"]["functions"])
        jump_tables.extend(v["tables"])
        rows.update(v["rows"][1])
        for g, (S, site) in v["guards"].items():
            _GUARDS.setdefault(g, (S, site))
            _GUARD_AT[S] = g
        base.vtables.update(v["vtables"][0])
    print(f"gate: layout functions: {len(units)} units, {sum(s for s, _ in spent):.0f} s in the workers, "
          f"{len(again)} laid again here in {sum(s for s, _ in again):.0f} s", file=sys.stderr)
    for title, times in (("slowest in a worker", spent), ("slowest laid again", again)):
        if times:
            print(f"gate: layout functions: {title}: "
                  + ", ".join(f"{tu} {s:.0f} s" for s, tu in sorted(times, reverse=True)[:5]), file=sys.stderr)


def build_image(ver: str, log=print) -> dict:
    base = BaseElf(REPO_ROOT, ver)
    segs = []
    for p in base.loaded_segments():
        name = SEGMENT_NAMES.get(p["flags"], f".seg{p['index']}")
        img = bytearray(base.data[p["offset"]:p["offset"] + p["filesz"]])
        segs.append({"name": name, "vaddr": p["vaddr"], "filesz": p["filesz"], "memsz": p["memsz"],
                     "image": img, "original": bytes(img), "from_source": 0, "owned_nobits": 0,
                     "claims": []})   # (lo, hi, name) of every object laid out

    def seg_for(va: int):
        for sg in segs:
            if sg["vaddr"] <= va < sg["vaddr"] + sg["memsz"]:
                return sg
        return None

    report = {"version": ver, "functions": {}, "data": {}, "errors": {}, "segments": {}}

    # --- functions ------------------------------------------------------------
    by_tu: dict[str, list[tuple[str, str]]] = {}
    for fn, tu, sym in load_matched(ver):
        by_tu.setdefault(tu, []).append((fn, sym))
    objcache: dict[str, Path | None] = {}
    jump_tables: list[tuple[int, bytes, str]] = []   # (address, bytes, function) of each claimed function's own

    def compiled(tu: str) -> Path | None:
        if tu not in objcache:
            try:
                objcache[tu] = mc.compile_tu(tu, ver)
            except subprocess.CalledProcessError:
                objcache[tu] = None
        return objcache[tu]

    # every claimed unit's object first, so a symbol one unit defines and
    # another references resolves whatever the units' order
    # each part is timed, so a slow layout says where its time went
    marks = [("start", time.monotonic())]
    if gate_pool.parallel():
        mc.warm_module(sorted(by_tu), ver)
    _CLAIMED_OBJECTS[:] = list(dict.fromkeys(o for o in (compiled(tu) for tu in sorted(by_tu)) if o is not None))
    _DEFINERS.clear()
    # a row of a compiler-given name (game_module.COMPILER_LOCAL) answers for
    # the module symbol its alias proves (match_check.compiler_local_aliases),
    # before any unit is laid out, so the owner's reference to it resolves
    # through the row whatever the order: a wrong alias puts the owner's field
    # at another address and the segment differs from the base
    marks.append(("objects", time.monotonic()))
    _ROW_BY_SYMBOL.clear()
    _GUARDS.clear()
    _GUARD_AT.clear()
    for tu, pairs in sorted(by_tu.items()):
        obj = compiled(tu)
        for fn, sym in pairs:
            if obj is not None and fn in base.func_by_name and mc.module_symbol(tu, sym, obj, ver) != sym:
                _ROW_BY_SYMBOL[(obj, mc.module_symbol(tu, sym, obj, ver))] = base.func_by_name[fn][0]
    units = sorted(by_tu.items())
    marks.append(("aliases", time.monotonic()))
    if gate_pool.parallel():
        _lay_parallel(units, base, ver, compiled, segs, report, jump_tables)
    else:
        _lay_units(units, base, ver, compiled, seg_for, report, jump_tables)
    marks.append(("functions", time.monotonic()))

    # --- data objects -----------------------------------------------------------
    for dn, tu, sym in load_data_rows(ver):
        try:
            addr = int(dn[2:], 16) if dn.startswith("D_") else None
        except ValueError:
            addr = None
        if addr is None:
            report["errors"][dn] = "a data row is named D_<hex>, its address in the base"
            continue
        obj = compiled(tu)
        if obj is None:
            report["errors"][dn] = f"{tu} failed to compile"
            continue
        objs = tu_data_symbols(tu, obj, ver)
        if sym not in objs:
            cands = [k for k in objs if BaseElf.base_identifier(k) == dn]
            if len(cands) == 1:
                sym = cands[0]
        if sym not in objs:
            report["errors"][dn] = f"{tu} does not define {sym}{mc.renamed_note(tu, sym, ver)}"
            continue
        data, relocs, nobits = objs[sym]
        sg = seg_for(addr)
        if sg is None or addr + len(data) > sg["vaddr"] + sg["memsz"]:
            report["errors"][dn] = f"0x{addr:x}+{len(data)} is not inside one loaded segment"
            continue
        in_file = addr + len(data) <= sg["vaddr"] + sg["filesz"]
        if in_file:
            resolved, errs = apply_relocs(base, obj, data, relocs, addr, in_data=True)
            if errs:
                report["errors"][dn] = "; ".join(errs)
            off = addr - sg["vaddr"]
            sg["image"][off:off + len(resolved)] = resolved
            sg["from_source"] += len(resolved)
        elif addr >= sg["vaddr"] + sg["filesz"]:
            if relocs:
                report["errors"][dn] = "a .bss object cannot carry relocations"
            sg["owned_nobits"] += len(data)
        else:
            report["errors"][dn] = f"0x{addr:x}+{len(data)} straddles the file/NOBITS boundary"
            continue
        sg["claims"].append((addr, addr + len(data), dn))
        report["data"][dn] = {"tu": tu, "symbol": sym, "addr": addr, "size": len(data),
                              "relocs": len(relocs), "nobits": not in_file, "segment": sg["name"]}

    # --- jump tables ------------------------------------------------------------------
    # a claimed function's own jump table (jump_table: its address and every
    # entry proven against the base when the function was laid out): laid at
    # its address like a data object, with no row of its own (it is derived
    # from the function's row every run); a table that overlaps another
    # function's table or any other claimed object fails its function's row
    report["jump_tables"] = {}
    for T, blob, fn in sorted(jump_tables):
        sg = seg_for(T)
        if sg is None or T + len(blob) > sg["vaddr"] + sg["filesz"]:
            report["errors"][fn] = f"jump table 0x{T:x}+{len(blob)} is not inside one loaded segment's file bytes"
            continue
        clash = [c for c in sg["claims"] if c[0] < T + len(blob) and T < c[1]]
        if clash:
            report["errors"][fn] = (report["errors"].get(fn, "") + f"; jump table 0x{T:x}+{len(blob)} overlaps "
                                    + ", ".join(f"{c[2]} (0x{c[0]:x}..0x{c[1]:x})" for c in clash)).lstrip("; ")
            continue
        off = T - sg["vaddr"]
        sg["image"][off:off + len(blob)] = blob
        sg["from_source"] += len(blob)
        sg["claims"].append((T, T + len(blob), f"{fn} jump table"))
        report["jump_tables"][f"0x{T:x}"] = {"function": fn, "size": len(blob), "entries": len(blob) // 4,
                                             "segment": sg["name"]}

    # --- header statics -------------------------------------------------------------
    # every row of config/header_statics.<slug>.txt (a unit's copy of an object
    # its header defines, match_check "header statics"): the unit exists, its
    # module code keeps the copy and proves it (match_check.header_static_aliases),
    # the address is in the NOBITS tail of a loaded segment (the copies are
    # .bss), and no two rows give one address. The address itself is checked by
    # every claimed function that references the copy (the file's initializer
    # stores each one), as any D_<hex> is.
    seen_at: dict[int, str] = {}
    for tu, rows in sorted(mc.load_header_statics(ver).items()):
        obj = compiled(tu) if (REPO_ROOT / tu).exists() else None
        proven: dict[str, str] = {}
        why: dict[str, str] = {}
        if obj is not None and mc.is_module_tu(tu):
            al, why = mc.header_static_aliases(tu, obj, ver)
            proven = {n: c for c, n in al.items()}
        for sym, addr in sorted(rows.items()):
            key = f"header static {tu} {sym}"
            sg = seg_for(addr)
            if obj is None:
                report["errors"][key] = f"{tu} does not exist or failed to compile"
            elif sym not in proven:
                report["errors"][key] = f"the unit's copy is not proven: {why.get(sym, 'the unit does not define it')}"
            elif sg is None or addr < sg["vaddr"] + sg["filesz"]:
                report["errors"][key] = f"0x{addr:x} is not in the NOBITS (.bss) part of a loaded segment"
            elif addr in seen_at:
                report["errors"][key] = f"0x{addr:x} is also the row of {seen_at[addr]}"
            seen_at.setdefault(addr, f"{tu} {sym}")

    # --- guards -----------------------------------------------------------------------
    # every guard of a function-local static the claimed game functions placed
    # (static_guard: derived from the base's own references, one address per
    # guard): its eight bytes may overlap neither its own static, nor a claimed
    # data object, nor a header static's row; two guards are eight bytes apart
    # at least. The bytes are .bss: there is nothing to lay out or compare.
    report["guards"] = {}
    gm_obj = None
    if _GUARDS:
        import game_module as gm
        gm_obj = gm.module_object(ver)
    places = sorted((a, g) for g, (a, _site) in _GUARDS.items())
    for i, (S, g) in enumerate(places):
        key = f"guard {g}"
        report["guards"][g] = S
        why = []
        if i and places[i - 1][0] + 8 > S:
            why.append(f"0x{S:x} overlaps the guard {places[i - 1][1]} at 0x{places[i - 1][0]:x}")
        static = "_ZZ" + g[len("_ZGVZ"):]
        a = base.address_of(static)
        here = mc.object_symbol(gm_obj, static) or split_static(gm_obj, static)
        if a is None or here is None:
            why.append(f"its static {static} has no address in the base (a D_<hex> name, D17) or is not in the module")
        elif a < S + 8 and S < a + max(here[2], 1):
            why.append(f"0x{S:x} lies inside its own static (0x{a:x}, {here[2]} bytes)")
        sg = seg_for(S)
        clash = [c for c in (sg["claims"] if sg else []) if c[0] < S + 8 and S < c[1]]
        if clash:
            why.append(f"0x{S:x} overlaps " + ", ".join(f"{c[2]} (0x{c[0]:x}..0x{c[1]:x})" for c in clash))
        hs = [n for a2, n in seen_at.items() if S <= a2 < S + 8]
        if hs:
            why.append(f"0x{S:x} is the row of the header static {hs[0]}")
        if why:
            report["errors"][key] = "; ".join(why)

    marks.append(("data, tables, statics, guards", time.monotonic()))
    # --- local data -----------------------------------------------------------------
    # every row of config/local_data.<slug>.txt (a variable tools/game_module.py makes
    # local before the pipeline, D74), used by a source yet or not: the base's code
    # must show a variable the optimiser shrank to one bit (module_boundary.local_proof).
    from module_boundary import local_rows
    rows_local = local_rows(ver)
    if rows_local:
        proofs, refusals = _local_proof(base, rows_local)
        for n in sorted(proofs):
            log(f"local data: {proofs[n]}")
        for e in refusals:      # "local data row <symbol> ..."
            report["errors"]["local data row " + e.split()[3].rstrip(":")] = e
    # and every once-stored row (module_boundary.once_proof): a pointer the base
    # stores once with a constant and only tests for null
    from module_boundary import once_rows
    rows_once = once_rows(ver)
    if rows_once:
        proofs, refusals = _once_proof(base, rows_once)
        for n in sorted(proofs):
            log(f"local data: {proofs[n]}")
        for e in refusals:
            report["errors"]["local data row " + e.split()[3].rstrip(":")] = e

    marks.append(("local data", time.monotonic()))
    # --- compare ------------------------------------------------------------------
    import bisect
    fstarts = [a for a, _, _ in base.functions]
    identical = not report["errors"]
    bd = build_dir(REPO_ROOT, ver)
    bd.mkdir(parents=True, exist_ok=True)
    for sg in segs:
        img, orig = sg["image"], sg["original"]
        diffs: dict[str, int] = {}
        gap = 0
        claims = sorted(sg["claims"])
        cstarts = [c[0] for c in claims]
        for i in _differing_offsets(img, orig):
            va = sg["vaddr"] + i
            k = bisect.bisect_right(cstarts, va) - 1
            if k >= 0 and va < claims[k][1]:
                diffs[claims[k][2]] = diffs.get(claims[k][2], 0) + 1
            else:
                k = bisect.bisect_right(fstarts, va) - 1
                if k >= 0 and va < base.functions[k][0] + base.functions[k][1]:
                    diffs[base.functions[k][2]] = diffs.get(base.functions[k][2], 0) + 1
                else:
                    gap += 1
        if diffs or gap:
            identical = False
        (bd / f"{sg['name'].lstrip('.')}.bin").write_bytes(img)
        report["segments"][sg["name"]] = {
            "vaddr": sg["vaddr"], "filesz": sg["filesz"], "memsz": sg["memsz"],
            "from_source": sg["from_source"], "from_base": sg["filesz"] - sg["from_source"],
            "nobits": sg["memsz"] - sg["filesz"], "owned_nobits": sg["owned_nobits"],
            "differing": [{"name": k, "bytes": v} for k, v in sorted(diffs.items())],
            "gap_bytes_differing": gap, "identical": not diffs and not gap}
    report["identical"] = identical
    # compatibility fields for the text segment
    t = report["segments"].get(".text", {})
    report["text_vaddr"] = t.get("vaddr", 0)
    report["text_size"] = t.get("filesz", 0)
    report["differing"] = t.get("differing", [])
    report["gap_bytes_differing"] = t.get("gap_bytes_differing", 0)
    (bd / "layout.json").write_text(json.dumps(report, indent=1))
    marks.append(("compare", time.monotonic()))
    print("gate: layout by part: " + ", ".join(f"{name} {at - before:.0f} s" for (_, before), (name, at) in zip(marks, marks[1:])),
          file=sys.stderr)
    return report


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)
    ver = detect_version(REPO_ROOT)
    r = build_image(ver)
    if not a.quiet:
        print(f"layout ({ver}): {len(r['functions'])} function(s), {len(r['data'])} data object(s) and "
              f"{len(r['jump_tables'])} jump table(s) from source, "
              f"{sum(f['relocs'] for f in list(r['functions'].values()) + list(r['data'].values()))} relocation(s) resolved")
        for fn, why in sorted(r["errors"].items()):
            print(f"  ERROR {fn}: {why}")
        for name, sg in r["segments"].items():
            for d in sg["differing"]:
                print(f"  DIFFERS {name} {d['name']}: {d['bytes']} byte(s)")
            if sg["gap_bytes_differing"]:
                print(f"  DIFFERS {name} outside claimed objects: {sg['gap_bytes_differing']} byte(s)")
            print(f"  {name:<7} {sg['filesz']:>12,} bytes: {sg['from_source']:,} from source, "
                  f"{sg['from_base']:,} from the base"
                  + (f", NOBITS {sg['nobits']:,} ({sg['owned_nobits']:,} owned)" if sg['nobits'] else "")
                  + f": {'identical' if sg['identical'] else 'DIFFERS'}")
        print(f"layout: {'every segment IDENTICAL to the base' if r['identical'] else 'DIFFERS from the base'}")
    return 0 if r["identical"] else 1


if __name__ == "__main__":
    sys.exit(main())
