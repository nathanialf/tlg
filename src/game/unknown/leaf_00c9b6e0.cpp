/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016bda38.h"

/* FUN_00c9ac00 (tlg_game_object016b8b70.h) */
// NONMATCHING: module probe 492/624, equal through the eight sets; the body's zero stores: the base keeps
// +0xcc, +0xd0, +0xe4, +0x154, +0x168 as dwords and +0xbc, +0xd4, +0x158 as xmm (0xc9b404 to 0xc9b494),
// here MemCpyOpt makes memsets of +0xc4 to +0xe7 and +0x154 to +0x16b; the order that breaks those runs is not found
Object016b8b70::Object016b8b70(const Name &name) : Object016ba268(name), unknown1e0(0)
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    reference50.set(defaults->unknown30);
    reference58.set(defaults->unknown50);
    reference60.set(defaults->unknown48);
    reference68.set(defaults->unknown30);
    reference70.set(defaults->unknown38);
    reference78.set(defaults->unknown38);
    reference80.set(defaults->unknown50);
    reference88.set(defaults->unknown38);
    weight98.index = -1;
    weight98.weight = 1.0f;
    unknowna0[0] = 0.04f;
    unknowna0[1] = 1.0f;
    unknowna0[2] = 1.0f;
    unknowna0[3] = 1.0f;
    unknowna0[4] = 0.5f;
    unknowna0[5] = 0.3f;
    unknowna0[6] = 0.05f;
    unknownbc[0] = 0.0f;
    unknownbc[1] = -1.0f;
    unknownbc[2] = 0.0f;
    unknownbc[3] = 0.0f;
    unknowncc = 0;
    unknownd0 = 0;
    unknownd4[0] = 0.0f;
    unknownd4[1] = 0.0f;
    unknownd4[2] = 0.0f;
    unknownd4[3] = 0.0f;
    unknowne4 = 0;
    unknownf0[0] = 1.0f;
    unknownf0[1] = 1.0f;
    unknownf0[2] = 0.0f;
    unknownf0[3] = 0.0f;
    unknownf0[4] = 1.0f;
    unknownf0[5] = 1.0f;
    unknownf0[6] = 0.0f;
    unknownf0[7] = 0.0f;
    unknown130 = _mm_setzero_ps();
    unknown140 = _mm_set1_ps(1.0f);
    unknown150 = 1.0f;
    unknown154 = 0;
    unknown158[0] = 0.0f;
    unknown158[1] = 0.0f;
    unknown158[2] = 0.0f;
    unknown158[3] = 0.0f;
    unknown168 = 0;
    values178.clear();
    references190.clear();
    unknown170 = 1;
    weight1a8 = Weight00c9ac00();
    weight1b0 = Weight00c9ac00();
    unknown1b8 = 0;
    number = 0xffffffff;
    unknown1c0 = 0.04f;
    unknown1c4 = 1.0f;
    unknown1c8 = 1.0f;
    unknown1d0 = 0;
    unknown1e4 = 0;
}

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
