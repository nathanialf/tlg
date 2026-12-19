/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: Lua's luaT_gettmbyobj: an object's metamethod for an
 * event (the global's key of its name): the metatable a table, a userdata
 * and a structure keep, else the registry's for the object's type (its low
 * bit set when that is a structure); nil (both words 0) without one */
HksObject FUN_00ddc390(lua_State *state, const HksObject object, int event)
{
    u64 metatable;
    switch (object.type & 0xf) {
    case 5:
        metatable = reinterpret_cast<u64>(object.value.table->metatable);
        break;
    case 7:
        metatable =
            reinterpret_cast<u64>(static_cast<HksUserdata *>(object.value.pointer)->metatable);
        break;
    case 12:
        metatable = reinterpret_cast<u64>(object.value.structure->metatable);
        break;
    default: {
        HksGlobal *global = state->global;
        const HksObject found =
            getKey(global->registry.value.table, global->unknown208[(object.type & 0xf) + 27]);
        switch (found.type & 0xf) {
        case 0:
            metatable = 0;
            break;
        case 12:
            metatable = reinterpret_cast<u64>(found.value.structure) | 1;
            break;
        default:
            metatable = reinterpret_cast<u64>(found.value.table);
            break;
        }
        break;
    }
    }
    if (!metatable) {
        HksObject nil;
        nil.type = 0;
        nil.value.pointer = 0;
        return nil;
    }
    if (metatable & 1)
        return FUN_00dc74e0(state->global,
                            reinterpret_cast<const HksStruct *>(metatable & ~static_cast<u64>(1)),
                            event);
    return getKey(reinterpret_cast<const HksTable *>(metatable), state->global->unknown208[event]);
}
