#!/usr/bin/env python3
"""
gate_pool.py: the match gate's work over every core, with the serial run's answer.

tools/check_elf.py (check_all) and tools/layout_link.py (build_image) walk the
claimed units in one order and compute, for each, an answer that costs time and
depends on almost nothing the units before it did. `ordered_map` computes those
answers in forked processes, each a copy of this one as it stood when the pool
started, and hands them back here in the serial order. The caller applies each
answer to the state the serial run would have there, and an answer that read
anything an earlier unit has changed since is thrown away and computed again
here, by the serial code (the `stale` tests of the two callers). So the order of
every effect is the serial run's.

TLG_GATE_WORKERS is the number of processes (default: every core). With 1 no
process is started and nothing here or guarded by `parallel()` runs: the gate is
the serial code, line for line.

A worker's writes to stdout and stderr are kept per unit and written here when
the unit's turn comes; what it asked of the gate's cache (base_elf.py) is
entered in this process's tables at the same moment. A worker that dies ends the
gate with an exception (BrokenProcessPool), never with a missing answer.
"""
from __future__ import annotations

import gc
import multiprocessing
import os
import sys
from collections import deque
from concurrent.futures import ProcessPoolExecutor
from itertools import islice


def gate_workers() -> int:
    """TLG_GATE_WORKERS, or the number of cores."""
    v = os.environ.get("TLG_GATE_WORKERS", "").strip()
    if v and (not v.isdigit() or int(v) < 1):
        raise SystemExit(f"TLG_GATE_WORKERS={v}: a whole number of processes, 1 or more")
    return int(v) if v else (os.cpu_count() or 1)


def parallel() -> bool:
    """Whether the gate may use more than one process (and the indexes that
    answer a scan's question without the scan)."""
    return gate_workers() > 1


def _memos() -> list[dict]:
    """The memos worth bringing back from a worker: answers that are functions
    of files alone (a unit's aliases, from its IR and the module; the tables a
    unit's compile wrote; a constructor's stores), whoever computes them."""
    import base_elf
    import match_check as mc
    return [mc._ALIASES, mc._HEADER_ALIASES, mc._TABLES_DONE, base_elf._VPTR_STORES]


class Answer:
    """One item's answer: `value`, and what computing it wrote, asked of the
    gate's cache and added to the memos, which `accept` makes this process's
    own."""

    def __init__(self, value, out: bytes, err: bytes, cache: dict, memos: list):
        self.value, self.out, self.err, self.cache, self.memos = value, out, err, cache, memos

    def accept(self):
        from base_elf import gate_cache_absorb
        for memo, new in zip(_memos(), self.memos):
            for k, v in new:
                memo.setdefault(k, v)
        for stream, data in ((sys.stdout, self.out), (sys.stderr, self.err)):
            if data:
                stream.write(data.decode(errors="replace"))
                stream.flush()
        gate_cache_absorb(self.cache)
        return self.value


_FN = None      # the function of the running pool, inherited by its forks (never pickled)


def _chunk(items: list) -> list[Answer]:
    return [_one(x) for x in items]


def _one(item) -> Answer:
    """_FN(item) in a worker, with file descriptors 1 and 2 (a compiler it
    starts writes there too) kept in memory files."""
    from base_elf import gate_cache_delta, gate_cache_mark
    keep = {}
    for stream, fd in ((sys.stdout, 1), (sys.stderr, 2)):
        stream.flush()
        keep[fd] = (os.dup(fd), os.memfd_create(f"gate{fd}"))
        os.dup2(keep[fd][1], fd)
    gate_cache_mark()
    had = [len(m) for m in _memos()]
    said = {}
    try:
        value = _FN(item)
    finally:
        for stream, fd in ((sys.stdout, 1), (sys.stderr, 2)):
            stream.flush()
            old, mem = keep[fd]
            os.dup2(old, fd)
            said[fd] = os.pread(mem, os.fstat(mem).st_size, 0)
            os.close(old)
            os.close(mem)
    memos = [list(islice(m.items(), n, None)) for m, n in zip(_memos(), had)]   # a dict keeps insertion order
    return Answer(value, said[1], said[2], gate_cache_delta(), memos)


def ordered_map(fn, items: list, chunk: int = 8):
    """Yields fn(item)'s Answer for every item, in the items' order. `fn` runs
    in forked processes: it sees this process's state as of this call, and
    what it changes stays there. An exception it raises is raised here, at
    the item's turn."""
    global _FN
    n = min(gate_workers(), max(1, (len(items) + chunk - 1) // chunk))
    sys.stdout.flush()      # or a fork would hold, and write, the same text again
    sys.stderr.flush()
    _FN = fn
    gc.collect()
    gc.freeze()             # the forks' collections leave the shared pages alone
    try:
        with ProcessPoolExecutor(n, mp_context=multiprocessing.get_context("fork")) as pool:
            todo = deque(pool.submit(_chunk, items[i:i + chunk]) for i in range(0, len(items), chunk))
            try:
                while todo:
                    yield from todo.popleft().result()
            except BaseException:
                pool.shutdown(wait=False, cancel_futures=True)
                raise
    finally:
        gc.unfreeze()
        _FN = None
