/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the script C function "Sound_GetEndEmitters" (its usage
 * "Sound_GetEndEmitters()"; FUN_00a44ab0's registration through
 * FUN_00c87e30, lea at 0xa44ba6): under the lock of the array of Names at
 * +0x110 of the object the pointer at +0x100 of the object the pointer at
 * 0x5938c40 holds, the Names taken in pairs make a table of tables { name =
 * the first, parent = the second } indexed from 1; the array is then
 * emptied (FUN_01344d90) and the lock given back. One result. The types are
 * not traced beyond these fields. */
struct Sound05938c40_100 { /* derived name */
    u8 unknown0[0x110];
    /* +0x110: the ended emitters, each a pair of Names: the emitter's and its parent's */
    Array01343a80<Name> endEmitters;
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    Sound05938c40_100 *sound; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

// NONMATCHING: 187/189, 758 bytes both, single-unit (round 1862E, under tryLock's barrier: the
// flags copies and the word's address after the first exchange are the base's now). Left: the
// wait loop's retry at 0xa4576f: the base zeroes eax before it reloads the word's address
// (`xor eax, eax; mov rcx, [rbp-0x88]`), the build reloads first.
int FUN_00a45680(lua_State *state) /* derived name */
{
    Sound05938c40_100 *sound = D_5938c40->sound;
    Array01343a80<Name> &emitters = sound->endEmitters;
    emitters.lock.lock();
    int count = emitters.size() / 2;
    FUN_00d91880(state, count, 0);
    for (int i = 0; i < count; ++i) {
        pushNumber(state, i + 1);
        FUN_00d91880(state, 0, 2);
        pushString(state, "name");
        pushString(state, emitters.at(i * 2).string());
        setTable(state);
        pushString(state, "parent");
        pushString(state, emitters.at(i * 2 + 1).string());
        setTable(state);
        setTable(state);
    }
    emitters.clear(0);
    emitters.lock.unlock();
    return 1;
}
