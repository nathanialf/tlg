/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's lua_getmetatable by its arguments: whether an object
 * has a metatable, which is written to `metatable`: a table's, a
 * structure's and a userdata's own, else the one the registry keeps for the
 * object's type (under the global's key for it); a metatable word has its
 * low bit set when the metatable is a structure; the call timed */
// NONMATCHING: 117/128, 535 bytes both: the registers of the object's type and of the global in
// the registry's lookup are swapped (the base: the type in ebx, the global reloaded into rdx,
// 0xd96e77..0xd96edf; the build: edx and rbx); everything else the base's. The nil value's two
// addresses (word first, 0xd96eb1) are the base's with the lookup the header's getKey by value, as
// the rowed FUN_00dc7cd0 writes it (round 2116C)
int FUN_00d96dd0(lua_State *state, const HksObject *object, HksObject *metatable)
{
    HksApiTimer timer(state);
    const HksObject value = *object;
    const int type = value.type & 0xf;
    u64 word;
    if (type == 5) {
        word = reinterpret_cast<u64>(value.value.table->metatable);
    } else if (type == 7) {
        word = reinterpret_cast<u64>(static_cast<HksUserdata *>(value.value.pointer)->metatable);
    } else if (type == 12) {
        word = reinterpret_cast<u64>(value.value.structure->metatable);
    } else {
        HksGlobal *global = state->global;
        const HksObject found = getKey(global->registry.value.table, global->unknown208[type + 27]);
        switch (found.type & 0xf) {
        case 0:
            word = 0;
            break;
        case 12:
            word = reinterpret_cast<u64>(found.value.structure) | 1;
            break;
        default:
            word = reinterpret_cast<u64>(found.value.table);
            break;
        }
    }
    if (!word)
        return 0;
    if (word & 1) {
        metatable->value.pointer = reinterpret_cast<void *>(word & ~static_cast<u64>(1));
        metatable->type = 12;
    } else {
        metatable->value.pointer = reinterpret_cast<void *>(word);
        metatable->type = 5;
    }
    return 1;
}
