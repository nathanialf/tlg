/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived names: under the entry's lock, its word at +0x28 cleared, each of
 * its nodes handed to FUN_00c57220 (the index unsigned, made an int by at():
 * `movsxd rbx, ebx`,
 * compared unsigned with the count read again each pass: `cmp ebx, eax;
 * jb`), then its nodes let go and the block
 * given back (the array emptied to no capacity); "ClearEGLog"
 * (leaf_008d7c30.cpp) calls it on every entry of the log */
// NONMATCHING: module only (round 2026S, 3 compiles, 3 minis): single unit 128/155, size equal
// (610 B): every instruction the base's but the callee-saved registers rotated (entry r15 for r13,
// the lock's address r12 for rbx) and the thread variables reached through __tls_get_addr
// (the stand-ins define both D_16dc0a8 and D_16dc088 in the single module; the base's
// `mov rax, fs:[0]; add rax, [rip+...]`); in a mini with leaf_00c57120.cpp the rowed
// FUN_00c57220 does not keep its own form there (84 B against 163) and goes in line here
void FUN_008d9110(Entry008d9110 *entry)
{
    entry->nodes.lock.lock();
    entry->unknown28 = 0;
    for (unsigned i = 0; i < entry->nodes.size(); ++i)
        FUN_00c57220(entry->nodes.at(i).get());
    entry->nodes.clear(0);
    entry->nodes.lock.unlock();
}
