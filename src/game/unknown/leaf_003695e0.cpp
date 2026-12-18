/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record00228980.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

struct Game003695e0 { /* derived name */
    u8 unknown0[0x38];
    Record00228980 *unknown38; /* +0x38 */
};

extern Game003695e0 *D_57c9390;

/* the script C function "Ai2GetTricoTailJointNames" (FUN_002212a0
 * registers it, 0x223951): a new table of the tail's joint names, each
 * under its place from 1, made under the array's lock with room for them;
 * an empty table with room for one when there is no record. Returns 1. The
 * C function's own name is unknown. */
// NONMATCHING: 121/125 single-unit, 485 bytes as the base (three compiles): only the unlock's reload
// of the lock's address from its spill slot, placed at the top of the exit block here (before
// `xor ecx, ecx; mov eax, 1`) and at its use in the base (0x369789, after the stack guard's address);
// the class of leaf_0133fcb0.cpp's draft (register allocation's split of the address's range)
int FUN_003695e0(lua_State *state)
{
    Record00228980_8f8 *tail = D_57c9390->unknown38->unknown8f8;
    if (tail) {
        Array01343a80<Name> &names = tail->tailJointNames;
        names.lock.lock();
        FUN_00d91880(state, names.size(), 0);
        for (unsigned i = 0; i < names.size(); ++i) {
            pushNumber(state, int(i + 1));
            const Name &name = names.at(int(i));
            FUN_013aacc0(state, name.string(), name.length());
            setTable(state);
        }
        names.lock.unlock();
    } else {
        FUN_00d91880(state, 1, 0);
    }
    return 1;
}

/* the script C function "Ai2GetTricoTailRagdollNames" (0x223967): the
 * same of the tail's ragdoll names */
// NONMATCHING: as FUN_003695e0 (its twin, +0x50 / +0x64 for +0x30 / +0x44)
int FUN_003697d0(lua_State *state)
{
    Record00228980_8f8 *tail = D_57c9390->unknown38->unknown8f8;
    if (tail) {
        Array01343a80<Name> &names = tail->tailRagdollNames;
        names.lock.lock();
        FUN_00d91880(state, names.size(), 0);
        for (unsigned i = 0; i < names.size(); ++i) {
            pushNumber(state, int(i + 1));
            const Name &name = names.at(int(i));
            FUN_013aacc0(state, name.string(), name.length());
            setTable(state);
        }
        names.lock.unlock();
    } else {
        FUN_00d91880(state, 1, 0);
    }
    return 1;
}
