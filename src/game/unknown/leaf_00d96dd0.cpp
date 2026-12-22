/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the metatable of an object of any type: a table's, a
 * userdata's or a structure's own, else the one the registry keeps for the
 * object's type (under the global's name for it), null without one; its
 * low bit set when the metatable is a structure */
static inline const void *metatableOf(lua_State *s, const HksObject object)
{
    switch (object.type & 0xf) {
    case 5:
        return object.value.table->metatable;
    case 7:
        return static_cast<HksUserdata *>(object.value.pointer)->metatable;
    case 12:
        return object.value.structure->metatable;
    default: {
        HksGlobal *global = s->global;
        const HksObject name = global->unknown208[(object.type & 0xf) + 27];
        const HksObject found = getKey(global->registry.value.table, name);
        switch (found.type & 0xf) {
        case 0:
            return 0;
        case 12:
            return reinterpret_cast<const void *>(reinterpret_cast<u64>(found.value.structure) | 1);
        default:
            return found.value.table;
        }
    }
    }
}

/* derived name: Lua's lua_getmetatable by its arguments: whether an object
 * has a metatable, which is written to `metatable`: a table's, a
 * structure's and a userdata's own, else the one the registry keeps for the
 * object's type (under the global's key for it); a metatable word has its
 * low bit set when the metatable is a structure; the call timed */
// NONMATCHING: 117/128, 535 bytes both (round 2176E, 3 compiles): only the registers of the object's type
// and of the global in the registry's lookup are swapped (the base: the type in ebx, the global in rdx,
// 0xd96e77 to 0xd96edf; the build: edx and rbx); FUN_00dbb9f0's class
int FUN_00d96dd0(lua_State *state, const HksObject *object, HksObject *metatable)
{
    HksApiTimer timer(state);
    const u64 word = reinterpret_cast<u64>(metatableOf(state, *object));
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
