/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8b70.h"

/* _ZN14Object016b8b70D1Ev, the complete destructor (tlg_game_object016b8b70.h):
 * the object taken out of the table at 0x593b140 under its lock, the last
 * entry moved into its place and given its number; the members'
 * destructors and the base's follow. FUN_00c9bef0, slot 1, is the deleting
 * one. */
// NONMATCHING: the lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax;
// popfq`), as FUN_00c9aac0's (leaf_00c9aac0.cpp); single-unit 2239 bytes against 2063 (the
// array's block at +0x178 a call of FUN_00ebf3f0 there); not compared in a module
Object016b8b70::~Object016b8b70()
{
    D_593b138.lock();
    if (number != 0xffffffff) {
        const u32 last = D_593b13c - 1;
        if (number < last) {
            D_593b140[number] = D_593b140[last];
            D_593b140[last]->number = number;
        }
        D_593b13c = last;
        D_593b140[last] = nullptr;
    }
    D_593b138.unlock();
}
